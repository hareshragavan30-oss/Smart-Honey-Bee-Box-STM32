# 🐝 Smart Honey Bee Box
## Health and Swarm Warning System

![STM32](https://img.shields.io/badge/Microcontroller-STM32-blue)
![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B-green)
![Version](https://img.shields.io/badge/Version-1.0.0-blue)
![Status](https://img.shields.io/badge/Status-Prototype-orange)
![Domain](https://img.shields.io/badge/Domain-Embedded%20Systems-purple)

## 📌 Project Overview

The Smart Honey Bee Box is an STM32-based embedded
system designed to monitor internal and external
beehive environmental conditions and acoustic activity.

The system provides real-time local monitoring and
threshold-based visual and audible warnings.

Developed as part of the Microcontroller and
Microprocessor mini-project at Saveetha Engineering
College.

## 🎯 Problem Statement

Honey bees play an essential role in pollination,
biodiversity and agricultural productivity.

Traditional beekeeping relies heavily on periodic
manual inspections. Environmental fluctuations and
unusual colony activity may go unnoticed between
inspections.

This project explores an affordable embedded system
for continuous monitoring and early warning.

## 💡 Proposed Solution

An intelligent beehive monitoring prototype that
collects environmental and acoustic data, processes
sensor readings and generates visual and audible
alerts based on predefined experimental thresholds.

## Hardware Connections

| Component | STM32 Pin | Supply Voltage |
|---|---|---|
| MAX9814 Microphone | PA0 | 5V |
| Internal DHT22 | PA1 | 3.3V |
| External DHT22 | PA2 | 3.3V |
| Flame Sensor (DO) | PA4 | 3.3V |
| Green LED | PB0 | GPIO |
| Red LED | PA5 | GPIO |
| Yellow LED | PB10 | GPIO |
| Active Buzzer | PB11 | 5V |
| LCD SDA | PB7 | 5V module |
| LCD SCL | PB8 | 5V module |

### Additional Circuit Details

- Three 220Ω LED series resistors.
- BC547 transistor with a 1kΩ base resistor for buzzer control.
- Single 5V active buzzer.
- Software I2C communication for the LCD.
- LCD I2C address: 0x27.
- Common ground for all components.
- USB-powered STM32 Blue Pill.


## 🛠️ Software and Development Tools

- Arduino IDE
- STM32 Arduino Core
- STM32CubeProgrammer
- ST-Link V2 Programmer
- Embedded C/C++

### Required Libraries

- Wire
- LiquidCrystal_I2C
- DHT Sensor Library

## 🏗️ System Architecture

```mermaid
flowchart TD
    A[Internal DHT22] --> D[STM32F103C8T6]
    B[External DHT22] --> D
    C[MAX9814 Microphone] --> D
    D --> E[16x2 I2C LCD]
    D --> F[Green LED]
    D --> G[Yellow LED]
    D --> H[Red LED]
    D --> I[Active Buzzer]
    D --> J[Passive Buzzer]
```

## 🔌 Circuit Diagram

The following schematic represents the actual hardware connections of the STM32-based Smart Honey Bee Box prototype.

![Smart Honey Bee Box Circuit Schematic](./beehive-schematic-corrected.png)

[View Scalable SVG Schematic](./beehive-schematic-corrected.svg)

The pin mapping has been verified against the physical prototype. Electrical design validation and firmware alignment are pending.

## 📍 STM32 Pin Configuration

The following pin assignments are taken directly
from the current firmware.

| Component | STM32 Pin | Interface |
|---|---|---|
| DHT22 Inside | PA2 | Digital |
| DHT22 Outside | PA3 | Digital |
| MAX9814 OUT | PA0 | ADC |
| Green LED | PB12 | GPIO |
| Yellow LED | PB13 | GPIO |
| Red LED | PB14 | GPIO |
| Active Buzzer | PB10 | GPIO |
| Passive Buzzer | PB1 | Tone Output |
| LCD SDA | PB7 | I2C |
| LCD SCL | PB6 | I2C |

### LCD Configuration

| Parameter | Value |
|---|---|
| Display | 16x2 LCD |
| Interface | I2C |
| Address | 0x27 |

## 💻 Firmware

[View STM32 Source Code](./Firmware/Smart_Honey_Bee_Box/Smart_Honey_Bee_Box.ino)

### Firmware Features

- Dual DHT22 sensor interfacing
- 12-bit ADC configuration
- Peak-to-peak acoustic measurement
- Consecutive-window acoustic filtering
- Non-blocking scheduling using millis()
- Structured climate data handling
- Enumerated alert states
- DHT22 error detection
- Automatic LCD page switching
- Active and passive buzzer control
- Serial debugging at 115200 baud

## ⏱️ Firmware Timing Configuration

| Parameter | Value |
|---|---|
| DHT22 Reading Interval | 2500 ms |
| Microphone Sampling Window | 50 ms |
| LCD Page Duration | 3000 ms |
| LCD Refresh Interval | 250 ms |
| ADC Resolution | 12-bit |
| ADC Range | 0 to 4095 |
| Passive Buzzer Frequency | 2000 Hz |
| Serial Baud Rate | 115200 |

## System Alert Logic

| Condition | LED Indicator | Buzzer |
|---|---|---|
| Normal operation | Green | OFF |
| High acoustic activity | Yellow | OFF |
| DHT22 sensor error | Yellow | OFF |
| Flame detected | Red | ON |

### Monitoring Parameters

- Internal temperature and humidity.
- External temperature and humidity.
- Acoustic activity using 12-bit ADC.
- Acoustic warning threshold: 1200 ADC peak-to-peak.
- Experimental flame detection.
- DHT22 readings every 2.5 seconds.
- Automatic LCD page switching every 3.5 seconds.

### Current Limitations

- Temperature and humidity threshold alerts are not yet implemented.
- Acoustic activity is monitored, but swarm prediction requires further validation.
- Flame detection is experimental and is not a certified fire safety system.
- Electrical reliability and long-term field testing are pending.

## 🔄 Working Principle

1. The internal DHT22 measures temperature and
   humidity inside the hive.

2. The external DHT22 measures surrounding
   environmental conditions.

3. The MAX9814 microphone acquires acoustic signals.

4. The STM32 calculates the peak-to-peak amplitude
   of microphone samples over 50 ms windows.

5. Sensor readings are processed using predefined
   temperature and acoustic thresholds.

6. The LCD automatically switches between internal
   climate, external climate and acoustic status.

7. LEDs and buzzers indicate the current alert state.

8. Sensor readings and status information are
   transmitted through the serial interface.

## 🧠 Technical Concepts Implemented

- ARM Cortex-M3 microcontroller architecture
- Analog-to-Digital Conversion (ADC)
- General Purpose Input/Output (GPIO)
- I2C communication
- Digital sensor interfacing
- Analog signal acquisition
- Peak-to-peak signal analysis
- Basic temporal filtering
- Transistor-based switching
- Embedded firmware development
- Non-blocking scheduling
- Sensor error handling
- Hardware debugging

## 📊 Prototype Results

The initial prototype demonstrated:

- Internal and external climate monitoring
- Real-time LCD data visualization
- Microphone response to acoustic variations
- LED-based status indication
- Audible warning operation
- Integration of multiple sensors with STM32

Detailed experimental measurements and field
validation will be documented in future updates.

The current system detects acoustic activity.
It does not yet reliably identify or predict
honey bee swarming.

[View Testing and Results Documentation](./Results/Testing-and-Results.md)


## 📸 Physical Prototype

### Complete Smart Honey Bee Box

![Complete Prototype](./complete-prototype.jpg)

### Normal Status Indication

![Normal Status](./normal-status.jpg)

### High Alert Indication

![High Alert](./high-alert-status.jpg)

### Internal Hardware Architecture

![Internal Hardware](./internal-hardware.jpg)

### Hardware Testing

![Hardware Testing](./hardware-testing.jpg)

### Internal Circuit Connections

![Hardware Connections](./hardware-connections.jpg)

## 🎥 Project Demonstration

[Download and Watch Prototype Demonstration](https://github.com/hareshragavan30-oss/Smart-Honey-Bee-Box-STM32/raw/refs/heads/main/prototype-demo.mp4)


## 📁 Repository Structure

    Smart-Honey-Bee-Box-STM32/
    ├── README.md
    ├── circuit-diagram.webp.png
    └── Firmware/
        └── Smart_Honey_Bee_Box/
            └── Smart_Honey_Bee_Box.ino

Additional hardware documentation, photographs,
experimental results and development resources
will be added in future updates.

## 💪 Advantages

- Continuous environmental monitoring
- Affordable embedded hardware
- Real-time local visualization
- Automated warning generation
- Modular hardware architecture
- Sensor error detection
- Expandable system design
- Potential for IoT integration

## ⚠️ Current Limitations

- Prototype-level testing
- Experimental temperature and acoustic thresholds
- No validated swarm prediction algorithm
- No frequency-domain acoustic classification
- No remote monitoring dashboard
- No long-term data storage
- Flame detection not implemented in current firmware
- Requires actual beehive testing
- Requires weather-resistant enclosure

## 🔮 Future Development

The long-term objective is to transform this
prototype into a complete intelligent
beekeeping product.

[View Complete Product Development Roadmap](./ROADMAP.md)

### Phase 1 - Advanced Hardware

- Hive weight monitoring using load cells
- Vibration and movement monitoring
- Additional environmental sensors
- Experimental flame detection
- Improved acoustic monitoring
- Power consumption optimization

### Phase 2 - IoT Integration

- Wireless connectivity
- Real-time web dashboard
- Cloud-based historical data storage
- Remote environmental monitoring
- Mobile notifications
- Sensor data visualization

### Phase 3 - Intelligent Monitoring

- Advanced acoustic signal processing
- FFT-based frequency spectrum analysis
- Machine learning-based swarm prediction
- Abnormal colony activity detection
- Predictive health monitoring
- Automated data analysis

### Phase 4 - Product Development

- Custom PCB design
- Compact hardware integration
- Solar-powered energy management
- Battery backup system
- Weather-resistant enclosure
- Real-world beehive testing
- Reliability and performance optimization

## 🌍 Potential Applications

- Smart beekeeping
- Precision agriculture
- Environmental monitoring
- Agricultural IoT
- Sustainable farming
- Embedded systems research

## 👥 Project Contributors

- Haresh Ragavan V
- Jeeva Adithiyan SK
- Jagadish V
- Kishore S
- 
## 🏫 Academic Information

**Institution:** Saveetha Engineering College

**Department:** Electronics and Communication Engineering

**Project Category:** Microcontroller and Microprocessor

**Domain:** Embedded Systems and Smart Agriculture

## 📈 Project Status

- [x] Initial hardware prototype
- [x] STM32 integration
- [x] Dual DHT22 interfacing
- [x] Acoustic activity monitoring
- [x] 12-bit ADC configuration
- [x] LCD display integration
- [x] LED and buzzer alert logic
- [x] Sensor error handling
- [x] Firmware documentation
- [ ] Corrected circuit diagram
- [ ] Advanced sensor integration
- [ ] IoT dashboard integration
- [ ] Cloud data storage
- [ ] Machine learning integration
- [ ] Swarm prediction validation
- [ ] Custom PCB development
- [ ] Solar power integration
- [ ] Real-world field testing
- [ ] Complete product development

## 📚 Technical References

- STM32F103C8T6 Datasheet
- STM32F1 Reference Manual (RM0008)
- DHT22 Sensor Datasheet
- MAX9814 Microphone Amplifier Datasheet
- STM32 Arduino Core Documentation
- Arduino IDE Documentation

---

### Learning Today. Building Tomorrow.

Developed with an interest in Embedded Systems,
Electronics, Hardware Development and
Sustainable Technology.
