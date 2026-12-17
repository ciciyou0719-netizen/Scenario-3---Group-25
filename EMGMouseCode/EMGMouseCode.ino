#include <Mouse.h>

// setup mode boolean = 0; functionNumber = 0
int modeBoolean = 0;
int functionNumber = 0;
int clickBoolean = 0;
int modeSwitchBoolean = 0;
const int sensorPins[4] = {A5,A2,A3,A4};
float rmsResults[4];
float referenceMaxRMS[4] = {0.35, 0.20, 1.2, 0.70};
float percentageRMS[4];
unsigned long lastModeSwitch = 0;
unsigned long lastClick = 0;

const unsigned long modeCooldown = 1000;
const unsigned long clickCooldown = 500;

void setup(){
  Serial.begin(115200);
  delay(1000);
}

// A5 (move right/up) -> extensor carpi; A2 (move left/down) -> FlexerU; 
// A3 -> Biceps (change mode); A4 -> deltoid (click)

// write moveMouse(modeBoolean, functionNumber)
// 0 & 1 right; 1 & 1 up; 0 & 2 left; 1 & 2 down; anything 4 & click0 click; anything 0 stop movement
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
} else if (functionNumber == 3 && modeSwitchBoolean==0 && millis() - lastModeSwitch >= modeCooldown){
    Serial.println("MODE CHANGE");
    modeBoolean = abs(modeBoolean - 1);
    modeSwitchBoolean = 1;
    lastModeSwitch = millis();

} else if (functionNumber==4 && clickBoolean==0 && millis() - lastClick >= clickCooldown){
    Serial.println("CLICK");
    Mouse.click();
    clickBoolean = 1;
    lastClick = millis();
}
  if (functionNumber != 3){
    modeSwitchBoolean = 0;
    
  }
  if (functionNumber!=4){
    clickBoolean = 0;
}
}

// write the RMS function
void windowRMS(){
 unsigned long startTime = millis();
  unsigned long sampleCount = 0;
  unsigned long sumOfSquares[4] = {0, 0, 0, 0};

  while (millis() - startTime < 10) {
    for (int i = 0; i < 4; i++) {
      long EMGSig = analogRead(sensorPins[i]);
      //Serial.println(EMGSig);
      sumOfSquares[i] += (EMGSig * EMGSig);
    }
    sampleCount++;
  }
  for (int i = 0; i < 4; i++) {
    rmsResults[i] = sqrt((float)sumOfSquares[i] / sampleCount) * 5.0 / 1023.0;
    //Serial.println(rmsResults[i]);
  }
}

// write the threshold functio
void threshold(){
// for every window of 200ms
// take readings consecutively (this would take 0.4ms)
// check rms of each
  windowRMS();
  float highest = 0;
  int index = 0;
  for (int i = 0; i < 4; i++) {

    percentageRMS[i] = rmsResults[i] / referenceMaxRMS[i];

    if (percentageRMS[i] > highest) {
      highest = percentageRMS[i];
      //Serial.println(highest);
      index = i;
    }
  }
  
  for (int i = 0; i < 4; i++){
  Serial.print(percentageRMS[i], 3);
  Serial.print("\t");
  }
  Serial.println();

  if (highest > 0.20){
    functionNumber = index + 1;
  } else{
    functionNumber = 0;
  }
  //Serial.println(functionNumber);
  moveMouse();
}

void loop(){
// activate only if A0 is above 3V
  float switchPin = analogRead(A1) * 5.0 / 1023.0;
  //Serial.println(switchPin);
  if (switchPin > 3.1){
    threshold();
  }
}

