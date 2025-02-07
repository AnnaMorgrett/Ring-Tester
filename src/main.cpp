#include <Arduino.h>
#include "tm1637.h"

#define BUTTON_PIN PB2
#define INTERRUPT_PIN PB3
#define EVENT_INTERVAL 500

uint16_t buttonCount = 1234;
boolean buttonState;
boolean lastButtonState = HIGH; // Because using INPUT_PULLUP, HIGH means the button is not pressed
unsigned long previousTime = 0;

void counting()
{
  buttonCount = 0; // Reset the button count
  unsigned long currentTime = millis();
  /* Check if the event interval has elapsed */
  if (currentTime - previousTime >= EVENT_INTERVAL)
  {
    /* Event code */
    buttonState = digitalRead(BUTTON_PIN);
    if (buttonState == LOW && lastButtonState == HIGH)
    {
      buttonCount++;
    }
    lastButtonState = buttonState;
    /* Update the timing for the next interval */
    previousTime = currentTime;
  }
}

void printInt(uint16_t value)
{
  // Ensure the displayed value is at most 4 digits (0-9999)
  // Calculate each digit:
  uint8_t thousands = value / 1000;
  uint8_t hundreds = (value % 1000) / 100;
  uint8_t tens = (value % 100) / 10;
  uint8_t ones = value % 10;

  // Display each digit at positions 0 through 3.
  // Note: The order of positions can be adjusted based on your display wiring.
  TM1637_display_digit(0, thousands);
  TM1637_display_digit(1, hundreds);
  TM1637_display_digit(2, tens);
  TM1637_display_digit(3, ones);
}

void setup()
{
  // Initialize TM1637 with enable = 1 and brightness = 5
  TM1637_init(1, 5);
  pinMode(BUTTON_PIN, INPUT_PULLUP);    // Set button pin as input with internal pullup
  pinMode(INTERRUPT_PIN, INPUT_PULLUP); // Set interrupt pin as input with internal pullup
  attachInterrupt(digitalPinToInterrupt(INTERRUPT_PIN), counting, CHANGE);
  Serial.begin(9600);
}

void loop()
{
  printInt(buttonCount);

  // Example: Increase buttonCount every 1 second
  buttonCount++;
  if (buttonCount > 9999)
  {
    buttonCount = 0;
  }
  delay(1000);
}
