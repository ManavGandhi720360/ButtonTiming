/*
  BOOT button timer
  Manav Gandhi
  Board: ESP32-S3 Dev Module

  I wanted to see how long I hold the BOOT button down when I tap it.
  This sketch prints each press duration in milliseconds, then shows
  the average after every 10 presses and starts a new set.

  Open Serial Monitor at 115200 baud. No extra wiring is needed.
  There is no debounce filter yet, so a bouncing switch can add extra counts.
*/

const int buttonPin = 0;  // The onboard BOOT button uses GPIO0.
const int dataPoints = 10;

// state remembers whether we are already timing a press (1) or waiting (0).
int state = 0;
unsigned long pressTime = 0;
unsigned long releaseTime = 0;
unsigned long duration = 0;

// count also tells us which slot to fill next, starting at index 0.
int count = 0;
unsigned long averageList[dataPoints] = {};
int average = 0;

void setup() {
    Serial.begin(115200);

    // The pull-up keeps the pin HIGH until the button connects it to ground.
    pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
    int buttonState = digitalRead(buttonPin);

    // The pin is HIGH again and we were timing a press.
    if (buttonState && state) {
        releaseTime = millis();
        duration = releaseTime - pressTime;

        // Save the time before increasing count so the first value goes in slot 0.
        averageList[count] = duration;
        count += 1;

        Serial.print(buttonState);
        Serial.print(" - Button Released - Duration was ");
        Serial.print(duration);
        Serial.print("ms | Count: ");
        Serial.println(count);

        state = 0;  // Ready for the next press.
    }
    // The pin is LOW. Start timing only once, even if I hold the button down.
    else if (!buttonState && !state) {
        pressTime = millis();

        Serial.print(buttonState);
        Serial.println(" - Button Pressed");

        state = 1;
    }

    // Once all 10 slots are full, add up the times in slots 0 to 9.
    if (count == dataPoints) {
        for (int i = 0; i != dataPoints; i++) {
            average += averageList[i];
            averageList[i] = 0;  // Clear each slot after using it.
        }

        // Integer division drops the decimal part, so 94.3 ms prints as 94 ms.
        average /= dataPoints;

        Serial.print("The average duration is: ");
        Serial.print(average);
        Serial.println("ms");

        // Reset the count and total for the next set.
        count = 0;
        average = 0;
    }
}