void checkWires() {
  for (int i = 0; i < 3; i++) {
    if (!cutWires[i]) {
      int numLows = 0;
      for(int k = 0; k < 100; k++) {
        if(digitalRead(wirePins[i]) == LOW) numLows++;
        delayMicroseconds(100); 
      }
      if (numLows > 15) lowCounter[i]++;
      if (lowCounter[i] >= 3) {
        cutWires[i] = true; 
        lastLowTime[i] = currentTime; 
      }
      if (currentTime - lastResetTime[i] >= 2000) {
        lowCounter[i] = 0; 
        lastResetTime[i] = currentTime; 
      }
    } else {
      if (digitalRead(wirePins[i]) == LOW) lastLowTime[i] = currentTime; 
      if (currentTime - lastLowTime[i] >= 1000) {
        cutWires[i] = false; 
        lowCounter[i] = 0;
        lastResetTime[i] = currentTime;
      }
    }
  }
}

int checkCutWire() {
  for (int i = 0; i < 3; i++) {
    if (cutWires[i] && !prevCutWires[i]) {
      prevCutWires[i] = true;
      return i;
    } else if (!cutWires[i]) {
      prevCutWires[i] = false;
    }
  }
  return -1;
}
