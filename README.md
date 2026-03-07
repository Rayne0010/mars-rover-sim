# Mars Rover Simulator

A TEJ3M Arduino project that simulates a Mars rover control system. The project runs across two Arduinos: one handling the core rover logic, and a second dedicated to LCD output.

## Features

- Power toggle button with hardware debouncing
- Soil moisture sensor (simulated via potentiometer) with low-moisture LED warning
- Camera pan control (simulated via potentiometer)
- Light intensity sensor (photoresistor) with buzzer alert above threshold
- RGB LED for status indication (blue during transmission, green when complete)
- Data transmission simulation with 5-second delay
- Dual-Arduino setup: main logic board + separate LCD display board

## Hardware

### Main Arduino
| Component | Pin |
|---|---|
| RGB LED (R/G/B) | 9 / 10 / 11 |
| Power LED (Red) | 13 |
| Moisture Warning LED (Green) | 8 |
| Buzzer | 7 |
| Soil Moisture Pot | A0 |
| Camera Pan Pot | A1 |
| Photoresistor | A2 |
| Power Button | 12 |
| Transmit Button | 4 |

### LCD Arduino
| Component | Pin |
|---|---|
| LCD (RS/EN/D4/D5/D6/D7) | 11 / 12 / 2 / 3 / 4 / 5 |
| Soil Moisture Pot | A0 |

## Project Structure

```
mars-rover-sim/
├── main/
│   └── main.ino       # Core rover logic
└── lcd/
    └── lcd.ino        # LCD display (separate Arduino)
```

## How It Works

1. Press the power button (pin 12) to toggle the rover on/off
2. Adjust pot 1 (A0) to simulate soil moisture readings
3. Adjust pot 2 (A1) to simulate camera pan angle (0-180°)
4. Cover/expose the photoresistor to trigger the light intensity buzzer
5. Press the transmit button (pin 4) to simulate a data uplink
