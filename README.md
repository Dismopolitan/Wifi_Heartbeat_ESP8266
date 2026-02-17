# ESP8266 Heartbeat Example

This is a learning project using an ESP8266 (NodeMCU) to:

- Connect to Wi-Fi
- Blink an LED based on Wi-Fi events
- Send a heartbeat HTTP GET request every 5 seconds to a local server

## Features

- Event-driven Wi-Fi status handling
- Low-power mode (light sleep)
- Timer-based heartbeat with Ticker library
- Serial debugging

## Usage

1. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your Wi-Fi credentials.
2. Upload the sketch to an ESP8266 NodeMCU.
3. Run a local HTTP server to receive heartbeats (example: Flask on port 5000).
4. Monitor Serial output for debugging.

## Hardware

- ESP8266 NodeMCU
- LED on D4 (GPIO2)
