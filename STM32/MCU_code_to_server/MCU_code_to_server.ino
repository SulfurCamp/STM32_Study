#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// 블루투스 통신
SoftwareSerial BTSerial(10, 11); // RX, TX

// 조이스틱 핀
int xPin = A0;
int yPin = A1;
int swPin = 2;

// LCD 설정
LiquidCrystal_I2C lcd(0x27, 16, 2);

int xVal, yVal;
bool btnPressed;

int currentPage = 0; // 0: 메인화면, 1: 케이지 상세
int selectedCage = 0; // 0: Cage 1, 1: Cage 2
int selectedCursor = 0; // 0: WN, 1: DC, 2: LD, 3: Return
const int maxCursor = 3;

String cageStatus[2] = {"S?", "S?"}; // 케이지 상태 S?
String sensorLine[2] = {"H:S? I:S? T:S?", "H:S? I:S? T:S?"}; // 센서값 S?
String wnStatus[2] = {"S?", "S?"}; // 창문 상태 S?
String dcStatus[2] = {"S?", "S?"}; // 팬 상태 S?
String ldStatus[2] = {"S?", "S?"}; // LED 상태 S?

unsigned long lastMoveTime = 0;
const unsigned long moveDelay = 300;

void setup() {
  Serial.begin(115200);
  BTSerial.begin(9600);

  pinMode(swPin, INPUT_PULLUP);
  lcd.init();
  lcd.backlight();

  showMainPage();

  // 부팅 직후 서버에 전체 상태 요청
  BTSerial.println("[HM_REQ]ALL");
  Serial.println("Sent: [HM_REQ]ALL");
}

void loop() {
  xVal = analogRead(xPin);
  yVal = analogRead(yPin);
  btnPressed = (digitalRead(swPin) == LOW);

  if (millis() - lastMoveTime > moveDelay) {
    if (currentPage == 0) {
      handleMainPage();
    } else if (currentPage == 1) {
      handleDetailPage();
    }
    lastMoveTime = millis();
  }

  if (btnPressed) {
    if (currentPage == 0) {
      currentPage = 1;
      selectedCursor = 0;
      showDetailPage();
    } else if (currentPage == 1) {
      handleCursorAction();
    }
    delay(300);
  }

  if (BTSerial.available()) {
    String msg = BTSerial.readStringUntil('\n');
    handleServerResponse(msg);
  }

  delay(50);
}

void handleMainPage() {
  if (yVal < 300) {
    selectedCage--;
    if (selectedCage < 0) selectedCage = 1;
    showMainPage();
  } else if (yVal > 700) {
    selectedCage++;
    if (selectedCage > 1) selectedCage = 0;
    showMainPage();
  }
}

void handleDetailPage() {
  if (xVal < 300) {
    selectedCursor--;
    if (selectedCursor < 0) selectedCursor = maxCursor;
    showDetailPage();
  } else if (xVal > 700) {
    selectedCursor++;
    if (selectedCursor > maxCursor) selectedCursor = 0;
    showDetailPage();
  }
}

void handleCursorAction() {
  if (selectedCursor == 3) {
    currentPage = 0;
    showMainPage();
    return;
  }

  String cageCode = (selectedCage == 0) ? "CO" : "CT";
  String deviceCode;

  switch (selectedCursor) {
    case 0:
      deviceCode = "Window";
      break;
    case 1:
      deviceCode = "Fan";
      break;
    case 2:
      deviceCode = "LED";
      break;
  }

  String requestState = (getDeviceState(selectedCage, selectedCursor) == "ON") ? "OFF" : "ON";

  String msg = "[HM_CON]" + cageCode + "@" + deviceCode + "@" + requestState + "\n";
  BTSerial.print(msg);
  Serial.print("Sent: ");
  Serial.print(msg);
}

String getDeviceState(int cage, int device) {
  switch (device) {
    case 0: return wnStatus[cage];
    case 1: return dcStatus[cage];
    case 2: return ldStatus[cage];
    default: return "S?";
  }
}

void setDeviceState(int cage, String deviceCode, String state) {
  if (deviceCode == "Window") wnStatus[cage] = state;
  else if (deviceCode == "Fan") dcStatus[cage] = state;
  else if (deviceCode == "LED") ldStatus[cage] = state;
}

void handleServerResponse(String msg) {
  Serial.print("Received: ");
  Serial.println(msg);

  if (msg.startsWith("[HM_CON]")) {
    handleControlResponse(msg.substring(8));
  } else if (msg.startsWith("[HM_DATA]")) {
    handleDataUpdate(msg.substring(9));
  }
}

void handleControlResponse(String payload) {
  int firstAt = payload.indexOf('@');
  int secondAt = payload.indexOf('@', firstAt + 1);

  String cageCode = payload.substring(0, firstAt);
  String deviceCode = payload.substring(firstAt + 1, secondAt);
  String state = payload.substring(secondAt + 1);

  int cage = (cageCode == "CO") ? 0 : 1;
  setDeviceState(cage, deviceCode, state);
  showDetailPage();
}

void handleDataUpdate(String payload) {
  int cage = (payload.startsWith("CO")) ? 0 : 1;

  int idx = 3;
  int nextAt;

  // 케이지 사용 상태
  nextAt = payload.indexOf('@', idx);
  cageStatus[cage] = payload.substring(idx, nextAt);
  idx = nextAt + 1;

  // 온도
  idx = payload.indexOf("T:", idx) + 2;
  nextAt = payload.indexOf('@', idx);
  String temp = payload.substring(idx, nextAt);
  idx = nextAt + 1;

  // 습도
  idx = payload.indexOf("H:", idx) + 2;
  nextAt = payload.indexOf('@', idx);
  String hum = payload.substring(idx, nextAt);
  idx = nextAt + 1;

  // 조도
  idx = payload.indexOf("L:", idx) + 2;
  nextAt = payload.indexOf('@', idx);
  String illu = payload.substring(idx, nextAt);
  idx = nextAt + 1;

  sensorLine[cage] = "H:" + hum + " I:" + illu + " T:" + temp;

  // Window
  idx = payload.indexOf("Window:", idx) + 7;
  nextAt = payload.indexOf('@', idx);
  wnStatus[cage] = payload.substring(idx, nextAt);
  idx = nextAt + 1;

  // Fan
  idx = payload.indexOf("Fan:", idx) + 4;
  nextAt = payload.indexOf('@', idx);
  dcStatus[cage] = payload.substring(idx, nextAt);
  idx = nextAt + 1;

  // LED
  idx = payload.indexOf("LED:", idx) + 4;
  ldStatus[cage] = payload.substring(idx);

  showMainPage();
}

void showMainPage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Cage 1 " + cageStatus[0]);
  lcd.setCursor(14, 0);
  if (selectedCage == 0) lcd.print("<");

  lcd.setCursor(0, 1);
  lcd.print("Cage 2 " + cageStatus[1]);
  lcd.setCursor(14, 1);
  if (selectedCage == 1) lcd.print("<");
}

void showDetailPage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(sensorLine[selectedCage]);

  lcd.setCursor(0, 1);

  String wText = wnStatus[selectedCage] + " ";
  String dText = dcStatus[selectedCage] + " ";
  String lText = ldStatus[selectedCage] + " ";

  for (int i = 0; i < 16; i++) {
    if (i == cursorPosition(selectedCursor)) {
      lcd.print(">");
    } else {
      if (i >= 1 && i <= 4) {
        lcd.print(wText[i - 1]);
      } else if (i >= 6 && i <= 9) {
        lcd.print(dText[i - 6]);
      } else if (i >= 11 && i <= 14) {
        lcd.print(lText[i - 11]);
      } else if (i == 15) {
        if (selectedCursor == 3) {
          lcd.print(" ");
        } else {
          lcd.print(".");
        }
      } else {
        lcd.print(" ");
      }
    }
  }
}

int cursorPosition(int cursor) {
  switch (cursor) {
    case 0: return 0;
    case 1: return 5;
    case 2: return 10;
    case 3: return 15;
    default: return -1;
  }
}