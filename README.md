# Simon-says-Loic
# Simon Says – Arduino Memory Game

## Project Overview

This project is an electronic version of the memory game *Simon Says*, built using an Arduino Uno. The game uses two LEDs (Left and Right) to display a randomly generated sequence of lights. The player must memorize and repeat the sequence using two push buttons.

Each time the player successfully repeats the sequence, the game advances to the next level and adds one new random step. As the levels increase, the sequence becomes longer and more difficult to remember.

A Piezo speaker provides audio feedback throughout the game, including sounds when the LEDs light up, when the player presses a button, when the player completes a level, and when the game ends. The Serial Monitor displays the current level, the LED sequence, the player's input, and whether the player answered correctly.

## Components

- 1 × Arduino Uno + USB cable
- 1 × Breadboard
- 2 × LEDs (Left and Right)
- 2 × 220 Ω resistors (one per LED)
- 2 × Push buttons
- 1 × Piezo speaker
- 2 × External button resistors (for stable HIGH/LOW readings)
- Jumper wires

## Circuit

| Component | Arduino pin | Notes |
|---|---|---|
| Right LED | 11 | Anode to pin 11, cathode through a 220 Ω resistor to GND |
| Left LED | 10 | Anode to pin 10, cathode through a 220 Ω resistor to GND |
| Right button | 13 | Connected to pin 13, configured as INPUT |
| Left button | 12 | Connected to pin 12, configured as INPUT |
| Piezo speaker | 7 | Positive (+) to pin 7, negative (−) to GND |
| Random seed | A0 | Analog pin used to initialize random sequence generation |
| Power rails | 5V, GND | Arduino 5V and GND connected to breadboard power rails |

**Important:** Both buttons are configured using `INPUT`, rather than `INPUT_PULLUP`. Therefore, the circuit needs external resistors to prevent floating inputs. For the code to work as written, use pull-down resistors so that each button reads LOW normally and HIGH when pressed.

### LED and Button Connections

The two LEDs represent the two possible choices in the game:

- **Left LED:** Connected to digital pin 10.
- **Right LED:** Connected to digital pin 11.
- **Left button:** Connected to digital pin 12.
- **Right button:** Connected to digital pin 13.

The speaker is connected to digital pin 7 and plays different tones depending on the game event.

## How to Play

1. Upload the program to the Arduino Uno and open the Serial Monitor at 9600 baud.
2. The game starts automatically when the Arduino is powered on or reset.
3. The first level displays a sequence containing one LED.
4. Watch the LEDs carefully. Each LED stays on for 250 ms, followed by a 350 ms pause. A tone plays while the LED is illuminated.
5. Repeat the sequence using the push buttons:
   - Press the Left button to repeat the Left LED.
   - Press the Right button to repeat the Right LED.
6. Each button press lights up the corresponding LED and plays a sound.
7. You have **5 seconds for each button press**. If you do not press a button within the time limit, the game ends.
8. If you repeat the entire sequence correctly, a success jingle plays and the level increases by one. A new random step is added to the sequence.
9. The game ends if you press the wrong button or run out of time. A game-over tune plays, and the level resets to Level 1.
10. The game automatically continues with a new sequence after a game ends.

**Example:** If the sequence is `LRRLL`, press Left, Right, Right, Left, Left in exactly that order.

## How to Run

1. Build the circuit using the component connections listed above.
2. Open the Arduino IDE.
3. Open the Arduino sketch (`.ino` file).
4. Connect the Arduino Uno to your computer using a USB cable.
5. Select **Tools → Board → Arduino Uno**.
6. Select the correct port under **Tools → Port**.
7. Click **Upload** to upload the program to the Arduino.
8. Open **Tools → Serial Monitor**.
9. Set the Serial Monitor baud rate to **9600 baud**.
10. The game starts automatically. Watch the LEDs and use the buttons to repeat the sequence.

## Sample Serial Monitor Output

```text
Game starting...

Level: 1
LED sequence: L

You pressed: L
Correct! Move to Level 2

Level: 2
LED sequence: LR

You pressed: LR
Correct! Move to Level 3

Level: 3
LED sequence: LRL

You pressed: LRR
Wrong! Game Over!

Level: 1
LED sequence: R

```

*Note: The LED sequences and player inputs shown above are examples. The actual sequences are randomly generated each time.*

## Program Design

The program is organized into several functions, with each function responsible for a specific part of the game.

## Program Design

The code is organized into seven functions, each responsible for a specific part of the game.

| Function | Purpose |
| -------- | ------- |
| `setup()` | Initializes the Arduino pins, starts the Serial Monitor at 9600 baud, and initializes the random number generator. |
| `loop()` | Runs the main game repeatedly by displaying the sequence, checking the player's input, and generating the next sequence step. |
| `playSound(int soundID)` | Plays different sound effects depending on the game event, including button presses, correct answers, and game over. |
| `getUserInput()` | Detects Left and Right button presses, lights up the corresponding LED, plays a sound, and enforces the 5-second timeout. |
| `playerMove()` | Compares the player's inputs with the stored sequence. Advances the level if correct or ends the game if incorrect. |
| `displayseq()` | Displays the current level and LED sequence in the Serial Monitor and flashes the LEDs in the correct order. |
| `nextLevel()` | Randomly generates the next sequence step by adding either `'L'` or `'R'` to the sequence. |
