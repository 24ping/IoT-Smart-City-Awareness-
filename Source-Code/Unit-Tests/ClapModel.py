"""
Standalone CLAP Testing Script - Fixed for File Path Input
Test CLAP model with local audio files before running the full server
"""

import torch
import numpy as np
import wave
import sys
import os

def test_clap_installation():
    """Test if CLAP is properly installed"""
    print("=" * 60)
    print("Testing CLAP Installation")
    print("=" * 60)
    
    try:
        from msclap import CLAP
        print("✅ CLAP module imported successfully")
        
        # Check device
        device = "cuda" if torch.cuda.is_available() else "cpu"
        print(f"✅ Using device: {device}")
        
        # Load model
        print("⏳ Loading CLAP model...")
        model = CLAP(version='2023', use_cuda=(device == "cuda"))
        print("✅ CLAP model loaded successfully")
        
        return model
        
    except ImportError as e:
        print(f"❌ Failed to import CLAP: {e}")
        print("\nTo install CLAP, run:")
        print("  pip install msclap")
        print("  OR")
        print("  pip install git+https://github.com/microsoft/CLAP.git")
        return None
    except Exception as e:
        print(f"❌ Error loading CLAP: {e}")
        import traceback
        traceback.print_exc()
        return None


def create_test_audio():
    """Create a simple test audio file (sine wave)"""
    print("\n" + "=" * 60)
    print("Creating Test Audio File")
    print("=" * 60)
    
    sample_rate = 16000
    duration = 3  # seconds
    frequency = 440  # A4 note
    
    # Generate sine wave
    t = np.linspace(0, duration, int(sample_rate * duration))
    audio = np.sin(2 * np.pi * frequency * t)
    
    # Convert to int16
    audio_int16 = (audio * 32767).astype(np.int16)
    
    # Save as WAV
    filename = "test_tone.wav"
    with wave.open(filename, 'wb') as wav_file:
        wav_file.setnchannels(1)
        wav_file.setsampwidth(2)
        wav_file.setframerate(sample_rate)
        wav_file.writeframes(audio_int16.tobytes())
    
    print(f"✅ Created test audio: {filename}")
    print(f"   Duration: {duration}s, Frequency: {frequency}Hz")
    
    return filename


def test_classification(model, audio_file):
    """Test zero-shot classification with file path"""
    print("\n" + "=" * 60)
    print("Testing Zero-shot Classification")
    print("=" * 60)
    
    # Verify file exists
    if not os.path.exists(audio_file):
        print(f"❌ Audio file not found: {audio_file}")
        return False
    
    # Get file info
    with wave.open(audio_file, 'rb') as wav:
        sample_rate = wav.getframerate()
        n_frames = wav.getnframes()
        duration = n_frames / sample_rate
    
    # Define test classes
    classes = [
        "A musical tone or beep",
        "A person speaking or talking",
        "Loud emergency siren",
        "Quiet ambient room noise",
        "Traffic and vehicle sounds"
    ]
    
    print(f"Audio file: {audio_file}")
    print(f"Sample rate: {sample_rate}Hz")
    print(f"Duration: {duration:.2f}s")
    print(f"\nClassifying into {len(classes)} classes...")
    
    try:
        # Get audio embedding (pass file path directly)
        print("  Getting audio embeddings...")
        audio_embeddings = model.get_audio_embeddings(
            [audio_file],  # Pass file path as string
            resample=True
        )
        
        # Get text embeddings
        print("  Getting text embeddings...")
        text_embeddings = model.get_text_embeddings(classes)
        
        # Compute similarity
        print("  Computing similarities...")
        similarities = torch.nn.functional.cosine_similarity(
            audio_embeddings.unsqueeze(1),
            text_embeddings.unsqueeze(0),
            dim=2
        )
        
        # Convert to probabilities
        probabilities = torch.nn.functional.softmax(similarities[0] * 10, dim=0)
        
        # Display results
        print("\nResults:")
        print("-" * 60)
        for label, prob in zip(classes, probabilities):
            bar = "█" * int(prob * 30)
            print(f"{label[:45]:<45} {prob:.3f} {bar}")
        
        print("\n✅ Classification successful!")
        return True
        
    except Exception as e:
        print(f"❌ Classification failed: {e}")
        import traceback
        traceback.print_exc()
        return False


def test_with_custom_audio(model):
    """Test with user-provided audio file"""
    print("\n" + "=" * 60)
    print("Test with Custom Audio")
    print("=" * 60)
    
    # Look for WAV files in current directory
    wav_files = [f for f in os.listdir('.') if f.endswith('.wav')]
    
    if not wav_files:
        print("No .wav files found in current directory")
        return
    
    print("Available audio files:")
    for i, f in enumerate(wav_files, 1):
        print(f"  {i}. {f}")
    
    try:
        choice = input("\nEnter file number to test (or press Enter to skip): ").strip()
        if choice:
            idx = int(choice) - 1
            if 0 <= idx < len(wav_files):
                return test_classification(model, wav_files[idx])
    except:
        pass
    
    return False


def benchmark_performance(model, audio_file):
    """Benchmark model performance"""
    print("\n" + "=" * 60)
    print("Performance Benchmark")
    print("=" * 60)
    
    import time
    
    classes = [
        "Emergency siren",
        "Person screaming",
        "Normal ambient noise",
        "Traffic sounds"
    ]
    
    print(f"Running 5 inference iterations on {audio_file}...")
    times = []
    
    for i in range(5):
        start = time.time()
        
        # Get embeddings (using file path)
        audio_embeddings = model.get_audio_embeddings([audio_file], resample=True)
        text_embeddings = model.get_text_embeddings(classes)
        
        # Compute similarity
        similarities = torch.nn.functional.cosine_similarity(
            audio_embeddings.unsqueeze(1),
            text_embeddings.unsqueeze(0),
            dim=2
        )
        
        elapsed = time.time() - start
        times.append(elapsed)
        print(f"  Iteration {i+1}: {elapsed:.3f}s")
    
    # Get audio duration
    with wave.open(audio_file, 'rb') as wav:
        duration = wav.getnframes() / wav.getframerate()
    
    print(f"\nAverage inference time: {np.mean(times):.3f}s ± {np.std(times):.3f}s")
    print(f"Audio duration: {duration:.1f}s")
    print(f"Throughput: {duration/np.mean(times):.2f}x realtime")
    
    if np.mean(times) < duration:
        print("✅ System can process audio in real-time!")
    else:
        print("⚠️ System is slower than real-time")
        print(f"   Consider reducing chunk duration to {int(np.mean(times))}s")


def test_captioning(model, audio_file):
    """Test audio captioning"""
    print("\n" + "=" * 60)
    print("Testing Audio Captioning")
    print("=" * 60)
    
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
    
    try:
        print(f"Analyzing audio: {audio_file}")
        print("  Getting audio embeddings...")
        audio_embeddings = model.get_audio_embeddings([audio_file], resample=True)
        
        print("  Getting text embeddings...")
        text_embeddings = model.get_text_embeddings(scene_prompts)
        
        print("  Computing similarities...")
        similarities = torch.nn.functional.cosine_similarity(
            audio_embeddings.unsqueeze(1),
            text_embeddings.unsqueeze(0),
            dim=2
        )
        
        probabilities = torch.nn.functional.softmax(similarities[0] * 10, dim=0)
        
        # Get top 3 scenes
        top_indices = torch.argsort(probabilities, descending=True)[:3]
        
        print("\nTop Scene Descriptions:")
        print("-" * 60)
        for idx in top_indices:
            if probabilities[idx] > 0.05:
                bar = "█" * int(probabilities[idx] * 30)
                print(f"{scene_prompts[idx]:<45} {probabilities[idx]:.3f} {bar}")
        
        caption_parts = [scene_prompts[idx] for idx in top_indices if probabilities[idx] > 0.1]
        if caption_parts:
            caption = "Audio contains: " + ", ".join(caption_parts[:2])
        else:
            caption = "Unclear audio content"
        
        print(f"\n💬 Generated Caption: {caption}")
        print("✅ Captioning successful!")
        return True
        
    except Exception as e:
        print(f"❌ Captioning failed: {e}")
        import traceback
        traceback.print_exc()
        return False


def main():
    """Main testing function"""
    print("\n")
    print("╔══════════════════════════════════════════════════════════╗")
    print("║          CLAP Model Testing & Verification              ║")
    print("╚══════════════════════════════════════════════════════════╝")
    print()
    
    # Test installation
    model = test_clap_installation()
    if model is None:
        return
    
    # Create test audio file
    test_file = create_test_audio()
    
    # Test classification
    test_classification(model, test_file)
    
    # Test captioning
    test_captioning(model, test_file)
    
    # Test with custom audio if available
    test_with_custom_audio(model)
    
    # Benchmark
    do_benchmark = input("\nRun performance benchmark? (y/n): ").lower().strip()
    if do_benchmark == 'y':
        benchmark_performance(model, test_file)
    
    # Cleanup
    if os.path.exists("test_tone.wav"):
        os.remove("test_tone.wav")
        print("\n🧹 Cleaned up test file")
    
    print("\n" + "=" * 60)
    print("Testing Complete!")
    print("=" * 60)
    print("\nIf all tests passed, you're ready to run SoundServer.py")
    print()


if __name__ == "__main__":
    main()