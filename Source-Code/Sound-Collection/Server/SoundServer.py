"""
A python WebSocket server that receives audio streams from the ESP32 and The MIC and saves them as WAV files.
"""

import asyncio
import websockets
import wave
import os
import datetime

# Configuration
HOST = "0.0.0.0"
PORT = 8765
AUDIO_SAVE_DIR = 'recorded_audio'

# Ensure directory exists
os.makedirs(AUDIO_SAVE_DIR, exist_ok=True)

async def handle_audio_stream(websocket):
    client_ip = websocket.remote_address[0]
    print(f"✅ Client connected: {client_ip}")

    # Generate filename based on timestamp
    timestamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S")
    filename = os.path.join(AUDIO_SAVE_DIR, f"stream_{timestamp}.wav")

    print(f"🎙️  Recording to: {filename}")

    try:
        # Open WAV file for writing
        # Parameters: 1 Channel (Mono), 2 bytes (16-bit), 16000Hz Sample Rate
        with wave.open(filename, 'wb') as wav_file:
            wav_file.setnchannels(1)
            wav_file.setsampwidth(2) 
            wav_file.setframerate(16000)

            async for message in websocket:
                if isinstance(message, bytes):
                    # Write binary audio data to file
                    wav_file.writeframes(message)
                    print(f"   Received audio chunk: {len(message)} bytes", end='\r')
                else:
                    # Handle text messages (logs/pings)
                    print(f"\n📩 Text received: {message}")

    except websockets.exceptions.ConnectionClosed:
        print(f"\n❌ Client disconnected: {client_ip}")
    except Exception as e:
        print(f"\n⚠️ Error: {e}")
    finally:
        print(f"💾 File saved: {filename}")

async def main():
    print(f"🚀 WebSocket Audio Server listening on {HOST}:{PORT}")
    async with websockets.serve(handle_audio_stream, HOST, PORT):
        await asyncio.Future()  # Run forever

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\nServer stopped.")