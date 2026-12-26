# Smart Home Energy Management System

**Freelance Project**

## What is this project?

This is a smart home IoT project. A bulb switches ON automatically
when a person comes near, and switches OFF when there is no movement.
The system also measures how much electricity the bulb is using.

## Technologies / Components

- ESP32 development board (main controller)
- PIR motion sensor (HC-SR501) — detects movement
- ACS712 current sensor — measures current
- ZMPT101B voltage sensor — measures voltage
- 5V relay module — switches the bulb ON/OFF
- 16x2 LCD display with I2C — shows the readings
- Blynk IoT mobile app — shows readings and bulb ON/OFF control on phone

## Files in this folder

- `SmartHomeEnergy.ino` — main code (LCD version)
- `SmartHomeEnergy_Blynk.ino` — code with Blynk mobile app
- `connection-diagram.jpg` — how to connect the wires
- `final-setup-photo.jpg` — how the final setup looks
- `README.md` — this file

## Wiring summary

| Component | ESP32 pin |
|---|---|
| PIR motion sensor OUT | GPIO 27 |
| Relay module IN | GPIO 26 |
| ACS712 current sensor OUT | GPIO 34 |
| ZMPT101B voltage sensor OUT | GPIO 35 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

Connect VCC/GND of each module as shown in `connection-diagram.jpg`.
Take care with bulb mains wiring — keep it separate from the ESP32 side
through the relay, and switch off mains power while connecting.

## Libraries needed

Install these in Arduino IDE (Sketch > Include Library > Manage Libraries):

1. **LiquidCrystal I2C** — for the LCD display
2. **Blynk** — only for `SmartHomeEnergy_Blynk.ino`

Also install the **ESP32 board package** in Arduino IDE
(Boards Manager > esp32 by Espressif Systems).

## How to run

1. Connect all components using `connection-diagram.jpg`.
2. Open the `.ino` file in Arduino IDE on a laptop.
3. Select board **ESP32 Dev Module** and the correct COM port.
4. For the Blynk code: replace `YOUR_WIFI_NAME`, `YOUR_WIFI_PASSWORD`,
   `YOUR_TEMPLATE_ID` and `YOUR_AUTH_TOKEN` with your own details
   before uploading.
   **Never share your WiFi password or Blynk token with anyone,
   and do not upload your real password/token to GitHub.**
5. Click **Upload**. Move your hand in front of the PIR sensor —
   the bulb should switch ON.

## What it shows

- LCD and Blynk app show: voltage, current, power and energy used.
- Bulb can also be switched ON/OFF from the Blynk app.

## Interview lines (simple English)

- "I built a freelance IoT project called Smart Home Energy Management System."
- "I use an ESP32 with a PIR motion sensor, so the bulb switches ON automatically when motion is detected."
- "ACS712 and ZMPT101B sensors measure current and voltage, and I display power and energy on an LCD and in the Blynk mobile app."
- "A relay module is used to switch the bulb, and the app can also control the bulb ON and OFF."
