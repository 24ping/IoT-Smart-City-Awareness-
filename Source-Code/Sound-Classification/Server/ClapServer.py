"""
Real-time Audio Classification Server with CLAP
creates a WebSocket server that
Receives audio streams from ESP32 and performs:
- Zero-shot classification for emergency detection
- Audio captioning for scene understanding
"""

import asyncio
import websockets
import wave
import os
import datetime
import numpy as np
import torch
import tempfile
import threading
import queue
import logging

# Setup logging
logging.basicConfig(
    level=logging.INFO,
    format='%(asctime)s - %(levelname)s - %(message)s'
)
logger = logging.getLogger(__name__)

# Configuration
HOST = "0.0.0.0"
PORT = 8765
AUDIO_SAVE_DIR = 'recorded_audio'
SAMPLE_RATE = 16000
CHUNK_DURATION = 3.0  # Process every 3 seconds of audio
CHUNK_SAMPLES = int(SAMPLE_RATE * CHUNK_DURATION)

# Emergency detection classes
EMERGENCY_CLASSES = [
    "A loud, wailing emergency siren from a vehicle",
    "Police radio chatter and sirens in the background",
    "A person screaming in distress or fear",
    "Normal ambient background noise in a quiet room"
]

# Ensure directory exists
os.makedirs(AUDIO_SAVE_DIR, exist_ok=True)

class CLAPProcessor:
    """Handles CLAP model inference with optimization"""
    
    def __init__(self):
        self.device = "cuda" if torch.cuda.is_available() else "cpu"
        logger.info(f"Using device: {self.device}")
        
        # Load CLAP model
        try:
            from msclap import CLAP
            self.model = CLAP(version='2023', use_cuda=(self.device == "cuda"))
            logger.info("✅ CLAP model loaded successfully")
        except ImportError:
            logger.error("❌ CLAP not installed. Install with: pip install msclap")
            raise
        except Exception as e:
            logger.error(f"❌ Error loading CLAP: {e}")
            raise
    
    def audio_to_temp_file(self, audio_data, sample_rate=16000):
        """Convert raw audio bytes to temporary WAV file"""
        # Convert bytes to numpy array (int16)
        audio_np = np.frombuffer(audio_data, dtype=np.int16)
        
        # Create temporary WAV file
        temp_file = tempfile.NamedTemporaryFile(suffix='.wav', delete=False)
        temp_path = temp_file.name
        temp_file.close()
        
        # Write WAV file
        with wave.open(temp_path, 'wb') as wav_file:
            wav_file.setnchannels(1)  # Mono
            wav_file.setsampwidth(2)  # 16-bit
            wav_file.setframerate(sample_rate)
            wav_file.writeframes(audio_data)
        
        return temp_path
    
    def classify_audio(self, audio_data, candidate_labels):
        """Zero-shot classification using CLAP embeddings"""
        temp_path = None
        try:
            # Save audio to temporary file
            temp_path = self.audio_to_temp_file(audio_data)
            
            # Get audio embedding from file path
            audio_embeddings = self.model.get_audio_embeddings(
                [temp_path], 
                resample=True
            )
            
            # Get text embeddings for all candidate labels
            text_embeddings = self.model.get_text_embeddings(candidate_labels)
            
            # Compute similarity (cosine similarity)
            similarities = torch.nn.functional.cosine_similarity(
                audio_embeddings.unsqueeze(1),  # (1, 1, embedding_dim)
                text_embeddings.unsqueeze(0),   # (1, num_labels, embedding_dim)
                dim=2
            )
            
            # Convert to probabilities using softmax
            probabilities = torch.nn.functional.softmax(similarities[0] * 10, dim=0)
            
            # Format results
            results = []
            for label, prob in zip(candidate_labels, probabilities):
                results.append({
                    'label': label,
                    'probability': float(prob)
                })
            
            # Sort by probability
            results.sort(key=lambda x: x['probability'], reverse=True)
            return results
            
        except Exception as e:
            logger.error(f"Classification error: {e}")
            import traceback
            traceback.print_exc()
            return []
        finally:
            # Clean up temporary file
            if temp_path and os.path.exists(temp_path):
                try:
                    os.unlink(temp_path)
                except:
                    pass
    
    def caption_audio(self, audio_data):
        """Generate audio caption using zero-shot classification"""
        temp_path = None
        try:
            # Save audio to temporary file
            temp_path = self.audio_to_temp_file(audio_data)
            
            # Scene prompts for captioning
            scene_prompts = [
                "outdoor environment with traffic",
                "indoor quiet environment",
                "emergency situation with sirens",
                "people talking and conversing",
                "mechanical or electronic sounds",
                "natural sounds like birds or wind",
                "music playing",
                "silence or very quiet ambient noise"
            ]
            
            # Get embeddings
            audio_embeddings = self.model.get_audio_embeddings(
                [temp_path],
                resample=True
            )
            text_embeddings = self.model.get_text_embeddings(scene_prompts)
            
            # Compute similarities
            similarities = torch.nn.functional.cosine_similarity(
                audio_embeddings.unsqueeze(1),
                text_embeddings.unsqueeze(0),
                dim=2
            )
            
            # Get top scenes
            probabilities = torch.nn.functional.softmax(similarities[0] * 10, dim=0)
            top_indices = torch.argsort(probabilities, descending=True)[:3]
            
            caption_parts = []
            for idx in top_indices:
                if probabilities[idx] > 0.1:
                    caption_parts.append(scene_prompts[idx])
            
            if caption_parts:
                caption = "Audio contains: " + ", ".join(caption_parts[:2])
            else:
                caption = "Unclear audio content"
            
            return caption
            
        except Exception as e:
            logger.error(f"Captioning error: {e}")
            import traceback
            traceback.print_exc()
            return "Error generating caption"
        finally:
            # Clean up temporary file
            if temp_path and os.path.exists(temp_path):
                try:
                    os.unlink(temp_path)
                except:
                    pass


class AudioStreamProcessor:
    """Manages audio stream buffering and processing"""
    
    def __init__(self, clap_processor):
        self.clap = clap_processor
        self.buffer = bytearray()
        self.processing_queue = queue.Queue(maxsize=5)
        self.is_processing = False
        
        # Start processing thread
        self.processing_thread = threading.Thread(
            target=self._processing_worker,
            daemon=True
        )
        self.processing_thread.start()
    
    def add_audio_chunk(self, chunk):
        """Add audio chunk to buffer"""
        self.buffer.extend(chunk)
        
        # Check if we have enough data for processing
        bytes_needed = CHUNK_SAMPLES * 2  # 2 bytes per int16 sample
        
        if len(self.buffer) >= bytes_needed:
            # Extract chunk for processing
            audio_chunk = bytes(self.buffer[:bytes_needed])
            self.buffer = self.buffer[bytes_needed:]
            
            # Add to processing queue (non-blocking)
            try:
                self.processing_queue.put_nowait(audio_chunk)
            except queue.Full:
                logger.warning("⚠️ Processing queue full, skipping chunk")
    
    def _processing_worker(self):
        """Background worker for audio processing"""
        while True:
            try:
                audio_chunk = self.processing_queue.get(timeout=1.0)
                
                logger.info("🔍 Processing audio chunk...")
                
                # Perform classification
                classification = self.clap.classify_audio(
                    audio_chunk,
                    EMERGENCY_CLASSES
                )
                
                # Perform captioning
                caption = self.clap.caption_audio(audio_chunk)
                
                # Display results
                self._display_results(classification, caption)
                
            except queue.Empty:
                continue
            except Exception as e:
                logger.error(f"Processing worker error: {e}")
                import traceback
                traceback.print_exc()
    
    def _display_results(self, classification, caption):
        """Display classification and captioning results"""
        logger.info("=" * 60)
        logger.info("📊 CLASSIFICATION RESULTS:")
        for result in classification:
            bar = "█" * int(result['probability'] * 20)
            logger.info(f"  {result['label'][:50]:<50} {result['probability']:.3f} {bar}")
        
        logger.info(f"\n💬 CAPTION: {caption}")
        
        # Alert on emergency detection
        if classification and classification[0]['probability'] > 0.6:
            if "siren" in classification[0]['label'].lower() or \
               "scream" in classification[0]['label'].lower():
                logger.warning("🚨 EMERGENCY DETECTED! 🚨")
        
        logger.info("=" * 60 + "\n")


async def handle_audio_stream(websocket, clap_processor):
    """Handle incoming audio stream from ESP32"""
    client_ip = websocket.remote_address[0]
    logger.info(f"✅ Client connected: {client_ip}")

    # Generate filename
    timestamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S")
    filename = os.path.join(AUDIO_SAVE_DIR, f"stream_{timestamp}.wav")

    logger.info(f"🎙️ Recording to: {filename}")

    # Create audio processor for this stream
    stream_processor = AudioStreamProcessor(clap_processor)
    
    try:
        # Open WAV file for writing
        with wave.open(filename, 'wb') as wav_file:
            wav_file.setnchannels(1)
            wav_file.setsampwidth(2)
            wav_file.setframerate(SAMPLE_RATE)

            chunk_count = 0
            async for message in websocket:
                if isinstance(message, bytes):
                    # Write to WAV file
                    wav_file.writeframes(message)
                    
                    # Add to processing buffer
                    stream_processor.add_audio_chunk(message)
                    
                    chunk_count += 1
                    if chunk_count % 10 == 0:
                        logger.info(f"📦 Received {chunk_count} chunks ({len(message)} bytes each)")
                else:
                    # Handle text messages
                    logger.info(f"📩 Text: {message}")

    except websockets.exceptions.ConnectionClosed:
        logger.info(f"❌ Client disconnected: {client_ip}")
    except Exception as e:
        logger.error(f"⚠️ Error: {e}")
        import traceback
        traceback.print_exc()
    finally:
        logger.info(f"💾 File saved: {filename}")


async def main():
    """Main server loop"""
    logger.info("🔧 Initializing CLAP model...")
    clap_processor = CLAPProcessor()
    
    logger.info(f"🚀 WebSocket Audio Server listening on {HOST}:{PORT}")
    logger.info(f"📊 Emergency classes: {len(EMERGENCY_CLASSES)}")
    logger.info(f"⏱️ Processing chunks: {CHUNK_DURATION}s ({CHUNK_SAMPLES} samples)")
    
    async with websockets.serve(
        lambda ws: handle_audio_stream(ws, clap_processor),
        HOST,
        PORT,
        max_size=10_000_000  # 10MB max message size
    ):
        await asyncio.Future()  # Run forever


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        logger.info("\n🛑 Server stopped.")