# Obstacle Avoiding Robot

**Project by Adityaraj Dawar**

A small robot that drives around by itself and tries not to hit things. An ultrasonic sensor sits on a servo, like a head. When something is in the way the robot stops,
looks right and left, and goes where there is more space.

Arduino Uno, HC-SR04, SG90 servo, L298N and two BO motors. A Nano works with the same pin numbers.

## How it measures distance

The HC-SR04 sends a short ultrasonic ping (40 kHz, we can't hear it) and waits for the echo. The ECHO pin stays HIGH for as long as the sound was travelling. `pulseIn()` measures
that time in microseconds.

Sound travels at about 340 m/s, that's 0.034 cm per microsecond. The sound goes to the obstacle **and back**, so we divide by 2:

$$\text{distance} = \frac{\text{duration} \times 0.034}{2}$$

Example: 1176 us gives `1176 * 0.034 / 2 = 20 cm`, exactly our stop distance.

If no echo comes back, `pulseIn()` returns 0. That doesn't mean 0 cm! The code tries three times and then counts it as "far away".

## How it decides

```
            measure in front
                  |
        more than 20 cm? --yes--> drive forward, measure again
                  |
                  no
                  |
      stop, back up a bit, servo right: measure, servo left: measure
                  |
      both sides blocked --> turn around
      left has more space --> turn left
      otherwise --> turn right
                  |
           servo to the middle, start again
```

After every servo move the code waits 400 ms. Without that it measures while the head is still turning, and you get the distance to somewhere else.

## Pins

| Arduino | Goes to |
|---|---|
| 7 | HC-SR04 TRIG |
| 4 | HC-SR04 ECHO |
| 3 | servo signal (orange or yellow wire) |
| 5 (PWM) | L298N ENA, left motor speed |
| 8, 9 | L298N IN1, IN2 |
| 6 (PWM) | L298N ENB, right motor speed |
| 10, 11 | L298N IN3, IN4 |
| VIN, GND | battery (after the switch) |

**Don't move ENA or ENB to pin 9 or 10.** The Servo library uses the timer of those two pins, so `analogWrite()` doesn't work there any more.

Full wiring: [docs/wiring_diagram.md](docs/wiring_diagram.md). Parts and prices: [docs/bom.csv](docs/bom.csv).

## Getting it running

1. Wire everything with the battery **out**. Check + and - twice.
2. Pull the jumpers off ENA and ENB on the L298N. Leave the 5V jumper on.
3. Open `code/obstacle_avoider/obstacle_avoider.ino` in the Arduino IDE, choose *Arduino Uno*, upload. If it can't find `Servo.h`, install "Servo" in the Library Manager.
4. **Center the servo first:** switch on *before* you screw the sensor on. The servo goes to 90 degrees. Now mount the sensor looking straight ahead.
5. Open the Serial Monitor (9600 baud) and hold your hand in front of the sensor. The number should match a ruler, more or less.
6. **Wheels in the air**, hand in front: it should stop, go backwards, look right, look left and turn.
7. Put it on the floor and set `TURN_TIME` until it turns about 90 degrees.

## When it doesn't work

| Problem | Try this |
|---|---|
| Nothing makes sense at all | **GND of Arduino, L298N, servo, sensor and battery must be connected together.** Check this first |
| Servo jitters or the Arduino restarts | not enough power. Servo red wire to the L298N 5V terminal and **not** to the Arduino, charge the battery, put a 470 uF capacitor across the servo + and - |
| Always 400 in the Serial Monitor | no echo: TRIG and ECHO swapped, or no 5 V at the sensor |
| Always stops, nothing in front | sensor sees the floor or its own chassis. Tilt it up a little |
| Hits walls at an angle | the sound bounces away and never comes back, so the robot thinks it's free. Normal for this sensor, drive slower |
| Doesn't see curtains, chair legs, cushions | soft things swallow the sound and thin things reflect too little |
| Looks left when it should look right | servo is mounted upside down, swap `LOOK_LEFT` and `LOOK_RIGHT` |
| Turns towards the obstacle | left and right motor are swapped |
| One wheel spins backwards | swap the two wires of that motor |
| Drives in a curve | BO motors are never the same. Give the faster one a bit less speed |
| Turns too far with a full battery | normal, we turn by time. Set `TURN_TIME` again |
| Always full speed | ENA/ENB jumpers are still on |

## Batteries, please read

18650 cells can burn if you short them.

* Use protected cells, or a 2S protection board (BMS).
* Never put them in the wrong way round. The holder doesn't stop you.
* Take them out for charging and use a proper Li-ion charger.
* Stop when the pack is below about 6.4 V.

## Ideas for later

Check more angles than two, slow down when something gets close, or add two IR sensors at the corners for the walls the ultrasonic one doesn't see.
