void updateLeds() {
  if (currentScreen == 1) {
    digitalWrite(pinGreenLed1, stateB1 ? HIGH : LOW);
    digitalWrite(pinGreenLed2, stateB2 ? HIGH : LOW);
    digitalWrite(pinGreenLed3, stateB3 ? HIGH : LOW);
    digitalWrite(pinGreenLed4, stateB4 ? HIGH : LOW);
    digitalWrite(pinRedLed, redLedState ? HIGH : LOW);
  } 
  else if (currentScreen == 2) {
    digitalWrite(pinGreenLed1, cutWires[0] ? HIGH : LOW);
    digitalWrite(pinGreenLed2, cutWires[1] ? HIGH : LOW);
    digitalWrite(pinGreenLed3, cutWires[2] ? HIGH : LOW);
    digitalWrite(pinGreenLed4, LOW);
    digitalWrite(pinRedLed, LOW);
  } 
  else if (currentScreen == 4) {
    digitalWrite(pinGreenLed1, solvedModules[0] ? HIGH : LOW);
    digitalWrite(pinGreenLed2, solvedModules[1] ? HIGH : LOW);
    digitalWrite(pinGreenLed3, solvedModules[2] ? HIGH : LOW);
    digitalWrite(pinGreenLed4, solvedModules[3] ? HIGH : LOW);

    if (explosionPlayed) {
      digitalWrite(pinRedLed, HIGH);
    } else if (redLedBlinking) {
      if (currentTime - blinkLedStartTime >= 120) {
        redLedBlinking = false;
        digitalWrite(pinRedLed, LOW);
      } else {
        digitalWrite(pinRedLed, HIGH);
      }
    } else {
      digitalWrite(pinRedLed, LOW);
    }
  }
  else if (currentScreen == 8) {
    if (testSubScreen == 1) {
      digitalWrite(pinGreenLed1, solvedModules[0] ? HIGH : LOW);
      digitalWrite(pinGreenLed2, LOW);
      digitalWrite(pinGreenLed3, LOW);
      digitalWrite(pinGreenLed4, LOW);

      if (explosionPlayed) {
        digitalWrite(pinRedLed, HIGH);
      } else if (redLedBlinking) {
        if (currentTime - blinkLedStartTime >= 120) {
          redLedBlinking = false;
          digitalWrite(pinRedLed, LOW);
        } else {
          digitalWrite(pinRedLed, HIGH);
        }
      } else {
        digitalWrite(pinRedLed, LOW);
      }
    } else {
      digitalWrite(pinGreenLed1, LOW);
      digitalWrite(pinGreenLed2, LOW);
      digitalWrite(pinGreenLed3, LOW);
      digitalWrite(pinGreenLed4, LOW);
      digitalWrite(pinRedLed, LOW);
    }
  }
  else {
    digitalWrite(pinGreenLed1, LOW);
    digitalWrite(pinGreenLed2, LOW);
    digitalWrite(pinGreenLed3, LOW);
    digitalWrite(pinGreenLed4, LOW);
    digitalWrite(pinRedLed, LOW);
  }
}
