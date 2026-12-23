# AeroDrive: Hand Gesture Controlled Car

A four-wheel car driven by tilting your hand. A glove carries an Arduino Nano and an MPU6050; it turns the tilt into a direction and a speed and sends them over an nRF24L01 radio to an Arduino UNO on the car, which drives the motors through an L298N.

<p align="center">
  <img src="media/glove.jpg" width="45%" alt="Transmitter glove">
  <img src="media/car-top.jpg" width="45%" alt="The car from above">
</p>

Robotics course project.

**Demo video:** [watch on Google Drive](https://drive.google.com/drive/folders/1TTzs2qtvb-BZxCSPNW8v1Nhq3jXnXp3P)

## Gallery

| Side view | Transmitter | Transmitter board | Prototype |
|---|---|---|---|
| <img src="media/car-side.jpg" width="200" alt="Car side view"> | <img src="media/transmitter.jpg" width="200" alt="Transmitter with batteries"> | <img src="media/transmitter-board.jpg" width="200" alt="Transmitter board"> | <img src="media/prototype.jpg" width="200" alt="Breadboard prototype"> |

| Car and glove | Powered on | Testing |
|---|---|---|
| <img src="media/car-and-glove.jpg" width="260" alt="Car and glove"> | <img src="media/car-powered.jpg" width="260" alt="Car powered on"> | <img src="media/testing.jpg" width="260" alt="Testing with a breadboard"> |

## How it works

```mermaid
flowchart LR
    MPU[MPU6050] --> NANO[Arduino Nano]
    NANO --> TX[nRF24L01]
    TX -. radio .-> RX[nRF24L01]
    RX --> UNO[Arduino UNO]
    UNO --> L298[L298N] --> M[4 motors]
```

1. The button on A0 turns transmission on or off; the LED shows the state.
2. Pitch and roll are calculated from the accelerometer. Tilts under 8° mean stop.
3. The tilt direction picks one of 8 commands; the tilt amount picks a speed from 1 to 5 (maximum at 35°).
4. A 2-byte packet `[command, speed]` is sent about every 50 ms.
5. The car applies it using a Timer2 software PWM (about 100 Hz).

| Command | Movement |
|---|---|
| 0 | Stop |
| 1 / 5 | Turn left / right on the spot |
| 2 / 4 | Forward left / right |
| 3 / 7 | Forward / backward |
| 8 / 6 | Reverse left / right |

## Hardware

<img src="media/car-top.jpg" width="500" alt="Car electronics">

| Part | Qty | Role |
|---|---|---|
| 4WD car kit | 1 | Chassis, motors, wheels |
| Arduino UNO | 1 | Car controller |
| Arduino Nano | 1 | Glove controller |
| nRF24L01 module | 2 | Radio link |
| MPU6050 | 1 | Measures hand tilt |
| L298N motor driver | 1 | Drives the motors |
| General purpose PCB | 2 | Glove and car boards |
| Male/female pin headers | 4 | Mounting the modules |
| 47 µF capacitor | 2 | Steadies the radio supply |
| LED, resistor and switch | 1 set | Status light and control |
| 18650 Li-ion battery | 4 | Power |
| Battery holder | 4 | Holds the cells |
| Li-ion battery charger | 1 | Charging |
| Jumper wires | | Connections |

More detail: [docs/HARDWARE.md](docs/HARDWARE.md).

## Wiring

- [Transmitter_Circuit](https://app.cirkitdesigner.com/project/2b573d42-aaac-4c13-bbc7-bb39953ae1ed) (glove)
- [Receiver_Circuit](https://app.cirkitdesigner.com/project/599a3548-f669-49e8-b7b4-97b21c53a9e8) (car)

| Signal | Nano (glove) | UNO (car) |
|---|---|---|
| nRF24L01 CE / CSN | D9 / D10 | D7 / D8 |
| nRF24L01 MOSI / MISO / SCK | D11 / D12 / D13 | D11 / D12 / D13 |
| MPU6050 SDA / SCL | A4 / A5 | |
| Button / LED | A0 / D8 | |
| Left motors backward / forward | | D2 / D3 |
| Right motors backward / forward | | D4 / D5 |

> The nRF24L01 runs on 3.3 V. Do not connect its supply to 5 V.

## Repository structure

```
firmware/Remote_Control2/   Transmitter sketch (Nano)
firmware/Car_Unit2/         Receiver sketch (UNO)
simulation/                 Webots world and controllers
docs/                       Hardware and design notes
media/                      Photos
```

## How to run

### Hardware

1. In the Arduino IDE, install the **NRFLite** and **MPU6050** libraries.
2. Upload `Remote_Control2.ino` to the Nano and `Car_Unit2.ino` to the UNO.
3. Power both, press the glove button, then tilt your hand.

### Simulation (Webots R2025a)

Open `simulation/worlds/empty.wbt` and press play. An internet connection may be needed on first load. Click the 3D view, then use:

| Key | Action |
|---|---|
| W / S | Forward / backward |
| A / D | Turn left / right |
| Q / E | Forward left / right |
| Z / C | Reverse left / right |
| 1 to 5 | Speed |
| Space | Stop |

The simulation uses the keyboard in place of the hand tilt.

## Known limitation

The car firmware has no signal timeout: if the radio link is lost, the car keeps running the last command. The simulation stops after 0.5 s without a signal.

## Documentation

- [Hardware and wiring](docs/HARDWARE.md)
- [Design: control, protocol and PWM](docs/DESIGN.md)

## Team

- Shahd Abdullah
- Shahd Anwar
- Habiba Hossam
- Rahma Mahmoud
- Asel Mohamed
- Doha Mahmoud
- Abdulrahman Ahmed
- Hamdy Nasser

## بالعربي

عربية بأربع عجلات بتتحكم فيها بحركة إيدك: الجوانتي فيه حساس MPU6050 بيقيس الميل، والـ Arduino Nano بيبعت الأمر بالراديو، والـ Arduino UNO على العربية بيحرك المواتير.
