# H2-Rover-Project

## About

The H2-Rover is an autonomous robotic rover.

The rover is designed to use a hydrogen fuel cell to power the sensors for navigating a challenge course autonomously, and collect and transmit environmental data.

This README is written for someone who wants to take this code and run it on **their own rover**. The code is tuned to our specific hardware, course, and lighting, so most of what follows is a checklist of what you need to change.

## Software setup

The project uses [PlatformIO](https://platformio.org/). Folow the installation instructions and user guide found [here](https://docs.platformio.org/en/latest/integration/ide/vscode.html) to set up your environment.

> **Arduino IDE users:** the project is not set up for the Arduino IDE. It can be converted, but you will need to move everything into a sketch folder, install the libraries by hand, and fix the `#include` paths.

## Project layout

```
include/
    motors/             Motor controls
    sensors/            Sensor controls
    telemetry/          Logic for data transmission
    Pins.h              Pin assignments for every device
    PathPlans.h         Controlling which path the rover plans to take
src/                
    (Same folders layout as include)
    main.cpp            Sketch for running the competition
    
test/               Hardware test sketches
platformio.ini      Build environments
```

| Class | Job |
| ----- | --- |
| `Motor` | Controls the movement of one motor |
| `MotorCoordinator` | Coordinates the movement of both motors |
| `ColorSensor` | Reads raw RGBC |
| `TemperatureSensor`| Reads temperature and humidty |
| `TurbiditySensor` | Reads turbidty and returns it in NTU |
| `Navigator` | Coordinator of the color sensor and motors to traverse the different paths|
| `Button` | Simulates a button with a jumper cable |
| `WiFiConnection` | Responsible for the arduino's connection to the competition's wifi |
| `ServerLink` | A connection to the server |

| Namespace | Path | Job |
| --------- | ---- | --- |
| `Telemetry` | /include/telemetry/Telemetry.h |Constants responsible for the transmission of data |
| `ColorMatching` | /include/sensors/ColorMatching.h| Constants responsible for matching color sensor readings to colors |                                                    |
| `MotorPwm` | /include/Navigator.h | Motor PWM constants for different types of turns the navigator uses |
| `MotorTiming` | /include/Navigator.h | Motor timing constants for lengths of the types of turns that the navigator uses |
| `PathPlan` | /include/PathPlan.h | Constants for controlling which path the rover plans to take |



## How the competition program runs

`main.cpp` loops over the plans in `PathPlan`. For each one:

1. Waits for a button press to begin.
2. Follow the first segment to the checkpoint.
3. Adjusts heading to easy, medium, or hard path.
4. Follows the second segment to right before the terrain
5. Turns up PWM and drives straight through the terrain segment.
5. **tap** button to retry the second segment. Once finished the motors will disarm.
6. Unless the plan skips it, **hold** the button to start collecting and sending measurements until the button is pressed again.

## What to change for your rover

Work through this list roughly in order. Test each item before moving on (see [Tests](#tests)).

### 1. Pins (`Pins.h`)

Change these pins to match the wiring on your Arduino

- The PWM pins have to be PWM capable (marked with '~') on your board.
- The turbidity sensor uses one of the Analog Pins.
- The color sensor uses the board's SDA/SCL pins, so don't need to worry about that configuring that.

### 2. Motor tuning (`MotorPwm` and `MotorTiming` in `Navigator.h`)

These are the values will DEFINITELY to need tuning

Go through the Doxygen comments to understand what moves the 


PWM values are `uint8_t` everywhere. A multiplier that pushes a value past 255 will wrap around silently, so check any new numbers.

Motors have a deadband: below some PWM the wheels will not turn at all, and the battery level changes it. Tune on a charged battery, and re-check when it runs low.

### 4. Color sensor calibration (the biggest job)

Our color classification uses hand-calibrated values and **will not work on your course as-is**. Lighting, sensor height, and the printed or painted colors all change the readings.

1. Mount the sensor at a fixed height from the surface (ours is about 1.25 mm) and keep it there. Any change in height shifts every reading.
2. Run the color sensor test and record about 20 readings per color, then average them.
3. Update the reference color table with your averaged values for each color on your course (white, black, green, blue, purple, pink, yellow, and so on).
4. Update the clear-channel thresholds that separate black, floor, and white, since those are hard to tell apart from RGB ratios alone. Brightness (the clear channel) is what separates them.
5. Re-check `MAX_DISTANCE`, the largest distance from a reference color before a reading is called Unknown. Too small and everything is Unknown, too large and colors get confused.
6. Recalibrate if the room lighting changes. Calibrating in the room where you will run is best.

The sensor's integration time and gain are set in the `ColorSensor` class. If you change them, you must recalibrate, and keep `SETTLE_MS` at least twice the integration time.

### 6. Sensors

- **Temperature and humidity.** Change the pin in `Pins.h`. If you use a different sensor than the DHT11, replace the reads in `TemperatureSensor`.
- **Turbidity.** The conversion from voltage to NTU uses a polynomial fitted to our sensor, and the board's ADC must be in 10-bit mode (0 to 1023). A different sensor, supply voltage, or board needs a new calibration. `TurbiditySensor` averages many readings to reduce noise, and the sample count and spacing are constants in that class.


### 2. Network and server (`Telemetry.h`)

- **WiFi name and password.** Set these to your network. Do not commit real credentials to a public repo.
- **Server IP and port.** Set the endpoint to the machine that will receive the data. The IP is stored as four bytes so it can be a compile-time constant. If the server's IP changes (DHCP can do this), the rover will log "Unable to connect to server" forever.
- **Team ID.** The handshake sent once per connection is `{"team_id": "<your id>"}`.
- **JSON keys.** Check what key names your server expects. Our course example server spelled the turbidity key `turbility`, while our code sends `turbidity`. A mismatch means the value silently goes missing.
- **Message interval.** `MESSAGE_INTERVAL_MS` controls how often samples are taken in the sending loop.

## Tests

Each component has its own PlatformIO environment, so you can check one piece of hardware at a time before running the full course. Run a test by selecting its environment, uploading, and opening the Serial Monitor at 9600 baud.

```
pio run -e <environment-name> -t upload
pio device monitor -b 9600
```

Environment names are listed in `platformio.ini` (use hyphens or underscores in names, because spaces need quoting on the command line).

| Test | What it checks | What a pass looks like |
| ---- | -------------- | ---------------------- |
| Motor coordination | Both motors, STBY, forward, left, right, stop | Wheels spin the right way for each command and stop on `stop()` |
| Color sensor | Sensor initializes and returns RGBC; classification | The printed color matches what is under the sensor. Use this to collect calibration data |
| Server link (`test/telemetry`) | WiFi join, TCP connect, handshake, sending a message | Log shows the connection to the server, then "Message was successfully sent", and the server prints the message |
| Temperature / humidity | DHT11 reads | Plausible values that change when you breathe on the sensor |
| Turbidity | Analog reads and NTU conversion | Clear water reads low, murky water reads higher |
| Button | Tap, double tap, and hold detection | Each gesture prints the right state |
| Navigator / full course | Line following on a real course | Rover completes the course |

> The test list above reflects the test sketches we know about. Check `platformio.ini` and the `test/` folder for the exact environments in your copy, and update this table to match.

**Suggested order:** motors, then color sensor (and calibration), then Navigator on a short straight line, then the full course, then network and sensors, then everything together.

## Troubleshooting

| Symptom | Likely cause |
| ------- | ------------ |
| Motors do not move | STBY not armed (call `arm()` after `begin()`), motor battery not connected, wrong pins, or PWM too low to overcome the deadband |
| Color sensor fails to initialize | Wiring (SDA/SCL, power, GND), sensor not powered from the right rail, or no common ground |
| Colors are classified as Unknown or wrong | Recalibrate. Check sensor height and room lighting |
| Rover wanders off the line | PWM too high for the step length, or `SETTLE_MS` too short so the rover is still rolling when it reads |
| Terrain segment stalls | Terrain multiplier too low, or the battery is low |
| Log shows "WiFi timed out" | Wrong SSID or password, or the network is 5 GHz only (the R4 needs 2.4 GHz) |
| Log shows "Unable to connect to server" repeatedly | Wrong server IP or port, server not running, server not listening on `0.0.0.0`, firewall, or a second client already connected |
| Server connects but data is missing | JSON key names do not match what the server expects |
| No log output | `Serial.begin(9600)` / `Log.begin(...)` not reached, wrong baud rate, or the log level is too high for the message |

## Competition notes

These were the rules for our course. Check your own.

- After each path attempt (easy, medium, hard), the rover must record and wirelessly transmit temperature, humidity, and turbidity.
- The Arduino must run on a 9 V battery. A laptop is only for uploading and receiving data.
- The fuel cell must power the sensors at the final station on every attempt.
