# 🎛️ Desk Assistant Macropad

A developer productivity macropad built on ESP32, designed for programmers who want instant access to their most-used shortcuts — no GUI, no bloat, just buttons.

## Features
- 5 tactile buttons with debounce logic
- Tap / hold detection (Copy on tap, Paste on hold)
- Buzzer haptic feedback on every press
- Python daemon on PC handles all actions via Serial
- No drivers needed — plug and play

## Buttons
| Button | GPIO | Action |
|--------|------|--------|
| Copy/Paste | 13 | Tap = Ctrl+C, Hold = Ctrl+V |
| Save | 12 | Ctrl+S |
| Terminal Toggle | 14 | Ctrl+` |
| Comment Toggle | 27 | Ctrl+/ |
| Undo | 26 | Ctrl+Z |

## Hardware
- ESP32 DevKit V1
- 5x tactile push buttons
- 1x passive buzzer
- Breadboard + jumper wires

## Wiring
```
GPIO 13 → Copy/Paste button → GND
GPIO 12 → Save button       → GND
GPIO 14 → Terminal button   → GND
GPIO 27 → Comment button    → GND
GPIO 26 → Undo button       → GND
GPIO 25 → Buzzer+           → GND 
```

## Software
- **Firmware**: Arduino (PlatformIO) — `src/main.cpp`
- **PC Daemon**: Python — `macropad.py`

## Setup

### Firmware
1. Open project in PlatformIO (VSCode)
2. Flash `src/main.cpp` to ESP32 via USB

### Python Daemon
```bash
pip install pyserial pyautogui
```
Edit `COM_PORT` in `macropad.py` to match your ESP32 port, then:
```bash
python macropad.py
```
To run in background (no console window):
```bash
pythonw macropad.py
```
### Auto-start on Windows
1. Press `Win+R` → type `shell:startup` → Enter
2. Place a shortcut to `macropad.py` in that folder

## Roadmap
- [ ] Rotary encoder for volume/scroll
- [ ] 3D printed enclosure
## Built With
- ESP32 DevKit V1
- PlatformIO + Arduino framework
- Python (pyserial, pyautogui)
