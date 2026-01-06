// ===== LED Pins (跟老師範例一樣) =====
const int RLedPin = 9;
const int GLedPin = 10;
const int BLedPin = 11;

// ===== Button Pin =====
const int buttonPin = 2;

// 1 = 共陽(輸出要反相)；0 = 共陰(不反相)
#define COMMON_ANODE 1

// ===== Mood =====
int mood = 0;                 // toy's mood state
const int neutralMood = 10;   // neutral mood
const int minMood = 0;
const int maxMood = 20;

// ===== Button state =====
int buttonState = 0;
bool buttonPressed = false;   // 防止長按連續加分

// ===== Timers for "no press -> decay" =====
unsigned long touchedTimer = 0;     // 上次按到的時間
unsigned long reducedTimer = 0;     // 上次扣分的時間
const unsigned long unTouchInterval = 5000; // 5 秒沒按開始扣分
const unsigned long reducedInterval = 1000; // 每 1 秒扣 1 分

void setup() {
  pinMode(buttonPin, INPUT);        // 如果你用 INPUT_PULLUP，改這行 & 下面按鍵判斷
  pinMode(RLedPin, OUTPUT);
  pinMode(GLedPin, OUTPUT);
  pinMode(BLedPin, OUTPUT);

  mood = neutralMood;

  unsigned long now = millis();
  touchedTimer = now;
  reducedTimer = now;
}

void loop() {
  // 1) 顯示目前心情
  showLEDState(mood);

  // 2) 讀按鈕（方案A：INPUT，按下=HIGH）
  buttonState = digitalRead(buttonPin);

  // 如果你改成 INPUT_PULLUP（按下=LOW），把上面那行保留，
  // 然後把下面判斷 buttonState == HIGH 全部改成 buttonState == LOW

  // 3) 按一下 +1（最多 20）
  if (buttonState == HIGH && !buttonPressed) {
    mood = mood + 1;
    if (mood > maxMood) mood = maxMood;

    // 更新「最後一次被按」時間
    touchedTimer = millis();
    reducedTimer = touchedTimer;

    buttonPressed = true;
  }

  // 放開按鍵，允許下次再加分
  if (buttonState == LOW && buttonPressed) {
    buttonPressed = false;
  }

  // 4) 超過 5 秒沒按 → 每秒 -1（最少 0）
  unsigned long currentTimer = millis();
  if (currentTimer - touchedTimer > unTouchInterval) {
    if (currentTimer - reducedTimer > reducedInterval) {
      mood = mood - 1;
      if (mood < minMood) mood = minMood;
      reducedTimer = currentTimer;
    }
  }
}

// ===== 老師的顏色映射（0紅->10綠->20藍，連續）=====
void showLEDState(int state) {
  float brightnessInterval = 255 / 10.0;

  int r = 0, g = 0, b = 0;

  if (state >= neutralMood) {
    r = 0;
    g = (int)(255 - brightnessInterval * (state - neutralMood));
    b = (int)(brightnessInterval * (state - neutralMood));
  } else {
    r = (int)(brightnessInterval * (neutralMood - state));
    g = (int)(255 - brightnessInterval * (neutralMood - state));
    b = 0;
  }

  r = constrain(r, 0, 255);
  g = constrain(g, 0, 255);
  b = constrain(b, 0, 255);

#if COMMON_ANODE
  // 共陽：反相輸出
  analogWrite(RLedPin, 255 - r);
  analogWrite(GLedPin, 255 - g);
  analogWrite(BLedPin, 255 - b);
#else
  // 共陰：正常輸出
  analogWrite(RLedPin, r);
  analogWrite(GLedPin, g);
  analogWrite(BLedPin, b);
#endif
}
