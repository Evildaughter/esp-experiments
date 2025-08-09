/*
 * A working example of ESP32 BLE server that doesn't stop working after first connect.
 * I hope it could be useful in smart home applications
*/

// libs (i do not own them)
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

// definitions (can use uuid generator to renew these two, idc)
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define BLE_DEVICE_NAME "ESP32Dev"

bool isConnected = false;

const int bLedPin = 2;
// used for enabling secondary led on ble connect
class ESPBLECallbacks: public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    isConnected = true;
    Serial.println("device connected");
    BLEDevice::stopAdvertising();
  };
  void onDisconnect(BLEServer *pServer) {
    isConnected = false;
    Serial.println("device disconnected");
    BLEDevice::startAdvertising();
  }
};

void setup() {
  Serial.begin(115200);
  pinMode(bLedPin, OUTPUT);
  Serial.println("Starting BLE work!");

  initBLE();
}

void initBLE() {
  // initialize device
  BLEDevice::init(BLE_DEVICE_NAME);
  BLEServer *pServer = BLEDevice::createServer();

  // set callbacks
  pServer->setCallbacks(new ESPBLECallbacks);
  
  // prepare service
  BLEService *pService = pServer->createService(SERVICE_UUID);
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);
  pService->start();

  // start advertising
  BLEAdvertising *pAdvert = BLEDevice::getAdvertising();
  pAdvert->addServiceUUID(SERVICE_UUID);
  pAdvert->setScanResponse(true);
  pAdvert->setMinPreferred(0x06); // ios stuff
  pAdvert->setMinPreferred(0x12);
  BLEDevice::startAdvertising();

  Serial.println("bluetooth start!!");
}

 // unused for now, can be used on BL data transmission
void ledBlinkRepeat(int duration, int blinkCount) {
  for (int total = 0; total < blinkCount; total++) {
    digitalWrite(bLedPin, HIGH);
    delay(duration);
    digitalWrite(bLedPin, LOW);
    delay(duration);
  }
}

void loop() {
  if (isConnected == true) { digitalWrite(bLedPin, HIGH); } else { digitalWrite(bLedPin, LOW); }
  delay(2000);
}