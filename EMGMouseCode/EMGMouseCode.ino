// A1 (move right/up) -> extensor carpi; A2 (move left/down) -> FlexerU; 
// A3 -> Biceps (change mode); A4 -> deltoid (click)

// activate only if A0 is above 3V
// setup mode boolean = 0; functionNumber = 0

// write moveMouse(modeBoolean, functionNumber)
// 0 & 1 right; 1 & 1 up; 0 & 2 left; 1 & 2 down; anything 4 click; anything 0 stop movement

// write the threshold function
// for every window of 200ms
// take readings consecutively (this would take 0.4ms)
// check rms of each
// if any greater than 8V
//    take the greatest pin
//    if greatest is A3
//        functionNumber = 0
//        modeBoolean = abs(modeBoolean-1)
//    if greatest is A1
//        functionNumber = 1
//    if greatest is A2
//        functionNumber = 2
//    if greatest is A4
//        stopMouse()
//        functionNumber = 4
// else
//    functionNumber = 0
// moveMouse(modeBoolean, functionNumber)