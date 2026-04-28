# AVR ADC Library (ATmega2560)

A small bare-metal ADC library for the ATmega2560. Wraps the on-chip 10-bit ADC into a simple `analog_read(channel)` call that returns a value between 0 and 1023.

## What it is

The library handles all the register setup for you and exposes a minimal API:

1. **`adc_init()`:** Sets the prescaler to 128 (giving a 125 kHz ADC clock at 16 MHz CPU), enables AVCC as the reference voltage, disables the digital input buffers on the ADC pins (saves a bit of power and noise), and enables the ADC interrupt.
2. **`analog_read(channel)`:** Selects the requested channel (0 to 7 on PORTF / pins A0 to A7), starts a conversion, waits for the interrupt flag, and returns the 10-bit result.
3. **`select_ch(channel)`:** Internal helper that switches the multiplexer to a given channel while keeping the AVCC reference setting intact.

The conversion completion is signaled through `ISR(ADC_vect)` setting a `volatile uint8_t adc_ready` flag, so the main loop just polls a single byte instead of reading the busy bit on `ADCSRA` directly.

## What it can be used for

- Reading potentiometers
- Joysticks (just two channels, X and Y)
- Photoresistors and light sensors
- Temperature sensors like the LM35 or TMP36
- Any analog sensor that outputs 0 to 5V
- Battery voltage monitoring through a voltage divider
- Anything you would normally use `analogRead()` for, without the Arduino abstraction layer

The ADC has 10-bit resolution, so values come back as 0 to 1023. With AVCC as the reference (5V on most Mega boards) that gives roughly 4.88 mV per step.

## Example: joystick

Reads X and Y from an analog joystick on channels 0 and 1, prints over serial.

```cpp
#include "support/analog_read.h"
#include <Arduino.h>

int main() {
    adc_init();
    sei();
    Serial.begin(9600);

    while(1) {
        uint16_t a_x = analog_read(0); 
        uint16_t a_y = analog_read(1);  

        Serial.print("x: ");
        Serial.print(a_x);
        Serial.print(" | ");
        Serial.print("y: ");
        Serial.println(a_y);
        delay(500);
    }
}
```

A centered joystick should sit around 511 on both axes. Push it fully one way and you should see values close to 0 or 1023 depending on the direction.

## Example: photoresistor

A photoresistor in a voltage divider with a fixed resistor (typically 10k) gives you an analog brightness reading. Higher value means more light when wired with the photoresistor on the top side of the divider.

```cpp
#include "support/analog_read.h"
#include <Arduino.h>

int main() {
    adc_init();
    sei();
    Serial.begin(9600);

    while(1) {
        uint16_t light = analog_read(2);  // photoresistor on A2

        if(light < 200) {
            Serial.println("dark");
        } else if(light < 700) {
            Serial.println("normal");
        } else {
            Serial.println("bright");
        }

        delay(200);
    }
}
```

The exact threshold values depend on your fixed resistor and the specific photoresistor you have, so calibrate by printing raw values first.

## Potential future expansions

The library does the basic job but there is a lot of room to grow.

**More flexible reference voltage**
- Right now AVCC is hardcoded as the reference. Adding an option to switch to the internal 1.1V or 2.56V reference, or to AREF, would help with low-voltage sensors where you want better resolution
- A function like `adc_set_reference(ADC_REF_AVCC | ADC_REF_INTERNAL_1V1 | ...)` would make this clean

## File structure

```
analog_read.h   // public API
analog_read.c   // ADC register setup, ISR, channel handling

macros.h // a required helper file
```

## Hardware

- ATmega2560 at 16 MHz (Arduino Mega 2560 board for development)
- Analog inputs on PORTF (pins A0 to A7), channels 0 to 7
- AVCC as reference (5V on a standard Mega)
- 10-bit resolution, so 0 to 1023 on the output
