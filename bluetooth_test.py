import asyncio
from bleak import BleakClient

address = "DF:9E:6F:23:39:7F"
uuid = "2A56"

def handle(_, data):
    print(data.decode())
    

async def main():
    async with BleakClient(address) as client:
        await client.start_notify(uuid, handle)
        print("Connected to NanoIMU")

        while True:
            await asyncio.sleep(1)


asyncio.run(main())