# Weather screen

Adds a weather layout to the Custom Widgets screensaver: current conditions, high and low, chance of rain and the next three days. Bluetooth firmware only.

## Set it up

On the [Configure page](https://sudobreakstuff.github.io/sudodeck/app/), add a custom widget:

| Field | Value |
|---|---|
| Label | `WEATHER Joburg` |
| URL | see below |
| Path | `current.temperature_2m` (only used by the Test button) |
| Format | `{value}` |
| Interval | `600` |

```
https://api.open-meteo.com/v1/forecast?latitude=-26.2&longitude=28.05&current=temperature_2m,apparent_temperature,weather_code,is_day,wind_speed_10m&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=auto&forecast_days=4
```

Set the screensaver mode to Custom Widgets, set sleep to 0 to keep it on, then click Write.

- The label must start with `WEATHER`. The rest is the name shown on screen.
- For another place, change `latitude` and `longitude`. Add one widget per place (up to 8 widgets) and the deck switches between them.
- The clock shows the time at that place. It needs `timezone=auto` in the URL.
- Weather is fetched every 10 minutes at most. "offline" appears if updates keep failing.

## Flash

Write `firmware/build/sudodeck-weather-app.bin` at address `0x10000`. This replaces only the app, so the saved layout stays. Export the layout first anyway.

This needs the "No OTA (2MB APP/2MB SPIFFS)" partition layout that official v2.2.2 uses.

## Build

```
arduino-cli config init
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32@3.3.10
arduino-cli lib install TFT_eSPI@2.5.43 XPT2046_Touchscreen@1.4 ArduinoJson@7.4.2 NimBLE-Arduino@2.5.0 HijelHID_BLEKeyboard@0.5.0
./build-weather.sh
```

The display pins and driver are set in `firmware/build_opt.h`, so the TFT_eSPI library needs no edits.

## Other changes from upstream v2.2.2

- WiFi: a retry no longer shows the previous attempt's error straight away, and the header updates when WiFi reconnects by itself.
- Custom widgets: the interval setting is now used. Before, each widget was fetched every time it was shown.
- Custom widgets: a failed request keeps the last good value, and having no widgets no longer divides by zero.
- Build: `ble.disconnect()` isn't in the public HijelHID library, so it now goes through NimBLE.
