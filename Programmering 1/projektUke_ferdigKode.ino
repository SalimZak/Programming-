//projekt uke
//gruppe GOAT
//oppgave 6
//Reaksjonsspill

const int buttonPin = 3;
const int redPin = 15;
const int yellowPin = 17;

const int buttonPin2 = 2;
const int redPin2 = 16;
const int yellowPin2 = 18;

const int buzzPin = 21;

static int player1 = 0;
static int player2 = 0;

static unsigned long startTime = 0;

#include "SevSeg.h"
SevSeg sevseg;
SevSeg sevseg2;

//startUp: Venter på buzzer. Minuspoeng
//gameOn: Førstemann. +poeng
//cd: gjør ikke en dritt
enum possibleStates { startUp,
                      gameOn,
                      cooldown };
possibleStates state = startUp;

void setup() {
  byte numDigits = 1;
  byte digitPins[] = {};
  byte segmentPins[] = {30, 28, 22, 24, 26, 32, 34};
  bool resistorsOnSegments = true;

  byte numDigits2 = 1;
  byte digitPins2[] = {};
  byte segmentPins2[] = {46, 44, 38, 40, 42, 48, 50};
  bool resistorsOnSegments2 = true;

  byte hardwareConfig = COMMON_CATHODE; 
  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments);
  sevseg.setBrightness(90);

  sevseg2.begin(hardwareConfig, numDigits2, digitPins2, segmentPins2, resistorsOnSegments2);
  sevseg2.setBrightness(90);


  pinMode(yellowPin, OUTPUT);
  pinMode(yellowPin2, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(redPin2, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(buttonPin2, INPUT);
  pinMode(buzzPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(buttonPin), playerOne, RISING);
  attachInterrupt(digitalPinToInterrupt(buttonPin2), playerTwo, RISING);
  Serial.begin(9600);
}

void loop() {
  static bool firstTime = true;
  static bool firstTime2 = true;
  static bool firstTime3 = true;
  switch (state) {
    case startUp:
      if (firstTime == true) {
        digitalWrite(yellowPin, LOW);
        digitalWrite(yellowPin2, LOW);
        int time = rand() %6000 +2000;
        delay(time);
        firstTime = !firstTime;
        firstTime3 = true;
        state = gameOn;
      }
      break;
    case gameOn:
      if (firstTime2 == true) {
        digitalWrite(redPin, LOW);
        digitalWrite(redPin2, LOW);
        tone(buzzPin, 500);
        startTime = millis(); //legger inn tiden nå
        firstTime2 = false;
      }
      break;
    case cooldown:
      if (firstTime3 == true) {
        noTone(buzzPin);
        delay(5000);
        state = startUp;
        firstTime3 = !firstTime3;
        firstTime = !firstTime;
        firstTime2 = !firstTime2;
      }
      break;
  }
  sevseg.setNumber(player1);
  sevseg.refreshDisplay();      

  sevseg2.setNumber(player2);
  sevseg2.refreshDisplay();

  gameLength(player1, player2);
}

void playerOne() {
  if (state == startUp) {
    digitalWrite(redPin, HIGH);
    player1 -= 1;
  }
  if (state == gameOn) {
    digitalWrite(yellowPin, HIGH);
    recordTime();
    player1 += 1;
    state = cooldown;
  }
}

void playerTwo() {
  if (state == startUp) {
    digitalWrite(redPin2, HIGH);
    player2 -= 1;
  }
  if (state == gameOn) {
    digitalWrite(yellowPin2, HIGH);
    recordTime();
    player2 += 1;
    state = cooldown;
  }
}

void gameLength(int p1, int p2){
    if(p1 == 3){
      Serial.print("Player one won!");
      noTone(buzzPin);
      while(1){}
    }
    if(p2 == 3){
      Serial.print("Player two won!");
      noTone(buzzPin);
      while(1){}
    }
}

void recordTime(){
static int buttonFirstTime = 1;
static unsigned long pressTime = 0;
  if(buttonFirstTime == 1){
      buttonFirstTime=0;
  } 
    pressTime = millis()- startTime;
if(pressTime >= buttonFirstTime){
   Serial.print("Tid: ");
   Serial.print(pressTime);
   Serial.print("ms: ");
  }
}