// setup mode boolean = 0; functionNumber = 0
int modeBoolean = 0;
int functionNumber = 0;
int clickBoolean = 0;
const int sensorPins[4] = {A0, A1, A2, A3};
float rmsResults[4];

void setup{
  Serial.begin(115200);
  delay(1000)
}

// A1 (move right/up) -> extensor carpi; A2 (move left/down) -> FlexerU; 
// A3 -> Biceps (change mode); A4 -> deltoid (click)

void loop{
// activate only if A0 is above 3V
  int switchPin = analogRead(A0) * 5 / 1024;
  if (switchPin > 3.1){
    threshold();
  }
}

// write moveMouse(modeBoolean, functionNumber)
// 0 & 1 right; 1 & 1 up; 0 & 2 left; 1 & 2 down; anything 4 & click0 click; anything 0 stop movement
void moveMouse(int modeBoolean, int functionNumber, int clickBoolean){
  if (modeBoolean==0 && functionNumber==1){
    serial.println("RIGHT");
  } else if (modeBoolean==1 && functionNumber==1){
    serial.println("UP");
} else if (modeBoolean==0 && functionNumber==2){
    serial.println("LEFT");
} else if (modeBoolean==1 && functionNumber==2){
    serial.println("DOWN");
} else if (functionNumber==4 && clickBoolean==0){
    serial.println("CLICK");
    clickBoolean = 1;
} else if (modeBoolean==0){
    clickBoolean = 0;
}

// write the RMS function
float windowRMS(){
 unsigned long startTime = millis();
  unsigned long sampleCount = 0;
  unsigned long sumOfSquares[4] = {0, 0, 0, 0};

  while (millis() - startTime < 200) {
    for (int i = 0; i < 4; i++) {
      long EMGSig = analogRead(sensorPins[i]);
      sumOfSquares[i] += (EMGSig * EMGSig);
    }
    sampleCount++;
  }
  for (int i = 0; i < 4; i++) {
    rmsResults[i] = (float)sqrt(sumOfSquares[i] / sampleCount) * 5 / 1024;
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
  for (int i = 1; i < 4; i++) {
    if (rmsResults[i] > maxRMS) {
      max = rmsResults[i];
      index = i
    }
  }
  if (max > 4){
    functionNumber = index;
    if (functionNumber == 3){
      functionNumber = 0;
      modeBoolean = abs(modeBoolean-1);
    }
  } else{
    functionNumber = 0;
  }
  moveMouse(modeBoolean, functionNumber)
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

