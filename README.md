# H2-Rover-Project

## About

The H2-Rover is an autonomous robotic rover.

The rover is designed to use a hydrogen fuel cell to power the sensors for navigating a challenge course autonomously, and collect and transmit environmental data.

This README is written for someone who wants to take this code and run it on **their own rover**. The code is tuned to our specific hardware, course, and lighting, so most of what follows is a checklist of what you need to change.

## Getting started (starter code setup)

This repository is designed to be used as **starter code** for your team's rover. Follow these steps to create your own copy and get it building on your machine.

### 1. Fork the repository

1. Click the **Fork** button in the top-right corner of this GitHub repository to create a copy under your own GitHub account (or your team's organization).
2. Clone **your fork** to your computer:
   ```bash
   git clone https://github.com/<your-username>/H2-Rover-Project.git
   cd H2-Rover-Project
   ```
3. *(Optional)* If you are working in a team, add your teammates as collaborators on your fork under **Settings → Collaborators**.

### 2. Install PlatformIO

The project uses [PlatformIO](https://platformio.org/) targeting the **Arduino Uno R4 WiFi**.

1. Install [Visual Studio Code](https://code.visualstudio.com/).
2. Open VS Code, go to **Extensions** (`Ctrl+Shift+X` / `Cmd+Shift+X`), search for **PlatformIO IDE**, and click **Install**.
3. Restart VS Code when prompted.
4. Open your cloned `H2-Rover-Project` folder in VS Code (**File → Open Folder...**). PlatformIO will automatically detect `platformio.ini` and download the required board package and libraries (`DHT sensor library`, `Adafruit TCS34725`, and `ArduinoLog`).

For more details, see the official [PlatformIO VS Code guide](https://docs.platformio.org/en/latest/integration/ide/vscode.html).

> **Arduino IDE users:** This project is not set up for the Arduino IDE. It can be converted, but you will need to move everything into a sketch folder, install the libraries by hand, and fix the `#include` paths.

### 3. Build and upload

Connect your Arduino Uno R4 WiFi over USB, then either use the PlatformIO toolbar at the bottom of VS Code (checkmark to build, arrow to upload, plug icon for Serial Monitor) or run from the PlatformIO terminal:

```bash
# Build the main competition program
pio run -e main

# Upload to the board
pio run -e main -t upload

# Open the Serial Monitor at 9600 baud
pio device monitor -b 9600
```

Once it builds and uploads, work through [What to change for your rover](#what-to-change-for-your-rover) to configure your pins, motors, color sensor, and network settings.

## Project layout

```
include/
    motors/             Motor controls
    sensors/            Sensor controls
    telemetry/          Logic for data transmission
    Pins.h              Pin assignments for every device
    PathPlan.h          Controlling which path the rover plans to take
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
| `TemperatureSensor` | Reads temperature and humidity |
| `TurbiditySensor` | Reads turbidity and returns it in NTU |
| `Navigator` | Coordinator of the color sensor and motors to traverse the different paths|
| `Button` | Simulates a button with a jumper cable |
| `WiFiConnection` | Responsible for the arduino's connection to the competition's wifi |
| `ServerLink` | A connection to the server |

| Namespace | Path | Job |
| --------- | ---- | --- |
| `Telemetry` | /include/telemetry/Telemetry.h |Constants responsible for the transmission of data |
| `ColorMatching` | `/include/sensors/ColorMatching.h` | Constants responsible for matching color sensor readings to colors |
| `MotorPwm` | /include/Navigator.h | Motor PWM constants for different types of turns the navigator uses |
| `MotorTiming` | /include/Navigator.h | Motor timing constants for lengths of the types of turns that the navigator uses |
| `PathPlan` | /include/PathPlan.h | Constants for controlling which path the rover plans to take |



## How the competition program runs

`main.cpp` loops over the plans in `PathPlan`. For each one:

1. Waits for a button press to begin.
2. Follow the first segment to the checkpoint.
3. Adjusts heading to easy, medium, or hard path.
4. Follows the second segment to right before the terrain
5. Turns up PWM and drives straight through the terrain segment, then stops and disarms the motors.
6. Choose what to do next with the button:
   - **Single tap** to retry the second segment.
   - **Double tap** to start collecting and sending sensor measurements until the button is pressed again.
   - **Hold** to skip data transmission and move on to the next path attempt.

## What to change for your rover

Work through this list roughly in order. Test each item before moving on (see [Tests](#tests)).

### 1. Pins (`Pins.h`)

Change these pins to match the wiring on your Arduino

- The PWM pins have to be PWM capable (marked with '~') on your board.
- The turbidity sensor uses one of the Analog Pins.
- The color sensor uses the board's SDA/SCL pins, so don't need to worry about that configuring that.

### 2. Motor tuning (`MotorPwm` and `MotorTiming` in `Navigator.h`)

These values will definitely need tuning for your chassis and battery. Read the Doxygen comments in `include/Navigator.h` to see what each PWM and timing constant controls.

PWM values are `uint8_t` (0–255) everywhere. Going past 255 will wrap around silently, so double-check any new values.

Motors have a deadband: below some PWM the wheels will not turn at all, and the battery level changes it. Tune on a charged battery, and re-check when it runs low.

### 3. Color sensor calibration (the biggest job)

Our color classification uses hand-calibrated values and **will not work on your course as-is**. Lighting, sensor height, and the printed or painted colors all change the readings.

1. Mount the sensor at a fixed height from the surface (ours is about 1.25 mm) and keep it there. Any change in height shifts every reading.
2. Run the color sensor test and record about 20 readings per color, then average them.
3. Update the reference color table with your averaged values for each color on your course (white, black, green, blue, purple, pink, yellow, and so on).
4. Update the clear-channel thresholds that separate black, floor, and white, since those are hard to tell apart from RGB ratios alone. Brightness (the clear channel) is what separates them.
5. Re-check `MAX_DISTANCE`, the largest distance from a reference color before a reading is called Unknown. Too small and everything is Unknown, too large and colors get confused.
6. Recalibrate if the room lighting changes. Calibrating in the room where you will run is best.

The sensor's integration time and gain are set in `ColorSensor`. If you change `INTEGRATION_TIME`, update `INTEGRATION_TIME_MS` to match, recalibrate, and keep `SETTLE_MS` at least 1.5–2x the integration time.

### 4. Sensors

- **Temperature and humidity.** Change the pin in `Pins.h`. If you use a different sensor than the DHT11, replace the reads in `TemperatureSensor`.
- **Turbidity.** The conversion from voltage to NTU uses a polynomial fitted to our sensor, and the board's ADC must be in 10-bit mode (0 to 1023). A different sensor, supply voltage, or board needs a new calibration in `TurbiditySensor`.

### 5. Network and server (`WiFiConnection.h` and `Telemetry.h`)

- **WiFi name and password (`WiFiConnection.h`).** Set `SSID` and `PASSWORD` to your network. Do not commit real credentials to a public repo.
- **Server IP and port (`Telemetry.h`).** Set `ENDPOINT` to the machine that will receive the data. The IP is stored as four bytes so it can be a compile-time constant. If the server's IP changes (DHCP can do this), the rover will log "Unable to connect to server" forever.
- **Team ID (`Telemetry.h`).** The handshake sent once per connection is `{"team_id": "<your id>"}` in `TEAM_ID_MSG`.
- **JSON keys (`Telemetry.h`).** Check what key names your server expects in `serializeMeasurements()`. Our course example server spelled the turbidity key `turbility`, while our code sends `turbidity`. A mismatch means the value silently goes missing.
- **Message interval (`Telemetry.h`).** `MESSAGE_INTERVAL_MS` controls how often samples are taken in the sending loop.

## Tests

Each component has its own PlatformIO environment, so you can check one piece of hardware at a time before running the full course. Run a test by selecting its environment, uploading, and opening the Serial Monitor at 9600 baud.

```
pio run -e <environment-name> -t upload
pio device monitor -b 9600
```

Environment names are listed in `platformio.ini` (use hyphens or underscores in names, because spaces need quoting on the command line).

| Environment | What it checks | What a pass looks like |
| ----------- | -------------- | ---------------------- |
| `single_motor_test` | One motor at a time (forward, backward, brake) | Wheel spins forward, backward, and stops cleanly |
| `color_calibration_test` | Averages 20 raw & normalized RGBC readings | Stable readings you can copy into `ColorMatching.h` |
| `color_classification_test` | Live color classification | Printed color matches what is under the sensor |
| `button_test` | Tap, double tap, and hold detection | Each gesture prints the right state |
| `temperature_sensor_test` | DHT11 temperature & humidity reads | Plausible values that change when you breathe on the sensor |
| `turbidity_sensor_test` | Analog reads and NTU conversion | Clear water reads low, murky water reads higher |
| `wifi_connection_test` | Connecting to the configured 2.4 GHz WiFi | Logs "WiFi connected!" |
| `server_link_test` | WiFi join, TCP connect, and sending a test message | Logs "Message was successfully sent", and the server prints it |
| `navigator_test` | Driving straight in terrain mode until white | Rover drives forward and stops on white |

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