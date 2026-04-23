#include <ArduinoBLE.h>
#include "Arduino_BMI270_BMM150.h"

float ax, ay, az;
float wx, wy, wz;

BLEService imuService("180C");
BLEStringCharacteristic imuData("2A56", BLERead | BLENotify, 100);

void setup() {
  Serial.begin(115200);

  if (!IMU.begin()) {
    Serial.println("IMU failed");
    while (1);
  }

  if (!BLE.begin()) {
    Serial.println("BLE failed");
    while (1);
  }

  BLE.setLocalName("NanoIMU");
  BLE.setAdvertisedService(imuService);

  imuService.addCharacteristic(imuData);
  BLE.addService(imuService);

  BLE.advertise();
}

void loop() {

  BLEDevice central = BLE.central();

  if (central) {

    while (central.connected()) {

      if (IMU.accelerationAvailable()) {
        IMU.readAcceleration(ax, ay, az);
      }

      if (IMU.gyroscopeAvailable()) {
        IMU.readGyroscope(wx, wy, wz);
      }

      String data = String(ax) + "," + String(ay) + "," + String(az) + "," +
                    String(wx) + "," + String(wy) + "," + String(wz);

      imuData.writeValue(data);

      delay(20);   // ~50Hz update rate
    }
  }
}