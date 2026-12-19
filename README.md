# ESP32-S3 button timer

I wanted to see how long I actually hold a button down when I give it a quick tap. I used the BOOT button on my ESP32-S3 to time each press and calculate the average every 10 taps.

## What I measured

In one set of 10 taps, the shortest press was **54 ms** and the longest was **130 ms**. Here are the readings in the order I recorded them.

| Tap | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Duration (ms) | 126 | 130 | 94 | 102 | 90 | 84 | 79 | 128 | 56 | 54 |

The readings add up to 943 ms, giving an average of **94.3 ms**. The Serial Monitor showed **94 ms** because the sketch uses integer division, which drops the decimal part.

## How it works

The BOOT button is connected to GPIO0 on my board. With `INPUT_PULLUP` enabled, the pin reads `HIGH` when released and `LOW` when pressed.

The part I had to figure out was how to start the timer just once. The ESP32 reads the pin many times while I'm holding the button down. If I kept saving the start time on every loop, I'd only measure the last part of the press.

I used a variable called `state` to remember whether the timer is running. On the first press, the sketch saves `millis()`. When I let go, it subtracts that start time from the release time and stores the result in an array. After 10 readings, it prints the average and starts a fresh set.

## Try it yourself

I used an ESP32-S3 N16R8 development board, a USB data cable and Arduino IDE with the ESP32 board package from Espressif. No extra wiring or libraries are needed.

1. Download [ESP32S3-Button-delay.ino](./ESP32S3-Button-delay.ino) and open it in Arduino IDE. If prompted, let the IDE create a matching sketch folder.
2. Connect the board through the port labelled **COM**. Select **ESP32S3 Dev Module** and the serial port for your board.
3. Upload the sketch, then open Serial Monitor at **115200 baud**.
4. Press and release **BOOT** 10 times. Try holding one press for a full second to see how it changes the average.

Here's the end of my test run and the first tap of the next set.

```text
0 - Button Pressed
1 - Button Released - Duration was 54ms | Count: 10
The average duration is: 94ms
0 - Button Pressed
1 - Button Released - Duration was 84ms | Count: 1
```

## What I'd test next

This measures how long I hold the button down. Measuring input lag would need a separate reference for when the physical press happened.

The sketch doesn't filter out switch bounce yet, so one tap could register more than once. For my gaming mouse project, I'd like to use a logic analyser to compare the signal from a mouse switch with the presses the ESP32 counts.
