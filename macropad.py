"""
Desk Assistant Macropad — Python daemon
======================================
Setup:
  1. pip install pyserial pyautogui
  2. Update COM_PORT below to your ESP32 port
  3. Run:
       python macropad.py          (with console window)
       pythonw macropad.py         (background, no console window)

To run on startup:
  - Press Win+R → type "shell:startup" → Enter
  - Copy a shortcut of this script into that folder
"""
import pygetwindow as gw
import serial
import pyautogui
import subprocess
import time
import sys
import os
import signal
signal.signal(signal.SIGINT, signal.SIG_IGN)

COM_PORT = "COM3"
BAUD     = 115200

pyautogui.FAILSAFE = True 
pyautogui.PAUSE    = 0.05


def do_copy():
    """Ctrl+C — copy"""
    pyautogui.hotkey('ctrl', 'c')

def do_paste():
    """Ctrl+V — paste"""
    pyautogui.hotkey('ctrl', 'v')

def do_save():
    """Ctrl+S — save file"""
    try:
        active = gw.getActiveWindow()
        if active:
            active.activate()
            time.sleep(0.1)
    except:
        pass
    pyautogui.hotkey('ctrl', 's')

def do_terminal():
    """Ctrl+` — toggle terminal in VSCode"""
    pyautogui.hotkey('ctrl', '`')

def do_comment():
    """Ctrl+/ — toggle comment"""
    pyautogui.hotkey('ctrl', '/')

def do_undo():
    """Ctrl+Z — undo"""
    pyautogui.hotkey('ctrl', 'z')

ACTIONS = {
    "COPY":     do_copy,
    "PASTE":    do_paste,
    "VSCODE":   do_save, 
    "TERMINAL": do_terminal,
    "COMMENT":  do_comment,
    "UNDO":     do_undo,
}
def main():
    print("Desk Assistant Macropad")
    print(f"Connecting to {COM_PORT} at {BAUD} baud...")

    ser = None
    while ser is None:
        try:
            ser = serial.Serial(COM_PORT, BAUD, timeout=1)
            print("Connected! Listening for button presses...")
            print("(Move mouse to top-left corner to emergency stop)")
        except serial.SerialException:
            print(f"Could not connect to {COM_PORT}. Retrying in 3 seconds...")
            time.sleep(3)

    while True:
        try:
            line = ser.readline().decode('utf-8').strip()
            if line:
                if line in ACTIONS:
                    print(f"Button: {line}")
                    ACTIONS[line]()
                else:
                    print(f"Unknown command: {line}")

        except serial.SerialException:
            print("ESP32 disconnected. Waiting for reconnect...")
            ser.close()
            ser = None
            while ser is None:
                try:
                    ser = serial.Serial(COM_PORT, BAUD, timeout=1)
                    print("Reconnected!")
                except serial.SerialException:
                    time.sleep(3)

        except UnicodeDecodeError:
            pass

        except Exception as e:
            print(f"Error: {e}")
            time.sleep(0.1)

if __name__ == "__main__":
    main()