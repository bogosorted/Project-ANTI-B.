// =============================================
// Calcula o próximo time de beep (MESMO algorithm do Python)
// stop manter LED perfeitamente synchronized com o áudio.
// =============================================
unsigned long calculateNextBeep(unsigned long currentBeepMs, unsigned long durationMs) {
  float currentTimeSec = currentBeepMs / 1000.0;
  float totalSec = durationMs / 1000.0;
  float remainingSec = totalSec - currentTimeSec;
  float interval;

  if (remainingSec > 30.0) {
    float calmProgress = 1.0 - (remainingSec - 30.0) / (totalSec - 30.0);
    interval = 1.0 - (calmProgress * 0.5);
  } else {
    float franticProgress = 1.0 - (remainingSec / 30.0);
    interval = 0.5 - (franticProgress * 0.42);
    if (interval < 0.08) interval = 0.08;
  }

  return currentBeepMs + (unsigned long)((interval + 0.06) * 1000.0);
}

long gameTimeRemaining() {
  if (victory && victoryLockTime != -1) return victoryLockTime;
  if (gameDuration == 0) return 0;
  unsigned long elapsedTime = currentTime - gameStartTime;
  long res = (long)gameDuration - (long)elapsedTime;
  return (res > 0) ? res : 0;
}

void updateGame() {
  if (currentScreen == 4) {
    unsigned long elapsedTime = currentTime - gameStartTime;
    long timeRemaining = gameTimeRemaining();

    if (timeRemaining <= 0) {
      if (!victory && !explosionPlayed) {
        meuDFPlayer.playFolder(2, 3);
        explosionPlayed = true;
      }
    } else {
      if (elapsedTime >= nextBeepMs && !victory) {
        redLedBlinking = true;
        blinkLedStartTime = currentTime;
        nextBeepMs = calculateNextBeep(nextBeepMs, gameDuration);
      }
      if (!victory && !explosionPlayed) {
        if (insideModule) {
          updateActiveModule();
          modVal1_Arr[currentModule] = modVal1;
          modVal2_Arr[currentModule] = modVal2;
          modProgress_Arr[currentModule] = modProgress;
          modTimer_Arr[currentModule] = modTimer;
        } else {

          
          selectedHubModule = map(rawReadingPot1, 0, 1022, 0, 4);
          if(selectedHubModule >= 4) selectedHubModule = 3;
          if (clickB4) {
             currentModule = selectedHubModule;
             insideModule = true;
             moduleEntryProtected = true; // Protege contra B4 residual
             moduleEntryTime = currentTime;
             modVal1 = modVal1_Arr[currentModule];
             modVal2 = modVal2_Arr[currentModule];
             modProgress = modProgress_Arr[currentModule];
             modTimer = modTimer_Arr[currentModule];
          }
        }
      }
    }
  } else if (currentScreen == 8 && testSubScreen == 1) {
    long timeRemaining = gameTimeRemaining();
    if (timeRemaining <= 0 || bombLives <= 0) {
      if (!explosionPlayed) {
        meuDFPlayer.playFolder(2, 3); // Som de explosão
        explosionPlayed = true;
        testEndTime = currentTime;
      }
    } else if (!solvedModules[0]) {
      currentModule = 0;
      modVal1 = modVal1_Arr[0];
      modVal2 = modVal2_Arr[0];
      modProgress = modProgress_Arr[0];
      modTimer = modTimer_Arr[0];
      
      updateActiveModule();
      
      if (solvedModules[0]) {
        testEndTime = currentTime;
      }
      
      modVal1_Arr[0] = modVal1;
      modVal2_Arr[0] = modVal2;
      modProgress_Arr[0] = modProgress;
      modTimer_Arr[0] = modTimer;
    }
  }
}
