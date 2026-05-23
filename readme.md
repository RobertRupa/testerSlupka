1. Hardware
- Rasbery pi pico w
  - platform = https://github.com/maxgerhardt/platform-raspberrypi.git
- PCF8575 conected to gpio 4 and 5
- LCD Arduino_SSD1283A
  - Lib moononournation/GFX Library for Arduino
  - Driver SSD1283A
  - Resolution 130x130
  - SWSPI( 22 /* DC */, 17 /* CS */, 18 /* SCK */, 19 /* MOSI */, GFX_NOT_DEFINED /* MISO */ );
  - TFT_BL 21, TFT_RST 20, TFT_CS 17,TFT_DC 22
  - Rotation = 2
2. At boot,
- displays centered and corectlu sized logo text "Konatsu.pl" product name "MIOKEY Tester" on light grean backgroud, with delay.
- tests all posible addreses for PCF8575 and displays it on LCD and prints to serial
3. screens
- home/status:
  - displays curent selected i2c addres, status of connection, and device details. This is default page if error with connection apears,
  - if BTN4 is pressed for monger than 1s then switch to this screan,
  - button BTN1 and BTN2 wil be responsible for switching i2c addres and after switching addres trying to read i2c device,
- Input test
  - shows 8 squers with input number from 1 to 8 for first PCF8575 inputs,
  - numbers should be centered and sized correctly,
  - backgrond for sqare shoudl represent inpt state if it is on or off,
  - updates every 100ms
- Output test
 - shows 8 squers with outpt number from 1 to 8 for last PCF8575 outputs,
  - numbers should be centered and sized correctly,
  - backgrond for sqare shoudl represent output state if it is on or off,
  - button BTN1 and BTN2 wil be responsible for switching output number from 1 to 8 with additional option `disabled` when entering this screan, so no otput will be toggled at start
  - states shoud be toggled every 1s after 2s from switching output,
  - outputs are enabled only on this screan
4. Project msust use best programng qidlines for such project. GUI should be 2 or 3 x bufered, no flicker. For drawing, better tu use some framework/ui. do not use spageti code.