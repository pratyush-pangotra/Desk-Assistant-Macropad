#include "Arduino.h"
#define BTN_COPYPASTE  13
#define BTN_VSCODE     12
#define BTN_TERMINAL   14
#define BTN_COMMENT    27
#define BTN_UNDO       26
#define BUZZER_PIN     25
constexpr uint32_t DEBOUNCE_MS  = 30;
constexpr uint32_t HOLD_MS      = 500;
constexpr uint32_t BEEP_SHORT   = 60;
constexpr uint32_t LED_FLASH_MS = 80;  
struct FeedbackState {
  uint32_t buzzerOffAt  = 0;
  uint8_t  beepsLeft    = 0;
  uint32_t nextBeepAt   = 0;
  bool     beepPhase    = false;
};
FeedbackState fb;
struct Button {
  uint8_t     pin;
  bool        lastRaw;
  bool        state;
  uint32_t    lastChangeMs;
  uint32_t    pressedAtMs;
  bool        holdFired;
  const char* tapMsg;
  const char* holdMsg;
};
Button buttons[] = {
  { BTN_COPYPASTE, true, false, 0, 0, false, "COPY",     "PASTE" },
  { BTN_VSCODE,    true, false, 0, 0, false, "VSCODE",   ""      },
  { BTN_TERMINAL,  true, false, 0, 0, false, "TERMINAL", ""      },
  { BTN_COMMENT,   true, false, 0, 0, false, "COMMENT",  ""      },
  { BTN_UNDO,      true, false, 0, 0, false, "UNDO",     ""      },
};
constexpr uint8_t BTN_COUNT = sizeof(buttons) / sizeof(buttons[0]);
void triggerTapFeedback() {
  fb.beepsLeft   = 1;
  fb.nextBeepAt  = millis();
  fb.beepPhase   = true;
}
void triggerHoldFeedback() {
  fb.beepsLeft  = 2;
  fb.nextBeepAt = millis();
  fb.beepPhase  = true;
}
void updateFeedback() {
  uint32_t now = millis();
  if (fb.beepsLeft > 0 && now >= fb.nextBeepAt) {
    if (fb.beepPhase) {
      digitalWrite(BUZZER_PIN, HIGH);
      fb.nextBeepAt = now + BEEP_SHORT;     
      fb.beepPhase  = false;
    } else {
      digitalWrite(BUZZER_PIN, LOW);
      fb.beepsLeft--;
      if (fb.beepsLeft > 0) {
        fb.nextBeepAt = now + BEEP_SHORT;  
        fb.beepPhase  = true;
      }
    }
  }
}
void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  for (auto& btn : buttons) {
    pinMode(btn.pin, INPUT_PULLUP);
    btn.lastRaw = digitalRead(btn.pin);
  }
}
void loop() {
  uint32_t now = millis();
  updateFeedback();

  for (uint8_t i = 0; i < BTN_COUNT; i++) {
    Button& btn = buttons[i];
    bool raw = digitalRead(btn.pin);

    if (raw != btn.lastRaw) {
      btn.lastChangeMs = now;
      btn.lastRaw = raw;
    }

    if ((now - btn.lastChangeMs) >= DEBOUNCE_MS) {
      bool pressed = !raw;

      if (pressed && !btn.state) {
        btn.state       = true;
        btn.pressedAtMs = now;
        btn.holdFired   = false;

      } else if (!pressed && btn.state) {
        btn.state = false;
        if (!btn.holdFired) {
          Serial.println(btn.tapMsg);
          triggerTapFeedback();
        }

      } else if (pressed && btn.state && !btn.holdFired) {
        if ((now - btn.pressedAtMs) >= HOLD_MS) {
          btn.holdFired = true;
          if (strlen(btn.holdMsg) > 0) {
            Serial.println(btn.holdMsg);
            triggerHoldFeedback();        
          }
        }
      }
    }
  }
}