# Wiring

## Overview

```
  2x 18650 (7.4 V)
   (+)       (-)
    |         |
 [switch]     +--------------------+-------------------> Arduino GND
    |                              |                     servo GND (brown)
    +-----------------+            |                     HC-SR04 GND
    |                 |            |
    v                 v            v
 Arduino VIN   +---------------------------------------+
               | +12V            L298N            GND  |
               |                               5V out  |---> servo + (red)
               | ENA IN1 IN2    IN3 IN4 ENB            |
               +--^---^---^------^---^---^-------------+
                  |   |   |      |   |   |     OUT1 OUT2 --> left motor
                 D5  D8  D9    D10 D11  D6     OUT3 OUT4 --> right motor

 +--------------+
 | Arduino Uno  |
 |          D7  |---> TRIG  \
 |          D4  |<--- ECHO   |  HC-SR04, sits on top of the servo
 |          5V  |---> VCC   /
 |          D3  |---> servo signal (orange)
 +--------------+
```

All GNDs are connected: battery (-), L298N, Arduino, servo, sensor. Forgetting one is the classic mistake.

## Power

| From | To | |
|---|---|---|
| Battery (+) | switch | |
| Switch | L298N `+12V` | it's called 12V but 7.4 V is fine |
| Switch | Arduino `VIN` | **not** to the 5V pin, that kills the Arduino |
| Battery (-) | L298N `GND` | |
| L298N `GND` | Arduino `GND` | common ground |

Leave the 5V jumper on the L298N, then its `5V` terminal is an **output**. Only the servo goes there. **Don't connect it to the Arduino 5V pin**, those are two different
regulators and they shouldn't fight each other.

## HC-SR04

| HC-SR04 | Arduino |
|---|---|
| VCC | 5V |
| TRIG | 7 |
| ECHO | 4 |
| GND | GND |

## SG90 servo

| Servo wire | Goes to | |
|---|---|---|
| orange / yellow (signal) | Arduino 3 | |
| red (+) | L298N `5V` terminal | the servo pulls big current peaks, from the Arduino 5V pin it can cause resets |
| brown / black (-) | GND | |

A 470 uF capacitor (10 V or more) between servo + and - helps against jitter. Mind the polarity, the stripe is minus.

## L298N

| L298N | Goes to | |
|---|---|---|
| ENA | Arduino 5 | take the jumper off first |
| IN1 | Arduino 8 | |
| IN2 | Arduino 9 | |
| IN3 | Arduino 10 | |
| IN4 | Arduino 11 | |
| ENB | Arduino 6 | take the jumper off first |
| OUT1, OUT2 | left motor | wrong direction? Swap the two wires |
| OUT3, OUT4 | right motor | same |

## Before you switch on

- [ ] Battery + and - the right way round
- [ ] Battery goes to VIN, not to 5V
- [ ] L298N 5V goes only to the servo
- [ ] All GNDs connected
- [ ] ENA and ENB jumpers off, 5V jumper on
- [ ] The sensor cable is long enough for the head to turn both ways
