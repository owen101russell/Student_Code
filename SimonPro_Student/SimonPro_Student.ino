/*
  ============================================================
   SIMON PRO  -  Student Version
  ============================================================
  MISSION: Build your own Simon Says! The Arduino plays a
  pattern of lights and notes. You have to repeat it in the
  same order. Every round adds one more colour and gets faster.
  The OLED shows your score, and your BEST score is saved even
  when you unplug the Arduino.

  Name: ______________________      Date: ______________

  ------------------------------------------------------------
  WIRING  (check with your teacher before plugging in the USB!)
  ------------------------------------------------------------
     Pad      LED pin    Button pin
     Red        8          2
     Yellow     9          3
     Green     10          4
     Blue      11          5

     LEDs:    pin -> 220 ohm resistor -> LED long leg (+)
              LED short leg (-) -> GND
     Buttons: one leg -> pin, other leg -> GND
     Buzzer:  + -> pin 6,  other leg -> GND
     OLED:    VCC -> 5V, GND -> GND, SDA -> A4, SCL -> A5

  Build tip: make 4 big cardboard pads, one over each LED and
  button. Cut a hole so each LED shines through, and leave a
  gap so pressing the pad pushes the button.

  ------------------------------------------------------------
  HOW TO DO THIS LESSON
  ------------------------------------------------------------
  There are 20 STEPS. Search for the word STEP to find each one.
  Every step has a HINT right above it. Read it first!

     BLANK STEPS   Fill in every ____ .
     HINT STEPS    No code is given. Read the hint and
                   WRITE THE LINE(S) YOURSELF.

  The code will not upload until every step is done.

  ------------------------------------------------------------
  TESTING
  ------------------------------------------------------------
  1. Upload. The OLED says "Ready?". Press any button.
  2. Watch the pattern, then repeat it with the buttons.
  3. Get a score, unplug the Arduino, plug it back in.
     Your best score should still be there!

  IF IT DOESN'T WORK, CHECK:
     - Does pressing a button light its LED? (STEPS 8, 9, 16)
     - Does the wrong button end the game? (STEP 13)
     - Is the best score always 255 or crazy? (STEP 18)
     - Did every line end with a semicolon ; ?

  ------------------------------------------------------------
  BONUS CHALLENGES (only when your game works!)
  ------------------------------------------------------------
  1. Change the notes to your favourite tune.
  2. Change showTime so the game starts slower or faster.
  3. Two players: take turns. Who gets furthest?
  4. Add the white LED on pin 12. Make it turn ON during
     "Your turn!" and OFF while the pattern plays.
  ============================================================
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ------------------------------------------------------------
// STEP 1
// HINT: EEPROM is a small notebook inside the Arduino. What you
// write in it is still there after you unplug the power.
// The library is called EEPROM.
//   Format:   #include <Name.h>
// ------------------------------------------------------------
#include <____.h>

// ----- OLED settings (already written) -----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// ----- Game settings (already written) -----
#define BUZZER_PIN 6
#define MAX_LENGTH 50        // longest pattern the game can remember
#define EEPROM_ADDRESS 0     // the "page" in the notebook for the best score

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ------------------------------------------------------------
// STEP 2   (HINT STEP - write the line yourself)
// HINT: An array is a list with numbered boxes. The numbers start
// at 0. We keep the 4 LED pins in one list.
//   Format:   int name[size] = {first, second, third, fourth};
//   Example:  int scores[3] = {10, 20, 30};
// Call it ledPins. It has 4 boxes: 8, 9, 10, 11.
// ------------------------------------------------------------


// ------------------------------------------------------------
// STEP 3   (HINT STEP - write the line yourself)
// HINT: Same idea. A list for the 4 button pins.
// Call it buttonPins. The pins are 2, 3, 4, 5.
// ------------------------------------------------------------


// Already written: the pitch (note) of each pad
int notes[4] = {262, 330, 392, 523};

// ------------------------------------------------------------
// STEP 4
// HINT: This list remembers the pattern. Every round, the
// Arduino writes the next colour in the next box, like a notepad.
// It needs a box for every colour in the longest game: MAX_LENGTH.
//   Format:   int name[size];
// ------------------------------------------------------------
int sequence[____];

// Already written: the game's memory
int patternLength = 0;   // how many colours are in the pattern right now
int score = 0;
int highScore = 0;
int showTime = 500;      // how long each colour shows (gets shorter)

// ------------------------------------------------------------
// Show a big message, a small hint, and the scores on the OLED
// (already written)
// ------------------------------------------------------------
void showScreen(const char* message, const char* hint) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 4);
  display.print(message);

  display.setTextSize(1);
  display.setCursor(0, 28);
  display.print(hint);

  display.setCursor(0, 54);
  display.print("Score:");
  display.print(score);
  display.print("  Best:");
  display.print(highScore);

  display.display();
}

// ------------------------------------------------------------
// Light one pad and play its note.
// A function is a recipe with a name. We write it once and use
// it many times. showColour(2, 500) shows pad 2 for 500 ms.
// ------------------------------------------------------------
void showColour(int colour, int howLong) {

  // --------------------------------------------------------
  // STEP 5
  // HINT: digitalWrite(pin, state) turns a pin ON (HIGH) or OFF (LOW).
  // Turn the LED for this colour ON. ledPins[colour] picks
  // the right box from the list.
  // --------------------------------------------------------
  digitalWrite(ledPins[colour], ____);

  // --------------------------------------------------------
  // STEP 6
  // HINT: tone(pin, pitch) plays a note on the buzzer.
  // Each pad has its own pitch in the list notes.
  // Play the note for this colour: notes[colour].
  // --------------------------------------------------------
  tone(BUZZER_PIN, ____[colour]);

  delay(howLong);

  // --------------------------------------------------------
  // STEP 7   (HINT STEP - write the lines yourself)
  // HINT: Switch everything off again (2 lines).
  //   Turn the LED OFF:   digitalWrite(pin, LOW);
  //   Stop the sound:     noTone(pin);
  // Use ledPins[colour] and BUZZER_PIN.
  // --------------------------------------------------------


  delay(100);   // tiny gap between colours
}

// ------------------------------------------------------------
// Wait until a button is pressed. Gives back which one (0 to 3)
// ------------------------------------------------------------
int waitForButton() {
  while (true) {
    for (int i = 0; i < 4; i++) {

      // ----------------------------------------------------
      // STEP 8
      // HINT: Our buttons work upside down. When a button is NOT
      // pressed the pin reads HIGH. When it IS pressed, it reads
      // the opposite. digitalRead(pin) tells us what the pin is.
      // Fill in what a pressed button reads.
      // ----------------------------------------------------
      if (digitalRead(buttonPins[i]) == ____) {

        // --------------------------------------------------
        // STEP 9   (HINT STEP - write the lines yourself)
        // HINT: While the button is held down, light its LED and
        // play its note (2 lines). It's button number i.
        //   digitalWrite(pin, HIGH);
        //   tone(pin, pitch);
        // Use ledPins[i], BUZZER_PIN and notes[i].
        // --------------------------------------------------


        while (digitalRead(buttonPins[i]) == LOW) { }   // wait until let go

        digitalWrite(ledPins[i], LOW);
        noTone(BUZZER_PIN);
        delay(30);   // stops one press counting twice
        return i;
      }
    }
  }
}

// ------------------------------------------------------------
// Play the whole pattern from the start
// ------------------------------------------------------------
void playPattern() {
  for (int i = 0; i < patternLength; i++) {

    // --------------------------------------------------------
    // STEP 10   (HINT STEP - write the line yourself)
    // HINT: Use the recipe you made in STEP 5 to 7!
    //   Format:   showColour(colour, howLong);
    // The colour is in box i of the list sequence.
    // How long: showTime.
    // --------------------------------------------------------

  }
}

// ------------------------------------------------------------
// Add one random colour to the end of the pattern
// ------------------------------------------------------------
void addColour() {

  // ----------------------------------------------------------
  // STEP 11
  // HINT: random(0, 4) is like rolling a dice with 4 sides:
  // 0, 1, 2 or 3. The first number counts, the last number
  // does NOT. We save the dice roll in the next empty box.
  // How many colours do we have? Put that number in the blank.
  // ----------------------------------------------------------
  sequence[patternLength] = random(0, ____);

  // ----------------------------------------------------------
  // STEP 12   (HINT STEP - write the line yourself)
  // HINT: We used one more box, so patternLength must go up
  // by 1. You can write that as:  name++;
  // ----------------------------------------------------------

}

// ------------------------------------------------------------
// Player repeats the pattern. true = all correct, false = a mistake
// ------------------------------------------------------------
bool playerRepeats() {
  for (int i = 0; i < patternLength; i++) {
    int pressed = waitForButton();

    // --------------------------------------------------------
    // STEP 13
    // HINT: If the button pressed is NOT the same as the colour
    // in box i of the pattern, it's a mistake.
    //   ==  means "is the same as"
    //   !=  means "is NOT the same as"
    // --------------------------------------------------------
    if (pressed ____ sequence[i]) {
      return false;
    }
  }
  return true;
}

// ------------------------------------------------------------
// Game over: sad sound, save the best score if it's a new one
// ------------------------------------------------------------
void gameOver() {
  tone(BUZZER_PIN, 150, 600);   // low sad sound for 600 ms
  delay(700);

  // ----------------------------------------------------------
  // STEP 14
  // HINT: Is this a new best score? We want to know if the
  // score is bigger than highScore.
  //   >  means "is bigger than"       <  means "is smaller than"
  // ----------------------------------------------------------
  if (score ____ highScore) {
    highScore = score;

    // --------------------------------------------------------
    // STEP 15
    // HINT: EEPROM is the notebook that never gets erased.
    // EEPROM.update(page, value) writes a number in the notebook.
    // It only writes if the number changed, which saves the
    // notebook from wearing out. Write the best score on page
    // EEPROM_ADDRESS.
    // --------------------------------------------------------
    EEPROM.____(EEPROM_ADDRESS, highScore);

    showScreen("NEW BEST!", "Well done!");
  } else {
    showScreen("Game Over", "Try again!");
  }

  delay(3000);
}

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);

    // --------------------------------------------------------
    // STEP 16
    // HINT: A normal button needs an extra resistor. The mode
    // INPUT_PULLUP has one built into the Arduino. Use it for
    // the buttons: pinMode(pin, INPUT_PULLUP);
    // --------------------------------------------------------
    pinMode(buttonPins[i], ____);
  }
  pinMode(BUZZER_PIN, OUTPUT);

  // ----------------------------------------------------------
  // STEP 17
  // HINT: Read the best score back from the notebook.
  //   EEPROM.read(page) gives back the number on that page.
  // ----------------------------------------------------------
  highScore = EEPROM.____(EEPROM_ADDRESS);

  // ----------------------------------------------------------
  // STEP 18   (HINT STEP - write the lines yourself)
  // HINT: A brand-new notebook is full of 255s, so the first
  // time you play, highScore will say 255. That's wrong!
  // If highScore is bigger than MAX_LENGTH, set it to 0.
  //   Format:   if (something > something) {
  //               name = value;
  //             }
  // ----------------------------------------------------------


  // ----------------------------------------------------------
  // STEP 19
  // HINT: A new Arduino rolls the same dice in the same order
  // every time. randomSeed shakes the dice first. We shake it
  // with the number from pin A0, which has nothing connected, so
  // it picks up random noise: randomSeed(analogRead(pin));
  // ----------------------------------------------------------
  randomSeed(analogRead(____));

  // Already written: start the OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    while (true);   // OLED not found - stop here
  }
}

void loop() {
  showScreen("Ready?", "Press any button");
  waitForButton();
  delay(500);

  // ----------------------------------------------------------
  // STEP 20   (HINT STEP - write the lines yourself)
  // HINT: Start a fresh game (3 lines). Set:
  //   patternLength to 0
  //   score to 0
  //   showTime to 500
  //   Format:   name = value;
  // ----------------------------------------------------------


  // Already written: keep playing rounds until a mistake
  while (true) {
    addColour();

    showScreen("Watch...", "");
    delay(500);
    playPattern();

    showScreen("Your turn!", "");
    if (!playerRepeats()) {
      break;   // wrong! leave the rounds loop
    }

    score = patternLength;
    showScreen("Nice!", "Get ready...");
    delay(800);

    if (showTime > 150) {
      showTime = showTime - 20;   // a bit faster each round
    }
  }

  gameOver();
}
