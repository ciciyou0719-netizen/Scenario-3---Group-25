// setup mode boolean = 0; functionNumber = 0
int modeBoolean = 0;
int functionNumber = 0;
int clickBoolean = 0;
int modeSwitchBoolean = 0;
const int sensorPins[4] = {A1, A2, A3, A4};
float rmsResults[4];

void setup(){
  Serial.begin(115200);
  delay(1000);
}

// A1 (move right/up) -> extensor carpi; A2 (move left/down) -> FlexerU; 
// A3 -> Biceps (change mode); A4 -> deltoid (click)

// write moveMouse(modeBoolean, functionNumber)
// 0 & 1 right; 1 & 1 up; 0 & 2 left; 1 & 2 down; anything 4 & click0 click; anything 0 stop movement
void moveMouse(){
  if (modeBoolean==0 && functionNumber==1){
    Serial.println("RIGHT");
    // Mouse.move(10, 0, 0);
  } else if (modeBoolean==1 && functionNumber==1){
    Serial.println("UP");
    // Mouse.move(0, -10, 0);
} else if (modeBoolean==0 && functionNumber==2){
    Serial.println("LEFT");
    // Mouse.move(-10, 0, 0);
} else if (modeBoolean==1 && functionNumber==2){
    Serial.println("DOWN");
    // Mouse.move(0, 10, 0);
} else if (functionNumber==4 && clickBoolean==0){
    Serial.println("CLICK");
    // Mouse.click();
    clickBoolean = 1;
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

  while (millis() - startTime < 200) {
    for (int i = 0; i < 4; i++) {
      long EMGSig = analogRead(sensorPins[i]);
      //Serial.println(EMGSig);
      sumOfSquares[i] += (EMGSig * EMGSig);
    }
    sampleCount++;
  }
  for (int i = 0; i < 4; i++) {
    rmsResults[i] = (float)sqrt(sumOfSquares[i] / sampleCount) * 5.0 / 1023.0;
    //Serial.println(rmsResults[i]);
  }
}

// write the threshold functio
void threshold(){
// for every window of 200ms
// take readings consecutively (this would take 0.4ms)
// check rms of each
  windowRMS();
  float max = 0;
  int index = 0;
  for (int i = 0; i < 4; i++) {
    if (rmsResults[i] > max) {
      max = rmsResults[i];
      //Serial.println(max);
      index = i;
    }
  }
  if (max > 0.4){
    functionNumber = index + 1;
    if (functionNumber == 3 && modeSwitchBoolean==0){
      functionNumber = 0;
      modeBoolean = abs(modeBoolean-1);
      modeSwitchBoolean = 1;
    }
    if (functionNumber != 3){
      modeSwitchBoolean = 0 ;
    }
  } else{
    functionNumber = 0;
  }
  moveMouse();
}

// if any greater than 8V
//    if greatest is A3
//        functionNumber = 0
//        modeBoolean = abs(modeBoolean-1)
//    elif greatest is A1
//        functionNumber = 1
//    elif greatest is A2
//        functionNumber = 2
//    elif greatest is A4
//        functionNumber = 4
// else
//    functionNumber = 0
// moveMouse(modeBoolean, functionNumber)

void loop(){
// activate only if A0 is above 3V
  float switchPin = analogRead(A0)*5/1023;
  Serial.println(switchPin);
  if (switchPin > 3.1){
    threshold();
  }
}

