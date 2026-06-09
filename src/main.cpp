#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RotaryEncoder.h>
#include <HID-Project.h>

// OLED settings
#define OLED_RESET -1
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Rotary encoder pins
#define ENCODER_CLK 18
#define ENCODER_DT 19
#define ENCODER_SW 23

// Optional buttons (not used in this skeleton)
#define BTN1 25
#define BTN2 26
#define BTN3 27
#define BTN4 14

RotaryEncoder encoder(ENCODER_CLK, ENCODER_DT);
int encoderPos = 0;
bool encoderButtonState = HIGH;
bool lastEncoderButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

void setup() {
  // Initialize serial for debugging
  Serial.begin(115200);

  // Initialize I2C for OLED
  Wire.begin(21, 22); // SDA=21, SCL=22

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.display();
  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("AI Model Selector"));
  display.display();

  // Initialize rotary encoder switch pin with internal pull-up
  pinMode(ENCODER_SW, INPUT_PULLUP);

  // Initialize optional buttons (if used)
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);
  pinMode(BTN4, INPUT_PULLUP);

  // Initialize HID (Keyboard and Mouse)
  BootKeyboard.begin();
  BootMouse.begin();

  Serial.println(F("System initialized"));
}

void loop() {
  // Read rotary encoder
  encoder.tick();
  int newPos = encoder.getPosition();

  if (newPos != encoderPos) {
    encoderPos = newPos;
    Serial.print(F("Encoder position: "));
    Serial.println(encoderPos);

    // Update OLED display
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("AI Model Selector"));
    display.setCursor(0, 16);
    display.print(F("Position: "));
    display.println(encoderPos);
    display.display();
  }

  // Read encoder button with debouncing
  int reading = digitalRead(ENCODER_SW);

  if (reading != lastEncoderButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != encoderButtonState) {
      encoderButtonState = reading;

      if (encoderButtonState == LOW) {
        // Button pressed
        Serial.println(F("Encoder button pressed"));

        // Stub: Send HID report (e.g., keyboard 'a' key)
        BootKeyboard.press(KEY_A);
        delay(10);
        BootKeyboard.release(KEY_A);

        // Visual feedback on OLED
        display.clearDisplay();
        display.setCursor(0, 0);
        display.println(F("AI Model Selector"));
        display.setCursor(0, 16);
        display.print(F("Position: "));
        display.println(encoderPos);
        display.setCursor(0, 32);
        display.println(F("Button pressed!"));
        display.display();

        delay(200); // Debounce delay after action
      }
    }
  }

  lastEncoderButtonState = reading;

  // Stub for openclaw communication - to be implemented
  // sendToOpenclaw(encoderPos, encoderButtonState);

  delay(10);
}

// Stub function for communication with openclaw gateway
void sendToOpenclaw(int position, bool buttonPressed) {
  // TODO: Implement actual communication with openclaw
  // This could be via serial, network, or other means
  // For now, we just log to serial
  Serial.print(F("Sending to openclaw - Position: "));
  Serial.print(position);
  Serial.print(F(", Button: "));
  Serial.println(buttonPressed ? F("Pressed") : F("Released"));
}