"""
This a test server to interact with the ESP32 WebSocket client(Esp2Server.ino).
Running on a Ubunto system deploying a Python WebSocket server.
It validates that the ESP32 can connect, send and receive messages correctly from the server.
"""


import asyncio
import websockets

async def handler(websocket):

    print(f"✅ ESP32 Attempting connection...")
    try:
        async for message in websocket:
            print(f"📩 Received: {message}")
            await websocket.send(f"Echo: {message}")
    except Exception as e:
        print(f"🔌 Connection closed: {e}")

async def main():
    # bind it to 0.0.0.0 so it listens on the local network, in case of VM or container
    async with websockets.serve(handler, "0.0.0.0", 8765):
        print("🚀 Server started on ws://X.X.X.X:8765")
        await asyncio.Future()  # run forever untill interrupted must be optimised later

if __name__ == "__main__":
    asyncio.run(main())