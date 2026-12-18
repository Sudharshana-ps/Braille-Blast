import asyncio
from bleak import BleakScanner, BleakClient

DEVICE_NAME = "BrailleBlast"

CHARACTERISTIC_UUID = "87654321-4321-4321-4321-cba987654321"

# Keep the BLE client alive
client = None


async def connect_esp32():

    global client

    # Already connected
    if client is not None and client.is_connected:
        return True

    print("Scanning for ESP32...")

    devices = await BleakScanner.discover(timeout=5)

    esp32 = None

    for device in devices:

        if device.name == DEVICE_NAME:
            esp32 = device
            break

    if esp32 is None:

        print("ESP32 not found.")
        return False

    print("ESP32 found:", esp32.address)

    try:

        client = BleakClient(esp32.address)

        await client.connect()

        print("Connected to ESP32.")

        return True

    except Exception as e:

        print("Connection error:", e)

        client = None

        return False


async def send_message(message):

    global client

    # Connect if necessary
    connected = await connect_esp32()

    if not connected:
        return False

    try:

        await client.write_gatt_char(
            CHARACTERISTIC_UUID,
            message.encode("utf-8")
        )

        print("Message sent:", message)

        # IMPORTANT:
        # Do NOT disconnect here.
        # The connection remains open.

        return True

    except Exception as e:

        print("Send error:", e)

        # If connection was lost
        try:

            await client.disconnect()

        except:
            pass

        client = None

        return False


def send_bluetooth(message):

    try:

        return asyncio.run(send_message(message))

    except Exception as e:

        print("Bluetooth Error:", e)

        return False
    