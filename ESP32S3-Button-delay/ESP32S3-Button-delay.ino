/*
  ESP32-S3 Button Timing - Version 2
  Manav Gandhi
  19 December 2026

  Board: ESP32-S3 Dev Module
  Serial Monitor: 115200 baud

  This program measures how long the onboard BOOT
  button is held down and calculates the average
  duration after every 10 accepted presses.

  I added RGB LED feedback to give a visual indication
  of how long each press lasted.

  During testing, I noticed that releasing the button
  sometimes caused multiple readings, including
  durations of 0 ms.

  To reduce these false readings, I added a minimum
  press duration of 10 ms and a counter to record
  how many short presses were rejected.

  No external wiring is required.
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

const unsigned long debounceDelay = 10;
int rejectedPresses = 0;

void displayColour(unsigned long duration) {

  // Colour selection logic
  if (duration < 100) {
    rgbLedWrite(RGB_BUILTIN, 0, 20, 0);
  } else if (duration < 200) {
    rgbLedWrite(RGB_BUILTIN, 10, 20, 0);
  } else if (duration < 300) {
    rgbLedWrite(RGB_BUILTIN, 20, 20, 0);
  } else if (duration < 400) {
    rgbLedWrite(RGB_BUILTIN, 20, 10, 0);
  } else {
    rgbLedWrite(RGB_BUILTIN, 20, 0, 0);
  }
}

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
    if (duration >= debounceDelay) {
      displayColour(duration);
      // Save the time before increasing count so the first value goes in slot 0.
      averageList[count] = duration;
      count += 1;

      Serial.print(buttonState);
      Serial.print(" - Button Released - Duration was ");
      Serial.print(duration);
      Serial.print("ms | Count: ");
      Serial.println(count);


    } else {
      rejectedPresses += 1;
    }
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
    Serial.print("Rejected Presses: ");
    Serial.println(rejectedPresses);

    // Reset the count and total for the next set.
    // Reset all counters for the next set.
    count = 0;
    average = 0;
    rejectedPresses = 0;
  }
}