# Testing and Results

## 1. Prototype Overview

The Smart Honey Bee Box prototype uses an STM32F103C8T6 microcontroller to monitor environmental conditions, acoustic activity and experimental flame detection.

## 2. Hardware Verification

| Component | GPIO | Status |
|---|---|---|
| Internal DHT22 | PA1 | Connected |
| External DHT22 | PA2 | Connected |
| MAX9814 microphone | PA0 | Connected |
| Flame sensor | PA4 | Connected |
| Green LED | PB0 | Connected |
| Red LED | PA5 | Connected |
| Yellow LED | PB10 | Connected |
| Active buzzer | PB11 | Connected |
| LCD SDA | PB7 | Connected |
| LCD SCL | PB8 | Connected |

The hardware pin mapping has been checked against the physical prototype.

## 3. Firmware Configuration

| Parameter | Configured Value |
|---|---|
| ADC resolution | 12-bit |
| Acoustic sampling window | 50 ms |
| Acoustic warning threshold | 1200 ADC peak-to-peak |
| DHT22 reading interval | 2500 ms |
| LCD refresh interval | 500 ms |
| LCD page switching | 3500 ms |
| LCD address | 0x27 |
| Serial baud rate | 115200 |
| Flame detection logic | Active LOW |

## 4. Functional Testing

| Test | Expected Result |
|---|---|
| Normal operation | Green LED ON |
| Internal climate monitoring | Temperature and humidity displayed |
| External climate monitoring | Temperature and humidity displayed |
| High acoustic activity | Yellow LED ON |
| DHT22 communication failure | Yellow LED ON and error indication |
| Flame detection | Red LED and active buzzer ON |
| LCD page switching | Alternating internal and external readings |

Overall prototype operation has been confirmed by the developer. Individual test measurements and repeatability results are yet to be formally recorded.

## 5. Results

The prototype demonstrates an integrated STM32-based monitoring system combining environmental sensing, acoustic monitoring, visual indicators and audible flame warnings.

## 6. Current Limitations

- Acoustic thresholds require calibration using real honey bee colony data.
- Swarm prediction has not been scientifically validated.
- Temperature and humidity threshold alerts are not yet implemented.
- Long-term outdoor testing is pending.
- Electrical reliability requires further validation.
- Flame detection is experimental and is not a certified fire safety system.

## 7. Conclusion

The working prototype establishes a foundation for further development into an intelligent, connected beehive monitoring system. Future improvements will focus on sensor accuracy, data logging, wireless monitoring, power management and real-world colony validation.
prediction indicators.

## 11. Product Development

[View Product Development Roadmap](../ROADMAP.md)

[Return to Main Project](../README.md)
