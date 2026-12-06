# Romi Control Shield

![Circuit Board Top View](extras/Romi-Control-Shield_Front.png)

> [!WARNING]
> This design is currently a work in progress.

This is an Arduino-type shield for use with the Pololu Romi chassis.
It connects an Arduino board to the batteries, encoders, and motor driver without wires and adds interfaces for an RC receiver, laser scanner, and I2C.
It also connects the motor driver to the motors and batteries.

> [!NOTE]
> The remainder of this document are my development notes and may or may not be coherent.

``` mermaid
graph LR
  BATT[Battery] --> UNO
  EL[Left Encoder] --> UNO
  ER[Right Encoder] --> UNO
  LS[LiDAR] --> UNO
  IMU --> UNO
  RC[RC Receiver] --> UNO
  UNO --> MD[Motor Driver]
  MD --> ML[Left Motor]
  MD --> MR[Right Motor]

```

## Interfaces

### Arduino UNO
- Target Arduino Boards
  - UNO Q (Primary)
  - UNO R3
  - UNO R3 SMD
  - UNO R4 Minima
  - UNO R4 WIFI

### Batteries
- Two Batteries: one of four AA cells, one of two AA cells
- Romi Battery Contacts

### Motors and Encoders
- Two Connectors: Left and Right
- 6-Position 0.1" Short Sockets
- Left Pins
  1. MTR- (ML-)
  2. MTR+ (ML+)
  3. 5V (Encoder Power)
  4. ENCB (ELB)
  5. ENCA (ELA)
  6. GND
- Right Pins
  1. MTR+ (MR+)
  2. MTR- (MR-)
  3. 5V (Encoder Power)
  4. ENCA (ERA)
  5. ENCB (ERB)
  6. GND
  
### QWIIC
- 4-Pin JST SH
- As per SparkFun QWIIC specification
- Pins
  1. GND
  2. 3.3V
  3. SDA (3.3V)
  4. SCL (3.3V)


### Remote Control
- Two Channels
- One 2x3 0.1" Pin Header
- Pins
  1. CH0 (5V)
  2. CH1 (5V)
  3. 5V
  4. 5V
  5. GND
  6. GND

### LIDAR
- 5-Pin JST XH
- Pins
  1. 5V
  2. RX (From LIDAR to UNO) (3.3V)
  3. TX (To LIDAR from UNO) (3.3V)
  4. GND
  5. MOTOCTL (PWMLS)
  
### Power Switch
- Slide Switch

### Reset Button
- Momentary Pushbutton
- Resets UNO Microcontroller

### User Switch
- Slide Switch

