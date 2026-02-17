/*
 * Project: Yadom Finder System (ESP32-C3 + Buzzer)
 * Description: Bluetooth-based loss prevention system
 */

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

const int BUZZER_PIN = 10; // Assigned GPIO pin

class MyServerCallbacks : public BLEServerCallbacks
{
    void onConnect(BLEServer *pServer)
    {
        tone(BUZZER_PIN, 2000, 200); // Connection notification
    }
    void onDisconnect(BLEServer *pServer)
    {
        // Alert sequence when the signal is lost
        for (int i = 0; i < 3; i++)
        {
            tone(BUZZER_PIN, 1500, 400);
            delay(500);
        }
        BLEDevice::startAdvertising(); // Restart BLE discovery
    }
};

void setup()
{
    pinMode(BUZZER_PIN, OUTPUT);
    BLEDevice::init("YADOM_FINDER");
    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());
    pServer->getAdvertising()->start();
}

void loop() {}