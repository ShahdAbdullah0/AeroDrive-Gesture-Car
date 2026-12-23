# Design

## Tilt control

Pitch and roll come from the accelerometer. A tilt smaller than 8 degrees means stop. The direction of the tilt is split into eight 45 degree sectors, and the amount of tilt (8 to 35 degrees) sets a speed from 1 to 5.

## Radio protocol

The glove (radio ID 0) sends two bytes to the car (radio ID 1) about every 50 ms: `[command, speed]`. Turning transmission off sends one stop packet.

## Motor PWM

Timer2 interrupts every 100 µs and switches the four motor pins, giving 100 duty steps at about 100 Hz. Speed levels map to 20-100% duty. In diagonal moves the inner side runs at a quarter of the outer side.

## Simulation

In Webots, a keyboard controller sends `command,speed` through an emitter, and the car controller receives it on the same channel. The car stops if nothing arrives for 0.5 s.
