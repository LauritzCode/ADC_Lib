#include "support/analog_read.h"
#include <Arduino.h>

int main() {
    adc_init();
    sei();

    Serial.begin(9600);
    while(1) {
        uint16_t a_x = analog_read(0); 
        uint16_t a_y = analog_read(1);  
        // do something with value, e.g. 0-1023

        Serial.print("x: ");
        Serial.print(a_x);
        Serial.print(" | ");
        Serial.print("y: ");
        Serial.println(a_y);
        delay(500);

    }
}