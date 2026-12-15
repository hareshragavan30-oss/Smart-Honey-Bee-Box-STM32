
# Testing and Results

## Smart Honey Bee Box
### Health and Swarm Warning System

## 1. Testing Objective

To evaluate the functionality, reliability and
alert response of the STM32-based beehive
monitoring prototype.

## 2. Hardware Configuration

- STM32F103C8T6 Blue Pill
- Dual DHT22 temperature and humidity sensors
- MAX9814 acoustic sensor
- 16x2 I2C LCD
- Green, yellow and red LEDs
- Active and passive buzzers
- USB power supply

## 3. Firmware Configuration

| Parameter | Configured Value |
|---|---|
| ADC Resolution | 12-bit |
| Temperature Warning | 36°C |
| Temperature High Alert | 39°C |
| Acoustic Warning | 650 ADC counts |
| Acoustic High Alert | 1200 ADC counts |
| Acoustic Sampling Window | 50 ms |
| Consecutive Acoustic Windows | 3 |
| DHT22 Reading Interval | 2500 ms |
| LCD Page Duration | 3000 ms |
| Serial Baud Rate | 115200 |
| Passive Buzzer Frequency | 2000 Hz |

## 4. Functional Testing

| Test | Expected Output | Verification Status |
|---|---|---|
| Internal DHT22 | Temperature and humidity | Detailed records pending |
| External DHT22 | Temperature and humidity | Detailed records pending |
| MAX9814 | Acoustic amplitude | Detailed records pending |
| Normal Condition | Green LED | Prototype photo available |
| Warning Condition | Yellow LED and passive buzzer | Detailed records pending |
| High Alert | Red LED and active buzzer | Prototype photo available |
| Sensor Failure | Yellow LED and error indication | Pending verification |
| LCD Page Switching | Automatic display switching | Detailed records pending |
| Serial Monitoring | Real-time sensor data | Detailed records pending |

## 5. Alert Logic

| Condition | LED | Buzzer |
|---|---|---|
| Normal | Green | OFF |
| Warning | Yellow | Passive buzzer |
| High Alert | Red | Active buzzer |
| Sensor Error | Yellow | OFF |

High alert conditions take priority over
sensor errors and warning conditions.

## 6. Physical Prototype Evidence

### Complete Prototype

![Complete Prototype](../complete-prototype.jpg)

### Normal Status

![Normal Status](../normal-status.jpg)

### High Alert Status

![High Alert](../high-alert-status.jpg)

### Internal Hardware

![Internal Hardware](../internal-hardware.jpg)

### Hardware Testing

![Hardware Testing](../hardware-testing.jpg)

### Hardware Connections

![Hardware Connections](../hardware-connections.jpg)

## 7. Demonstration Video

[Download and Watch Prototype Demonstration](https://github.com/hareshragavan30-oss/Smart-Honey-Bee-Box-STM32/raw/refs/heads/main/prototype-demo.mp4)

## 8. Experimental Measurements

Detailed numerical measurements and serial
monitor logs will be added during further
hardware testing.

No fabricated or unverified experimental
measurements are included.

## 9. Future Validation

- Temperature sensor accuracy
- Humidity sensor accuracy
- Acoustic threshold calibration
- Alert response time
- False alarm analysis
- Long-duration reliability
- Power consumption
- Real-world beehive testing
- Swarm prediction accuracy

## 10. Conclusion

The prototype demonstrates the implementation
of an STM32-based environmental and acoustic
monitoring system with automated alerts.

Further experimental testing and real-world
validation are required before commercial
deployment.

The current alert thresholds are experimental
and are not scientifically validated swarm
prediction indicators.

## 11. Product Development

[View Product Development Roadmap](../ROADMAP.md)

[Return to Main Project](../README.md)
