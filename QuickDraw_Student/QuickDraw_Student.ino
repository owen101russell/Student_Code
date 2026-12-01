/*
  QUICK DRAW DUEL  -  Student Version
  Name: ______________________

  WIRING
     Player 1 button     one leg -> pin 2,   other leg -> GND
     Player 2 button     one leg -> pin 3,   other leg -> GND
     Blue LED   (P1)     long leg -> pin 8
     Yellow LED (P2)     long leg -> pin 9
     Red LED             long leg -> pin 10
     Green LED           long leg -> pin 11
        (every LED: short leg -> 220 ohm resistor -> GND)
     Buzzer              one leg -> pin 6,   other leg -> GND
     OLED                VCC -> 5V, GND -> GND, SDA -> A4, SCL -> A5

  Fill in every ____ .   HINT STEP = write the line yourself.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ----- OLED settings (already written) -----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// ----- Pins (already written) -----
#define PLAYER1_LED 8
#define PLAYER2_LED 9
#define RED_LED 10
#define GREEN_LED 11
#define BUZZER_PIN 6

// STEP 1
// HINT: #define gives a pin a name.   Format:  #define NAME PIN_NUMBER
// Player 1's button is on pin 2.
#define BUTTON1 ____

// STEP 2   (HINT STEP - write the line yourself)
// HINT: Same idea. Player 2's button is on pin 3. Call it BUTTON2.


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int p1Wins = 0;
int p2Wins = 0;

// ------------------------------------------------------------
// Already written: shows a message, an optional time, and the scores
// ------------------------------------------------------------
void showScreen(const char* message, const char* hint, long reaction) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 4);
  display.print(message);

  display.setTextSize(1);
  display.setCursor(0, 28);
  display.print(hint);

  if (reaction > 0) {
    display.setCursor(0, 40);
    display.print("Time: ");
    display.print(reaction);
    display.print(" ms");
  }

  display.setCursor(0, 54);
  display.print("P1:");
  display.print(p1Wins);
  display.print("   P2:");
  display.print(p2Wins);

  display.display();
}

// ------------------------------------------------------------
// Already written: a player pressed too early, the OTHER player scores
// ------------------------------------------------------------
void tooEarly(int player) {
  digitalWrite(RED_LED, LOW);
  tone(BUZZER_PIN, 150, 600);

  if (player == 1) {
    p2Wins = p2Wins + 1;
    digitalWrite(PLAYER2_LED, HIGH);
    showScreen("Too early!", "P1 jumped the gun!", 0);
  } else {
    p1Wins = p1Wins + 1;
    digitalWrite(PLAYER1_LED, HIGH);
    showScreen("Too early!", "P2 jumped the gun!", 0);
  }

  delay(2500);
  digitalWrite(PLAYER1_LED, LOW);
  digitalWrite(PLAYER2_LED, LOW);
}

void setup() {
  pinMode(PLAYER1_LED, OUTPUT);
  pinMode(PLAYER2_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // STEP 3
  // HINT: Buttons use the mode INPUT_PULLUP.
  //   Format:  pinMode(pin, INPUT_PULLUP);
  pinMode(BUTTON1, ____);

  // STEP 4   (HINT STEP - write the line yourself)
  // HINT: Same as STEP 3, but for BUTTON2.


  // Already written: start the OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    while (true);   // OLED not found - stop here
  }

  // Already written: wait for the first button press, then use the
  // exact time of that press to shake the dice for random()
  showScreen("Duel!", "Press to start", 0);
  while (digitalRead(BUTTON1) == HIGH && digitalRead(BUTTON2) == HIGH) { }
  randomSeed(micros());
}

void loop() {
  // Already written: wait until both players let go of their buttons
  while (digitalRead(BUTTON1) == LOW || digitalRead(BUTTON2) == LOW) { }

  showScreen("Get ready", "Don't press yet!", 0);

  // STEP 5
  // HINT: digitalWrite(pin, state) turns a pin ON (HIGH) or OFF (LOW).
  // Turn the RED light ON.
  digitalWrite(RED_LED, ____);

  // STEP 6
  // HINT: random(small, big) picks a surprise number, like a dice.
  // The numbers are in thousandths of a second, so 2000 = 2 seconds.
  // We want a wait of 2 to 5 seconds. (The last number is not included.)
  long waitTime = random(2000, ____);

  // Already written: wait that long, but if someone presses too
  // early, they lose the round
  unsigned long startWait = millis();
  while (millis() - startWait < waitTime) {
    if (digitalRead(BUTTON1) == LOW) {
      tooEarly(1);
      return;
    }
    if (digitalRead(BUTTON2) == LOW) {
      tooEarly(2);
      return;
    }
  }

  // STEP 7
  // HINT: GO time! Switch the RED light OFF and the GREEN light ON.
  digitalWrite(RED_LED, ____);
  digitalWrite(GREEN_LED, ____);

  // Already written: beep and show GO
  tone(BUZZER_PIN, 880, 200);
  showScreen("GO!", "Press your button!", 0);

  // STEP 8
  // HINT: The Arduino has a stopwatch inside. millis() tells us how
  // many thousandths of a second have passed since it was switched on.
  // Save the time of GO so we can measure the reaction later.
  //   Format:  unsigned long name = millis();
  unsigned long goTime = ____();

  int winner = 0;
  while (winner == 0) {

    // STEP 9
    // HINT: If Player 1's button is pressed (it reads LOW),
    // Player 1 is the winner. Write the player number.
    if (digitalRead(BUTTON1) == LOW) {
      winner = ____;
    }

    // STEP 10   (HINT STEP - write the lines yourself)
    // HINT: Do the same for Player 2 (3 lines):
    //   if (the button reads LOW) {
    //     winner = number;
    //   }


  }

  // STEP 11
  // HINT: How fast was the winner? Look at the stopwatch NOW and
  // take away the time of GO. Which variable holds the time of GO?
  long reaction = millis() - ____;

  digitalWrite(GREEN_LED, LOW);

  if (winner == 1) {
    // STEP 12
    // HINT: Player 1 gets a point.   Example:  score = score + 1;
    p1Wins = p1Wins + ____;

    digitalWrite(PLAYER1_LED, HIGH);
    showScreen("Player 1", "wins! Fastest finger", reaction);
  } else {
    // STEP 13   (HINT STEP - write the line yourself)
    // HINT: Player 2 gets a point. Same as STEP 12, but p2Wins.


    digitalWrite(PLAYER2_LED, HIGH);
    showScreen("Player 2", "wins! Fastest finger", reaction);
  }

  // Already written: show the result, then start the next round
  delay(3000);
  digitalWrite(PLAYER1_LED, LOW);
  digitalWrite(PLAYER2_LED, LOW);
}
