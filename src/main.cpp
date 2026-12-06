#include <Arduino.h>
#include <Adafruit_NeoMatrix.h>
#include <IRremote.hpp>

#define IR_RECEIVE_PIN 12

#define CODE_HOME_SCORE_UP           0xBA45FF00
#define CODE_HOME_SCORE_DOWN         0xBB44FF00
#define CODE_AWAY_SCORE_UP           0xB847FF00
#define CODE_AWAY_SCORE_DOWN         0xBC43FF00
#define CODE_HOME_SELECT             0xF807FF00
#define CODE_AWAY_SELECT             0xEA15FF00
#define CODE_VICTORY_SELECT          0xF609FF00
#define CODE_DISPLAY_VICTORY_SCORE   0xB946FF00
#define CODE_TORCH_SELECT            0xE619FF00
#define CODE_RESET                   0xBF40FF00
#define CODE_0                       0xE916FF00
#define CODE_1                       0xF30CFF00
#define CODE_2                       0xE718FF00
#define CODE_3                       0xA15EFF00
#define CODE_4                       0xF708FF00
#define CODE_5                       0xE31CFF00
#define CODE_6                       0xA55AFF00
#define CODE_7                       0xBD42FF00
#define CODE_8                       0xAD52FF00
#define CODE_9                       0xB54AFF00
#define CODE_ENTER                   0xF20DFF00
typedef enum selected_option {
  HOME_SELECTED,
  AWAY_SELECTED,
  VICTORY_SELECTED,
  TORCH_SELECTED,
  NONE_SELECTED
};

#define NUM_LEDS 256

// Define the pin connected to the DIN pin of the matrix
#define DATA_PIN 13

// Create a NeoPixel object
// Adafruit_NeoPixel matrix = Adafruit_NeoPixel(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(16, 16, 13,
  NEO_MATRIX_TOP     + NEO_MATRIX_LEFT +
  NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG,
  NEO_GRB            + NEO_KHZ800);

int victory_score = 11;
int h = 0, a = 0;
selected_option option = NONE_SELECTED;

void updateScores(int home, int away) {
  matrix.clear();

  if(option == HOME_SELECTED)
  matrix.fillRect(0,0,16,7,matrix.Color(255,0,0));
  else
  matrix.fillRect(0,0,16,7,matrix.Color(0,0,0));

  if(option == AWAY_SELECTED)
  matrix.fillRect(0,9,16,7,matrix.Color(0,0,255));
  else
  matrix.fillRect(0,9,16,7,matrix.Color(0,0,0));

  matrix.setCursor(1,0);
  matrix.setTextSize(1);
  if(home == victory_score)
  matrix.setTextColor(matrix.Color(0,255,0),matrix.Color(0,0,0));
  else
  matrix.setTextColor(matrix.Color(255,0,0),matrix.Color(0,0,0));
  matrix.print(home);
  matrix.setCursor(1,9);
  if(away == victory_score)
  matrix.setTextColor(matrix.Color(0,255,0),matrix.Color(0,0,0));
  else
  matrix.setTextColor(matrix.Color(0,0,255),matrix.Color(0,0,0));
  matrix.print(away);

  matrix.drawFastVLine(15,0,7, matrix.Color(255,0,0));
  matrix.drawFastVLine(15,9,7, matrix.Color(0,0,255));
  if(home == victory_score-1)
  matrix.fillRect(13,4,2,3,matrix.Color(255,0,0));
  else if(home == victory_score)
  matrix.fillRect(13,0,2,7,matrix.Color(255,0,0));

  if(away == victory_score-1)
  matrix.fillRect(13,13,2,3,matrix.Color(0,0,255));
  else if(away == victory_score)
  matrix.fillRect(13,9,2,7,matrix.Color(0,0,255));

  matrix.show();
}
void displayVictoryScore(bool skip = false) {
  matrix.clear();
  if(option == VICTORY_SELECTED)
    matrix.fillRect(0,3,16,10,matrix.Color(255,255,0));
  matrix.setCursor(3,4);
  matrix.setTextColor(matrix.Color(255,255,0), matrix.Color(0,0,0));
  matrix.print(victory_score);
  matrix.show();
  if(option == NONE_SELECTED && !skip) {
    delay(2000);
    matrix.clear();
    updateScores(h,a);
  }
  else if(option == NONE_SELECTED && skip)
    updateScores(h,a);
}
void displayBrightness() {
  matrix.clear();
  matrix.setCursor(3,4);
  matrix.setTextColor(matrix.Color(255,255,255), matrix.Color(0,0,0));
  matrix.print(matrix.getBrightness());
  matrix.show();
  delay(250);
  long last = millis();
  while(millis() - last < 2000) {
    if(digitalRead(0) == LOW) {
      matrix.setBrightness(matrix.getBrightness()+5);
      matrix.clear();
      matrix.setCursor(3,4);
      matrix.setTextColor(matrix.Color(255,255,255), matrix.Color(0,0,0));
      matrix.print(matrix.getBrightness());
      matrix.show();
      delay(250);
      last = millis();
    }
    else if(digitalRead(14) == LOW) {
      matrix.setBrightness(matrix.getBrightness()-5);
      matrix.clear();
      matrix.setCursor(3,4);
      matrix.setTextColor(matrix.Color(255,255,255), matrix.Color(0,0,0));
      matrix.print(matrix.getBrightness());
      matrix.show();
      delay(250);
      last = millis();
    }
  }
  matrix.clear();
}

void setup() {
  pinMode(14, INPUT);
  pinMode(0, INPUT);
  Serial.begin(115200);
  matrix.begin(); // Initialize the NeoPixel library
  matrix.setTextWrap(false);
  matrix.show();  // Turn off all LEDs initially
  matrix.setBrightness(5);
  IrReceiver.begin(IR_RECEIVE_PIN);
  updateScores(h,a);
  
  // matrix.drawFastVLine(7,0,9,matrix.Color(255,255,255));
  // matrix.drawFastVLine(8,0,9,matrix.Color(255,255,255));
  // matrix.drawFastHLine(0,9,16,matrix.Color(255,255,255));
}
void verifyScores() {
  if(h == a && h == victory_score-1) {
    victory_score++;
    displayVictoryScore();
  }
}
int val = 0;
long last = millis();
int inp = 0;
void input() {
  // if(val == 0 && inp == 0) {
  //   inp = 0;
  // }
  // else {
    if(millis() - last < 1000 && inp < 10) {
      inp *= 10;
      inp += val;
    }
    else
      inp = val;

  // }
  if(option == HOME_SELECTED) {
    h = inp;
    updateScores(h,a);
  }
  else if(option == AWAY_SELECTED) {
    a = inp;
    updateScores(h,a);
  }
  else if(option == VICTORY_SELECTED) {
    victory_score = inp;
    displayVictoryScore();
  }
  last = millis();
}
void loop() {
  if(digitalRead(0) == LOW) {
    matrix.setBrightness(matrix.getBrightness()+5);
    displayBrightness();
    if(option == TORCH_SELECTED) {
      matrix.fillScreen(matrix.Color(255,255,255));
      matrix.show();
    }
    else if(option == VICTORY_SELECTED) {
      displayVictoryScore();
    }
    else {
      updateScores(h,a);
    }
    delay(250);
  }
  else if(digitalRead(14) == LOW) {
    matrix.setBrightness(matrix.getBrightness()-5);
    displayBrightness();
    if(option == TORCH_SELECTED) {
      matrix.fillScreen(matrix.Color(255,255,255));
      matrix.show();
    }
    else if(option == VICTORY_SELECTED) {
      displayVictoryScore();
    }
    else {
      updateScores(h,a);
    }
    delay(250);
  }
  
  if (IrReceiver.decode()) {
    // Print received IR information
    Serial.println("IR Signal Received!");

    Serial.print("Protocol: ");
    Serial.println(IrReceiver.decodedIRData.protocol);

    Serial.print("Address: 0x");
    Serial.println(IrReceiver.decodedIRData.address, HEX);

    Serial.print("Command: 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);

    Serial.print("Raw Data: 0x");
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

    Serial.println("--------------------");
    switch(IrReceiver.decodedIRData.decodedRawData) {
      case CODE_HOME_SCORE_UP:
        if(option == NONE_SELECTED) {
          if(h < 100)
            h++;
          verifyScores();
          updateScores(h,a);
        }
        break;
      case CODE_HOME_SCORE_DOWN:
        if(option == NONE_SELECTED) {
          if(h>0)
            h--;
          verifyScores();
          updateScores(h,a);
        }
        break;
      case CODE_AWAY_SCORE_UP:
        if(option == NONE_SELECTED) {
          if(a < 100)
            a++;
          verifyScores();
          updateScores(h,a);
        }
        break;
      case CODE_AWAY_SCORE_DOWN:
        if(option == NONE_SELECTED) {
          if(a > 0)
            a--;
          verifyScores();
          updateScores(h,a);
        }
        break;
      case CODE_DISPLAY_VICTORY_SCORE:
        displayVictoryScore();
        break;
      case CODE_RESET:
        victory_score = 11;
        h = 0;
        a = 0;
        option == NONE_SELECTED;
        displayVictoryScore();
        break;
      
      case CODE_HOME_SELECT:
        if(option != HOME_SELECTED)
          option = HOME_SELECTED;
        else
          option = NONE_SELECTED;
        updateScores(h,a);
        break;
      case CODE_AWAY_SELECT:
        if(option != AWAY_SELECTED)
          option = AWAY_SELECTED;
        else
          option = NONE_SELECTED;
        updateScores(h,a);
        break;
      case CODE_VICTORY_SELECT:
        if(option != VICTORY_SELECTED)
          option = VICTORY_SELECTED;
        else
          option = NONE_SELECTED;
        displayVictoryScore(true);
        break;
      case CODE_TORCH_SELECT:
        if(option != TORCH_SELECTED) {
          option = TORCH_SELECTED;
          matrix.fillScreen(matrix.Color(255,255,255));
          matrix.show();
        }
        else {
          updateScores(h,a);
          option = NONE_SELECTED;
        }
        break;
      
      case CODE_0:
        if(option != NONE_SELECTED)
          val = 0;
          input();
        break;
      case CODE_1:
        if(option != NONE_SELECTED)
          val = 1;
          input();
        break;
      case CODE_2:
        if(option != NONE_SELECTED)
          val = 2;
          input();
        break;
      case CODE_3:
        if(option != NONE_SELECTED)
          val = 3;
          input();
        break;
      case CODE_4:
        if(option != NONE_SELECTED)
          val = 4;
          input();
        break;
      case CODE_5:
        if(option != NONE_SELECTED)
          val = 5;
          input();
        break;
      case CODE_6:
        if(option != NONE_SELECTED)
          val = 6;
          input();
        break;
      case CODE_7:
        if(option != NONE_SELECTED)
          val = 7;
          input();
        break;
      case CODE_8:
        if(option != NONE_SELECTED)
          val = 8;
          input();
        break;
      case CODE_9:
        if(option != NONE_SELECTED)
          val = 9;
          input();
        break;
    }

    // Prepare for the next signal
    IrReceiver.resume();
  }
}