# Arduino Mega Weather Station and Altimeter

## About the Project

This project is a small weather monitoring system built using an Arduino Mega 2560, a DHT11 temperature and humidity sensor, a BMP180 pressure sensor, and a 3.5-inch TFT touchscreen display.

I wanted to build something useful that could collect environmental information and display it on a screen in real time. Instead of checking different instruments, all the readings are available together on one display.

The DHT11 measures the surrounding temperature and humidity, while the BMP180 measures atmospheric pressure. It also uses the pressure readings to calculate the estimated altitude.

## Features

- Displays temperature in degrees Celsius.
- Measures surrounding humidity as a percentage.
- Measures atmospheric pressure in hPa.
- Calculates estimated altitude in metres.
- Shows all sensor readings on a single TFT dashboard.
- Includes a touchscreen refresh button.
- Automatically updates sensor readings.

## Components Used

- Arduino Mega 2560
- 3.5-inch TFT touchscreen display
- DHT11 temperature and humidity sensor
- BMP180 barometric pressure sensor
- Jumper wires
- USB cable and power supply

## How It Works

The Arduino Mega acts as the main controller of the project.

The DHT11 sends temperature and humidity readings to the Arduino through a digital pin. The BMP180 communicates with the Arduino using I2C connections and provides atmospheric pressure data.

The Arduino processes these readings and displays them on the TFT screen. The altitude is estimated using the atmospheric pressure measured by the BMP180.

The touchscreen provides a simple way to interact with the dashboard and refresh the readings whenever needed.

## Libraries Used

- MCUFRIEND_kbv
- Adafruit GFX Library
- TouchScreen
- DHT Sensor Library
- Adafruit Unified Sensor
- Adafruit BMP085 Library

## Future Improvements

I would like to improve this project further by adding features such as:

- Maximum and minimum temperature tracking.
- Temperature and pressure graphs.
- A more detailed weather dashboard.
- Better touchscreen controls.
- Battery-powered operation.
- More accurate altitude calibration.

## Notes for the viewer-
I have an easyeda schematic in this repository, but note that I did not connect the tft display there, because the display I am using is an arduino shield, so it directly gets connected(attached) with the arduino board.....

## Project Purpose

The main purpose of this project is to understand how different sensors work together with a microcontroller and how their readings can be displayed through a touchscreen interface.

It is also a practical way to learn about sensor communication, I2C, display programming, and embedded systems.

This is an ongoing project, and I plan to add more features as I continue developing it.


<img width="737" height="456" alt="image" src="https://github.com/user-attachments/assets/d951cf9b-981f-4f87-9c94-12d66e2034c2" />
<img width="1292" height="892" alt="image" src="https://github.com/user-attachments/assets/0d88f363-8a4a-4694-b2b4-60d0841f6a75" />
<img width="736" height="477" alt="image" src="https://github.com/user-attachments/assets/e1db2e2a-72a2-412d-b983-878b1b69d4c7" />
<img width="510" height="461" alt="image" src="https://github.com/user-attachments/assets/b9515129-6049-4933-981d-33abb8f70081" />
<img width="523" height="417" alt="image" src="https://github.com/user-attachments/assets/33ae5e4e-ab8e-48c4-a0d8-7a2aa4af8051" />
<img width="1917" height="1108" alt="image" src="https://github.com/user-attachments/assets/dde2853c-27a6-4deb-889e-3d25eccd0f67" />
<img width="787" height="467" alt="image" src="https://github.com/user-attachments/assets/285a53ca-813f-4874-84f2-d98e7f963c3f" />
