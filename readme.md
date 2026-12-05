# Badminton/Table Tennis Scoreboard

This is a simple yet fully functional scoreboard for all your sports games using a memory addressable RGB LED panel (16x16)

The system uses the table tennis scoring system and is customizable in the code.

Disclaimer: Yes I use the table tennis scoring system when playing badminton, dont come after me.

## Pinout & Parts

Materials Needed:
- ESP32 (I use the T-Display-S3)
- WS2812B matrix 16x16
- IR Receiver

| ESP32 Pin | Part Pin | Part |
| --- | --- | --- |
| 13 | DIN | WS2812B Matrix |
| GND | GND | WS2812B Matrix |
| 3.3v | VCC | IR Receiver |
| GND | GND | IR Receiver |
| 12 | Signal | IR Receiver |
| 14 | OUT1 | Button (Customizable, Came built into mine) |
| 0 | OUT1 | Button (Customizable, Came built into mine) |

> [!NOTE]
> Note: T-Display-S3 comes with buttons on pins 14 and 0, if you are using something else, consider adjusting the pinouts

> [!WARNING]
> Do not power the WS2812B matrix from your ESP32, it could draw too much current and fry your board. Use an external power supply like a battery

## Controls
### Remote Functions:
| Button | Action |
| --- | --- |
| CH- | +1 Points to Home team |
| CH | Display target score to win |
| CH+ | +1 Points to Away team |
| \|<< | -1 Points to Home team |
| >>\| | Reset game back to defaults |
| >\|\| | -1 Points to Away team |
| - | Select Home team to edit score |
| + | Select Away team to edit score |
| EQ | Select Victory to edit target score |
| 100+ | Torch (Be careful at high brightness for over current consumption) |
| 200+ | Unused |
| 0-9 | Number keys to type score |

### ESP32 Button Functions:
| Button | Action |
| --- | --- |
| Btn (14) | Increase brightness by 5 |
| Boot btn (0) | Decrease brightness by 5 |
