# Temperature-Based Fan Speed Controller

An Arduino-based embedded system that automatically adjusts DC fan speed in proportion to real-time temperature readings, using PWM motor control.

## How it works
1. An **LM35 temperature sensor** continuously measures ambient temperature and sends an analog signal to the Arduino.
2. The Arduino converts this analog reading into degrees Celsius.
3. Fan speed is controlled using **PWM (Pulse Width Modulation)**:
   - Below 25°C → Fan OFF
   - Between 25°C–40°C → Fan speed increases proportionally with temperature
   - At or above 40°C → Fan runs at full speed
4. This approach is more efficient and quieter than a simple ON/OFF fan, since speed scales smoothly with heat.

## Hardware Used
- Arduino Uno/Nano
- LM35 Temperature Sensor
- DC Fan/Motor (driven via transistor or motor driver module — not connected directly to the Arduino pin)

## Wiring
| Component      | Arduino Pin |
|-----------------|-------------|
| LM35 OUT        | A0          |
| Fan (via driver)| D9 (PWM)    |

## Skills Applied
- Embedded programming (Arduino/C++)
- Analog sensor interfacing
- PWM-based motor speed control
- Real-time system logic

## What I Learned
This project helped me understand analog-to-digital signal conversion, how to translate sensor readings into meaningful control signals, and how PWM can be used to control motor/fan speed smoothly instead of simple ON/OFF switching.
