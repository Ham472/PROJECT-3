#include <Wire.h>

// ===============================
// SMART TOMATO DISEASE DETECTION
// ===============================

// I2C address of PCF8574
#define PCF8574_ADDR 0x20

// Arduino pins according to your Proteus circuit
#define BUTTON_PIN 7
#define BUZZER_PIN 6
#define GREEN_LED  4
#define RED_LED    3

// --------------------------------
// PCF8574 LCD control
// P0 = RS
// P1 = RW
// P2 = EN
// P3 = Backlight
// P4 = D4
// P5 = D5
// P6 = D6
// P7 = D7
// --------------------------------

byte lcdState = 0x08;   // Backlight ON

void pcfWrite(byte data)
{
  Wire.beginTransmission(PCF8574_ADDR);
  Wire.write(data);
  Wire.endTransmission();
}

void lcdPulseEnable()
{
  pcfWrite(lcdState | 0x04);
  delayMicroseconds(2);

  pcfWrite(lcdState & ~0x04);
  delayMicroseconds(50);
}

void lcdWrite4Bits(byte data)
{
  lcdState = (lcdState & 0x0F) | (data & 0xF0);
  pcfWrite(lcdState);
  lcdPulseEnable();
}

void lcdSend(byte value, byte mode)
{
  // RS
  if (mode)
    lcdState |= 0x01;
  else
    lcdState &= ~0x01;

  // Send upper 4 bits
  lcdWrite4Bits(value & 0xF0);

  // Send lower 4 bits
  lcdWrite4Bits((value << 4) & 0xF0);
}

void lcdCommand(byte command)
{
  lcdSend(command, 0);
  delayMicroseconds(50);
}

void lcdData(byte data)
{
  lcdSend(data, 1);
  delayMicroseconds(50);
}

void lcdClear()
{
  lcdCommand(0x01);
  delay(2);
}

void lcdSetCursor(byte col, byte row)
{
  byte address;

  if (row == 0)
    address = 0x80 + col;
  else
    address = 0xC0 + col;

  lcdCommand(address);
}

void lcdPrint(const char *text)
{
  while (*text)
  {
    lcdData(*text++);
  }
}

void lcdInit()
{
  delay(50);

  // LCD initialization
  lcdState = 0x08;

  lcdWrite4Bits(0x30);
  delay(5);

  lcdWrite4Bits(0x30);
  delayMicroseconds(150);

  lcdWrite4Bits(0x30);
  delayMicroseconds(150);

  lcdWrite4Bits(0x20);
  delayMicroseconds(150);

  // 4-bit mode
  lcdCommand(0x28);

  // Display ON, cursor OFF
  lcdCommand(0x0C);

  // Entry mode
  lcdCommand(0x06);

  // Clear display
  lcdClear();
}

// =================================
// SHOW HEALTHY TOMATO
// =================================

void healthyTomato()
{
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  digitalWrite(BUZZER_PIN, LOW);

  lcdClear();

  lcdSetCursor(0, 0);
  lcdPrint("TOMATO:");

  lcdSetCursor(0, 1);
  lcdPrint("HEALTHY");
}

// =================================
// SHOW UNHEALTHY TOMATO
// =================================

void unhealthyTomato()
{
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  lcdClear();

  lcdSetCursor(0, 0);
  lcdPrint("TOMATO:");

  lcdSetCursor(0, 1);
  lcdPrint("UNHEALTHY!");

  // Alarm
  digitalWrite(BUZZER_PIN, HIGH);
  delay(300);

  digitalWrite(BUZZER_PIN, LOW);
  delay(200);

  digitalWrite(BUZZER_PIN, HIGH);
  delay(300);

  digitalWrite(BUZZER_PIN, LOW);
}

// =================================
// SETUP
// =================================

void setup()
{
  Wire.begin();

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  lcdInit();

  healthyTomato();
}

// =================================
// MAIN PROGRAM
// =================================

void loop()
{
  // Button is connected to GND,
  // therefore pressed = LOW

  if (digitalRead(BUTTON_PIN) == LOW)
  {
    unhealthyTomato();

    // Wait until button is released
    while (digitalRead(BUTTON_PIN) == LOW)
    {
      delay(20);
    }

    // Return to healthy state after release
    delay(500);
    healthyTomato();
  }
}