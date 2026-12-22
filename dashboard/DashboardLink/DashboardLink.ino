/*
 * StudioMax dashboard receiver for XIAO nRF54L15.
 * Receive a raw layer byte via Nordic UART Service and forward it to the Pi.
 * Built with the same nrf54l15clean board package as SerialTest.
 */
#include <Arduino.h>
#include <bluefruit.h>

static BLEUart layerUart;

void setup() {
    Serial.begin(115200);

    Bluefruit.begin(1, 0);
    Bluefruit.setName("SM-Dash");
    layerUart.begin();

    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addService(layerUart);
    Bluefruit.Advertising.addName();
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setInterval(32, 160);
    Bluefruit.Advertising.setFastTimeout(10);
    Bluefruit.Advertising.start(0);

    Serial.println("SM-Dash: waiting for StudioMax");
}

void loop() {
    while (layerUart.available() > 0) {
        const int layer = layerUart.read();
        if (layer >= 0 && layer <= 5) {
            Serial.print("LAYER=");
            Serial.println(layer);
        }
    }
    delay(2);
}
