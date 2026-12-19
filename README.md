# ESP32-S3 button timer

I wanted to see how long I hold a button down when I give it a quick tap. I used the BOOT button on my ESP32-S3 to time each press. In my first test, ten taps averaged **94.3 ms**.

In Version 2, the onboard RGB LED changes colour when I let go. I can now tell roughly how long I held the button without looking at Serial Monitor.

[Open the Arduino sketch](./ESP32S3-Button-delay/ESP32S3-Button-delay.ino)

## What the colours mean

| Time held | LED after release |
| --- | --- |
| Under 10 ms | Previous colour stays on. The reading is rejected. |
| 10–99 ms | Green |
| 100–199 ms | Yellow-green |
| 200–299 ms | Yellow |
| 300–399 ms | Orange |
| 400 ms or longer | Red |

## What I found during testing

Sometimes when I let go, I got extra readings of **0 ms**. I saw four of these in two consecutive batches of ten readings. I suspected switch bounce, so I added a minimum press time of 10 ms.

The sketch still checks the button continuously. On release, it counts short pulses separately and leaves them out of the average. Both counters reset after ten accepted presses.

| Version 2 test | Accepted | Rejected | Shortest | Longest | Average shown |
| --- | ---: | ---: | ---: | ---: | ---: |
| Batch 1 | 10 | 0 | 62 ms | 503 ms | 179 ms |
| Batch 2 | 10 | 0 | 56 ms | 1,218 ms | 313 ms |
| Batch 3 | 10 | 2 | 25 ms | 1,528 ms | 525 ms |

The third batch shows why I added the counter. Two pulses were too short to count, but I could still see that they happened. You might see two `Button Pressed` lines in a row because the sketch prints every press and only prints a release if it passes the filter.

This test measures how long the button stays pressed. It doesn't measure input lag. A brief release can still split a long hold into two readings. I'd like to use a logic analyser to check whether the extra pulses really are switch bounce before trying this on a gaming mouse switch.

## Try it yourself

I used an ESP32-S3 N16R8 board with an onboard RGB LED, a USB data cable and Arduino IDE with the ESP32 board package from Espressif. No extra wiring or libraries are needed.

1. Download and extract the repository or clone it with GitHub Desktop.
2. Open [ESP32S3-Button-delay.ino](./ESP32S3-Button-delay/ESP32S3-Button-delay.ino) from its matching folder in Arduino IDE.
3. Connect the board through the port labelled **COM**. Select **ESP32S3 Dev Module** and the board's serial port.
4. Upload the sketch and open Serial Monitor at **115200 baud**.
5. Try a quick tap, then hold **BOOT** for half a second. The longer press should turn the LED red. Keep going until you see the average and rejected count.

## How the timer works

The BOOT button is connected to GPIO0 on my board. With `INPUT_PULLUP` enabled, the pin reads `HIGH` when released and `LOW` when pressed.

The part I had to figure out was how to start the timer just once. The ESP32 reads the pin many times while I'm holding the button down. If I kept saving the start time on every loop, I'd only measure the last part of the press.

I used a variable called `state` to remember whether the timer is running. On the first press, the sketch saves `millis()`. When I let go, it subtracts that start time from the release time and stores the result in an array. After 10 accepted readings, it prints the average and starts a fresh set.

## Original ten-tap test (Version 1)

In one set of 10 taps, the shortest press was **54 ms** and the longest was **130 ms**. Here are the readings in the order I recorded them.

| Tap | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Duration (ms) | 126 | 130 | 94 | 102 | 90 | 84 | 79 | 128 | 56 | 54 |

The readings add up to 943 ms, giving an average of **94.3 ms**. The Serial Monitor showed **94 ms** because the sketch uses integer division, which drops the decimal part.
