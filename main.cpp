const int RIGHT_LED = 11;
const int LEFT_LED = 10;
const int RIGHT_BUTTON = 13;
const int LEFT_BUTTON = 12;
const int SPEAKER = 7;

const int MAX_LENGTH = 50;
int level = 1;
char seq[MAX_LENGTH] = {'L'};

void setup() {
  pinMode(RIGHT_LED, OUTPUT);
  pinMode(LEFT_LED, OUTPUT);
  pinMode(RIGHT_BUTTON, INPUT);
  pinMode(LEFT_BUTTON, INPUT);
  pinMode(SPEAKER, OUTPUT);
  Serial.begin(9600);
  Serial.print("Game starting... ");
  Serial.println();
  Serial.println();
  randomSeed(analogRead(A0));
  //play startup sound
  //nextLevel(); //initiliaze the 0th part of the seq
}



void playSound(int soundID) {

  if (soundID == 1) {
    //game start sound
   
   
  }
  else if (soundID == 2) {
    //game end sound
    delay (500);
    tone(7, 392, 200);
    delay(230);
    tone(7, 311, 200);
    delay(230);
    tone(7, 196, 500);
    delay(500);
   
  }
  else if (soundID == 3) {
    //correct order jingle
    delay(500);
    tone(7, 523, 150);
    delay(180);
    tone(7, 659, 150);
    delay(180);
    tone(7, 784, 150);
    delay(180);
    tone(7, 1047, 400);
    delay(400);
   
  }
  else if (soundID == 4) {
    //light order sound
    tone(7, 330, 300);
}
  else if (soundID == 5) {
    //player right button click
    tone(7, 330, 300);
  }
  else if (soundID == 6) {
    //player left button click
    tone(7, 330, 300);
   
  }
 
 
    //play sound based off given integer in parameter
    //sounds are taken from github
    //call this function every time the player clicks on one of the buttons or player loses game starts lights go on etc

}

char getUserInput() {
    unsigned long startTime = millis();

    while (millis() - startTime < 5000) {

        if (digitalRead(LEFT_BUTTON) == HIGH) {
            Serial.print("L");
            digitalWrite(LEFT_LED, HIGH);
            playSound(6);
            delay(200);
            digitalWrite(LEFT_LED, LOW);


            while (digitalRead(LEFT_BUTTON) == HIGH) {
                // Wait for button release
            }

            delay(20);
            return 'L';
        }

        if (digitalRead(RIGHT_BUTTON) == HIGH) {
            Serial.print("R");
            digitalWrite(RIGHT_LED, HIGH);
            playSound(5);
            delay(200);
            digitalWrite(RIGHT_LED, LOW);

            while (digitalRead(RIGHT_BUTTON) == HIGH) {
                // Wait for button release
            }

            delay(20);
            return 'R';
        }
    }

    Serial.println("You ran out of time!");
    return 'X';
}

int playerMove(void) {
    Serial.print("You pressed: ");

    for (int i = 0; i < level; ++i) {
        char move = getUserInput();

        if (move != seq[i]) {
            Serial.println();
            Serial.println("Wrong! Game Over!");
            playSound(2);
            level = 1;
            return 0;
        }
    }
 
    playSound(3);
    ++level;

    Serial.println();
    Serial.print("Correct! Move to Level ");
    Serial.println(level);

    return 1;
}

void displayseq(void) {
  Serial.print("Level: ");
  Serial.print(level);
  Serial.println();
 
  //serial monitor display
  Serial.print("LED sequence: ");
  for (int i = 0; i < level; i++){
    if (seq[i] == 'L') {
      Serial.print('L');
    }
    else {
      Serial.print('R');
    }
  }
  Serial.println("\n");
 
  //Physical LED display
  for (int i = 0; i < level; i++){
    if (seq[i] == 'L') {
      digitalWrite(LEFT_LED, HIGH);
      playSound(4);
      delay(250);
      digitalWrite(LEFT_LED, LOW);
      delay(350);
    }
    else {
      digitalWrite(RIGHT_LED, HIGH);
      playSound(4);
      delay(250);
      digitalWrite(RIGHT_LED, LOW);
      delay(350);
    }
  }
}

void nextLevel(void) {
    if (random(0, 2) == 0) {
        seq[level - 1] = 'R';
    }
    else {
        seq[level - 1] = 'L';
    }
}




void loop() {
 
  displayseq();
  delay(1000);
 
 
  playerMove();
 
 
  nextLevel();
 
}
