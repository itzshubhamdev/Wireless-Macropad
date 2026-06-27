#include <BleKeyboard.h>
#include <Keypad.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

BleKeyboard bleKeyboard;

byte ROWS = 4;
byte COLS = 4;
int SCREEN_WIDTH = 128;
int SCREEN_HEIGHT = 32;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

char keys[ROWS][COLS] = {
    {'1', '2', '3', '4'},
    {'5', '6', '7', '8'},
    {'9', '10', '11', '12'},
    {'13', '14', '15', '16'},
}

byte rowPins[ROWS] = {17, 5, 18, 19};
byte colPins[COLS] = {16, 4, 2, 15};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup()
{
  Serial.begin(115200);
  bleKeyboard.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
}

void loop()
{
  if (bleKeyboard.isConnected())
  {
    char key = keypad.getKey();
    if (key)
    {
      switch (key)
      {
      case '1':
        bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
        break;
      case '2':
        bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
        break;
      case '3':
        bleKeyboard.write(KEY_MEDIA_VOLUME_MUTE);
        break;
      case '4':
        bleKeyboard.write(KEY_PRINT_SCREEN);
        break;
      case '5':
        bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
        break;
      case '6':
        bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
        break;
      case '7':
        bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
        break;
      case '8':
        bleKeyboard.write(KEY_MEDIA_STOP);
        break;
      case '9':
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_C);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '10':
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_X);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '11':
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_V);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '12':
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_S);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '13':
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_Z);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '14':
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_Y);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '15':
        bleKeyboard.press(KEY_LEFT_ALT);
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.press(KEY_F);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      case '16':
        bleKeyboard.press(KEY_LEFT_GUI);
        bleKeyboard.press(KEY_PRINT_SCREEN);
        delay(100);
        bleKeyboard.releaseAll();
        break;
      }
    }
  }
  else
  {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Not Connected");
    display.display();
    delay(1000);
  }
}