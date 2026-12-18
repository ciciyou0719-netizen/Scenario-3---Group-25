#include <Mouse.h>

// set up booleans and indicators to control mouse function
int modeBoolean = 0;
int clickBoolean = 0;
int modeSwitchBoolean = 0;
int functionNumber = 0;

// set up relevant lists to store multi-channel values
const int sensorPins[4] = {A5,A2,A3,A4};
float rmsResults[4];
float referenceMaxRMS[4] = {0.35, 0.20, 1.2, 0.70};
float percentageRMS[4];

// set up attributes to store time
unsigned long lastModeSwitch = 0;
unsigned long lastClick = 0;

// set up gap time before enabling mode change or click
const unsigned long modeGap = 1000;
const unsigned long clickGap = 500;

// system setup
void setup(){
  Serial.begin(115200);
  delay(1000);
}

// A5 (move right/up) -> extensor carpi; A2 (move left/down) -> FlexerU; 
// A3 -> Biceps (change mode); A4 -> trapzius muscle (click)

// write moveMouse(modeBoolean, functionNumber)
// 0 & 1 right; 1 & 1 up; 0 & 2 left; 1 & 2 down;
// 3, change mode if enabled; 4, click if enabled;
void moveMouse(){
  if (modeBoolean==0 && functionNumber==1){
    Serial.println("RIGHT");
    Mouse.move(15, 0);
} else if (modeBoolean==1 && functionNumber==1){
    Serial.println("UP");
    Mouse.move(0, -15);
} else if (modeBoolean==0 && functionNumber==2){
    Serial.println("LEFT");
    Mouse.move(-15, 0);
} else if (modeBoolean==1 && functionNumber==2){
    Serial.println("DOWN");
    Mouse.move(0, 15);
} else if (functionNumber==3 && modeSwitchBoolean==0){
    Serial.println("MODE CHANGE");
    modeBoolean = abs(modeBoolean - 1);
    modeSwitchBoolean = 1;
    lastModeSwitch = millis();
} else if (functionNumber==4 && clickBoolean==0){
    Serial.println("CLICK");
    Mouse.click();
    clickBoolean = 1;
    lastClick = millis();
} if (functionNumber != 3 && millis() - lastModeSwitch >= modeGap){
    modeSwitchBoolean = 0;
} if (functionNumber!=4 && millis() - lastClick >= clickGap){
    clickBoolean = 0;
}}

// write the RMS function
void windowRMS(){
  // set up local attributes
  unsigned long startTime = millis();
  unsigned long sampleCount = 0;
  unsigned long sumOfSquares[4] = {0, 0, 0, 0};

  // given timeframe of 10ms to calculate RMS
  while (millis() - startTime < 10) {
    for (int i = 0; i < 4; i++) {
      long EMGSig = analogRead(sensorPins[i]);
      //Serial.println(EMGSig);
      sumOfSquares[i] += (EMGSig * EMGSig);
    }
    sampleCount++;
  } // calculate the actual voltages
  for (int i = 0; i < 4; i++) {
    rmsResults[i] = sqrt((float)sumOfSquares[i] / sampleCount) * 5.0 / 1023.0;
    //Serial.println(rmsResults[i]);
  }}

// write the threshold functio
void threshold(){
  windowRMS(); // calculate the RMS voltages
  //set up local attributes
  float highest = 0;
  int index = 0;
  for (int i = 0; i < 4; i++) {
    percentageRMS[i] = rmsResults[i] / referenceMaxRMS[i];
    if (percentageRMS[i] > highest) {
      highest = percentageRMS[i];
      //Serial.println(highest);
      index = i;
    }}
  // show percentage signal strengths in serial monitor
  for (int i = 0; i < 4; i++){
  Serial.print(percentageRMS[i], 3);
  Serial.print("\t");
  }
  Serial.println();
  // take the maximum and excecute mouse function if percentage >20% 
  if (highest > 0.20){
    functionNumber = index + 1;
  } else{
    functionNumber = 0;
  }
  //Serial.println(functionNumber);
  moveMouse();
}

void loop(){
// activate only if A0 is above 3.1V
  float switchPin = analogRead(A1) * 5.0 / 1023.0;
  //Serial.println(switchPin);
  if (switchPin > 3.1){
    threshold();
  }}

