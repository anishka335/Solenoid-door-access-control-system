#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Keypad.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// PINS
#define BUZZER 10
#define RELAY 11

// RELAY LOGIC
#define RELAY_ON LOW
#define RELAY_OFF HIGH

// PASSWORD
String password = "1234";
String input = "";

// OLED
void showText(String line1, String line2 = "") {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 10);
  display.println(line1);

  display.setCursor(0, 35);
  display.println(line2);

  display.display();
}

// KEYPAD
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2,3,4,5};
byte colPins[COLS] = {6,7,8,9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// BUZZERS
void successBeep() {
  tone(BUZZER, 1200);
  delay(200);
  noTone(BUZZER);
}

void wrongBeep() {
  tone(BUZZER, 400);
  delay(3000);
  noTone(BUZZER);
}

// SHOW ****
void showStars() {
  String stars = "";

  for (int i = 0; i < input.length(); i++) {
    stars += "*";
  }

  showText("LOCKED - ENTER PIN", stars);
}

// UNLOCK
void unlockDoor() {

  showText("UNLOCKED");

  successBeep();

  digitalWrite(RELAY, RELAY_ON);

  delay(3000);

  digitalWrite(RELAY, RELAY_OFF);

  showText("LOCKED AGAIN");

  delay(1000);
}

// CHANGE PASSWORD
void changePassword() {

  showText("ENTER OLD PIN");

  String oldInput = "";

  while (1) {

    char key = keypad.getKey();

    if (key) {

      if (key >= '0' && key <= '9') {
        oldInput += key;
      }

      if (key == 'C') {
        oldInput = "";
      }

      if (key == '#') {
        break;
      }

      String stars = "";

      for (int i = 0; i < oldInput.length(); i++) {
        stars += "*";
      }

      showText("OLD PIN", stars);
    }
  }

  if (oldInput != password) {

    showText("WRONG PASSWORD");
    wrongBeep();
    return;
  }

  showText("NEW PASSWORD");

  String newPass = "";

  while (1) {

    char key = keypad.getKey();

    if (key) {

      if (key >= '0' && key <= '9') {
        newPass += key;
      }

      if (key == 'C') {
        newPass = "";
      }

      if (key == '#') {
        break;
      }

      String stars = "";

      for (int i = 0; i < newPass.length(); i++) {
        stars += "*";
      }

      showText("NEW PIN", stars);
    }
  }

  password = newPass;

  showText("PASSWORD CHANGED");

  successBeep();

  delay(1500);
}

void setup() {

  pinMode(BUZZER, OUTPUT);

  pinMode(RELAY, OUTPUT);

  digitalWrite(RELAY, RELAY_OFF);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  display.clearDisplay();
  display.display();

  showText("LOCKED - ENTER PIN");
}

void loop() {

  char key = keypad.getKey();

  if (key) {

    // CHANGE PASSWORD
    if (key == 'A') {

      changePassword();

      input = "";

      showText("LOCKED - ENTER PIN");

      return;
    }

    // CLEAR
    if (key == 'C') {

      input = "";

      showText("LOCKED - ENTER PIN");

      return;
    }

    // ENTER
    if (key == '#') {

      if (input == password) {

        unlockDoor();
      }
      else {

        showText("WRONG PASSWORD");

        wrongBeep();
      }

      input = "";

      showText("LOCKED - ENTER PIN");

      return;
    }

    // NUMBER INPUT
    if (key >= '0' && key <= '9') {

      input += key;

      showStars();
    }
  }
}