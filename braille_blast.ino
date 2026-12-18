#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

// ============================================================
// BLE
// ============================================================

#define SERVICE_UUID        "12345678-1234-1234-1234-123456789abc"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-cba987654321"

BLEServer *server;
BLECharacteristic *characteristic;


// ============================================================
// MOTOR PINS
// ============================================================

const int motor1 = 25;   // Dot 1
const int motor2 = 14;   // Dot 4
const int motor3 = 33;   // Dot 2
const int motor4 = 26;   // Dot 5
const int motor5 = 32;   // Dot 3
const int motor6 = 27;   // Dot 6


// ============================================================
// BRAILLE TABLE
// ============================================================

const byte braille[26] = {

  0b000001,   // A
  0b000011,   // B
  0b001001,   // C
  0b011001,   // D
  0b010001,   // E
  0b001011,   // F
  0b011011,   // G
  0b010011,   // H
  0b001010,   // I
  0b011010,   // J
  0b000101,   // K
  0b000111,   // L
  0b001101,   // M
  0b011101,   // N
  0b010101,   // O
  0b001111,   // P
  0b011111,   // Q
  0b010111,   // R
  0b001110,   // S
  0b011110,   // T
  0b100101,   // U
  0b100111,   // V
  0b110010,   // W
  0b101101,   // X
  0b111101,   // Y
  0b110101    // Z
};


// ============================================================
// TURN ALL MOTORS OFF
// ============================================================

void motorsOff()
{
  digitalWrite(motor1, LOW);
  digitalWrite(motor2, LOW);
  digitalWrite(motor3, LOW);
  digitalWrite(motor4, LOW);
  digitalWrite(motor5, LOW);
  digitalWrite(motor6, LOW);
}


// ============================================================
// DISPLAY ONE BRAILLE CHARACTER
// ============================================================

void displayBraille(byte pattern)
{
  // Dot 1
  digitalWrite(motor1,
               (pattern & (1 << 0)) ? HIGH : LOW);

  // Dot 4
  digitalWrite(motor2,
               (pattern & (1 << 3)) ? HIGH : LOW);

  // Dot 2
  digitalWrite(motor3,
               (pattern & (1 << 1)) ? HIGH : LOW);

  // Dot 5
  digitalWrite(motor4,
               (pattern & (1 << 4)) ? HIGH : LOW);

  // Dot 3
  digitalWrite(motor5,
               (pattern & (1 << 2)) ? HIGH : LOW);

  // Dot 6
  digitalWrite(motor6,
               (pattern & (1 << 5)) ? HIGH : LOW);
}


// ============================================================
// DISPLAY ONE LETTER
// ============================================================

void displayLetter(char c)
{
  // Convert lowercase to uppercase
  if (c >= 'a' && c <= 'z')
    c = c - 'a' + 'A';

  // Ignore non-alphabet characters
  if (c < 'A' || c > 'Z')
    return;

  int index = c - 'A';

  byte pattern = braille[index];

  Serial.print("Letter: ");
  Serial.println(c);

  Serial.print("Pattern: ");
  Serial.println(pattern, BIN);

  // Vibrate required dots
  displayBraille(pattern);

  // Vibration duration
  delay(700);

  // Stop vibration
  motorsOff();

  // Small gap before next letter
  delay(300);
}


// ============================================================
// DISPLAY COMPLETE MESSAGE
// ============================================================

void displayMessage(String message)
{
  Serial.println();
  Serial.println("==============================");
  Serial.println("VIBRATING MESSAGE");
  Serial.println("==============================");

  Serial.print("Received: ");
  Serial.println(message);

  for (int i = 0; i < message.length(); i++)
  {
    displayLetter(message.charAt(i));
  }

  motorsOff();

  Serial.println("Message complete.");
}


// ============================================================
// BLE SERVER CALLBACKS
// ============================================================

class ServerCallbacks : public BLEServerCallbacks
{
  void onConnect(BLEServer *pServer)
  {
    Serial.println();
    Serial.println("BLE connected!");
  }

  void onDisconnect(BLEServer *pServer)
  {
    Serial.println();
    Serial.println("BLE disconnected.");

    // Allow Python to connect again
    pServer->startAdvertising();

    Serial.println("Advertising restarted.");
  }
};


// ============================================================
// BLE MESSAGE CALLBACK
// ============================================================

class CharacteristicCallbacks : public BLECharacteristicCallbacks
{
  void onWrite(BLECharacteristic *pCharacteristic)
  {
    String message = pCharacteristic->getValue();

    if (message.length() == 0)
      return;

    Serial.println();
    Serial.println("BLE MESSAGE RECEIVED:");

    Serial.println(message);

    // THIS IS THE IMPORTANT PART
    displayMessage(message);
  }
};


// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(115200);

  // Motor pins
  pinMode(motor1, OUTPUT);
  pinMode(motor2, OUTPUT);
  pinMode(motor3, OUTPUT);
  pinMode(motor4, OUTPUT);
  pinMode(motor5, OUTPUT);
  pinMode(motor6, OUTPUT);

  motorsOff();


  // ----------------------------------------------------------
  // BLE SETUP
  // ----------------------------------------------------------

  BLEDevice::init("BrailleBlast");

  server = BLEDevice::createServer();

  server->setCallbacks(
    new ServerCallbacks()
  );

  BLEService *service =
    server->createService(SERVICE_UUID);

  characteristic =
    service->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_WRITE
    );

  characteristic->setCallbacks(
    new CharacteristicCallbacks()
  );

  service->start();

  server->startAdvertising();


  // ----------------------------------------------------------
  // STARTUP MESSAGE
  // ----------------------------------------------------------

  Serial.println();
  Serial.println("================================");
  Serial.println("       BRAILLE BLAST ESP32");
  Serial.println("================================");

  Serial.println("BLE ready.");
  Serial.println("Device: BrailleBlast");

  Serial.println();
  Serial.println("Waiting for Streamlit message...");
}


// ============================================================
// LOOP
// ============================================================

void loop()
{
  delay(100);
}