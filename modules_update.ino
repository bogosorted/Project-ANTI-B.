void updateActiveModule() {
  if (solvedModules[currentModule]) return;
  
  // Proteção: ignora inputs nos primeiros 300ms após entrar no módulo
  // Evita que clicks residuals de botões ou bounces (bounce) do B4 causem inputs mistakes
  if (currentTime - moduleEntryTime < 300) {
    clickB1 = false;
    clickB2 = false;
    clickB3 = false;
    clickB4 = false;
    return;
  }
  
  // Filtro de Acorde stop B1 + B2:
  // Evita que apertar B1+B2 stop sair registre click em B1 ou B2 individualmente
  static int pendingButton = 0;
  static unsigned long pendingTime = 0;
  
  if (stateB1 && stateB2) {
    pendingButton = 0;
    clickB1 = false;
    clickB2 = false;
    clickB3 = false;
    clickB4 = false;
  }
  
  if (clickB1) { pendingButton = 1; pendingTime = currentTime; clickB1 = false; }
  if (clickB2) { pendingButton = 2; pendingTime = currentTime; clickB2 = false; }
  
  if (pendingButton != 0 && (currentTime - pendingTime >= 100)) {
    if (pendingButton == 1) clickB1 = true;
    if (pendingButton == 2) clickB2 = true;
    pendingButton = 0;
  }
  
  int type = drawnModules[currentModule];
  int cut = checkCutWire();
  
  if (type == 0) {
    if (cut != -1) {
      int correctWire = 1;
      if (bombLives == 3 && bombSerial % 2 == 0) correctWire = 1; // Fio 2 (Meio)
      else if (bombLives == 3 && bombSerial % 2 != 0) correctWire = 2; // Fio 3 (Ultimo)
      else if (bombLives == 2) correctWire = 0; // Fio 1 (Primeiro)
      else correctWire = 1; // Fio 2 (Meio)
      
      if (cut == correctWire) moduleSolved(); 
      else penalty();
    }
  } else if (type == 1) {
    int x = valPot1 * 100; int y = valPot2 * 100;
    if (clickB4) {
      int minLeft = gameTimeRemaining() / 60000;
      int targetX = 50, targetY = 50;
      if (minLeft >= 4) { targetX = 20; targetY = 80; }
      else if (minLeft == 3) { targetX = 80; targetY = 20; }
      else if (minLeft == 2) { targetX = 10; targetY = 90; }
      else if (minLeft == 1) { targetX = 50; targetY = 50; }
      else { targetX = 90; targetY = 10; }
      
      if (abs(x - targetX) <= 8 && abs(y - targetY) <= 8) moduleSolved();
      else penalty();
    }
  } else if (type == 2) {
    if (cardPresent) {
      String req = "";
      if (bombLives == 3) req = "AGENTE 2";
      else if (bombLives == 2) req = "AGENTE 1";
      else req = "AGENTE 3";
      
      if (identifiedAgentName == req) moduleSolved();
      else penalty();
      cardPresent = false;
    }
  } else if (type == 3) {
    int freq = 88 + (valPot1 * 20);
    // Operador diz a zona secreta, player ajusta e confirma
    // Zona 0 = freq exact, Zona 1 = freq+3, Zona 2 = freq-3
    int realTarget = modVal1;
    if (modVal2 == 1) realTarget = modVal1 + 3;
    else if (modVal2 == 2) realTarget = modVal1 - 3;
    if (realTarget > 108) realTarget = 108;
    if (realTarget < 88) realTarget = 88;
    if (clickB4) {
      if (freq == realTarget) moduleSolved();
      else penalty();
    }
  } else if (type == 4) {
    if (cut == 1) { // 1 = Verde
      int tensSec = (gameTimeRemaining() / 10000) % 6;
      if (tensSec % 2 == modVal1) moduleSolved();
      else penalty();
    } else if (cut != -1) penalty();
  } else if (type == 5) {
    int codes[5][5] = { {1,3,2,4,1}, {4,4,1,2,3}, {2,1,2,3,4}, {3,3,4,1,2}, {1,2,3,4,4} };
    int pressed = 0;
    if (clickB1) pressed = 1; else if (clickB2) pressed = 2; else if (clickB3) pressed = 3; else if (clickB4) pressed = 4;
    
    if (pressed != 0) {
      modTimer = currentTime;
      modVal2 = pressed;
    }
    
    if (modVal2 != 0 && (currentTime - modTimer > 150)) {
      if (modVal2 == codes[modVal1][modProgress]) {
        modProgress++;
        if (modProgress >= 5) moduleSolved();
      } else { 
        modProgress = 0; 
        penalty(); 
      }
      modVal2 = 0;
    }
  } else if (type == 6) {
    int p = valPot2 * 100;
    bool dentro = false;
    if (bombSerial % 2 == 0 && p >= 20 && p <= 30) dentro = true;
    else if (bombSerial % 2 != 0 && p >= 70 && p <= 80) dentro = true;
    
    if (dentro) {
      if (modTimer == 0) modTimer = currentTime;
      if (currentTime - modTimer >= 3000) moduleSolved();
    } else modTimer = 0;
  } else if (type == 7) {
    // Selecao por potentiometer - indica qual symbol esta selected
    int selection = map(rawReadingPot1, 0, 1022, 0, 4);
    if (selection >= 4) selection = 3;
    
    if (clickB4) {
      bool invertLogic = false;
      for(int i=0; i<4; i++) if (drawnSymbols[i] == 15) invertLogic = true; // Index 15 is ω
      
      int symbolHierarchy[16] = {1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 13, 14, 15, 16, 8}; // ω is index 15, mapped to score 8
      int bestIndex = 0;
      int bestScore = invertLogic ? 0 : 99; 
      for(int i=0; i<4; i++) {
         int score = symbolHierarchy[drawnSymbols[i]];
         if (!invertLogic && score < bestScore) { bestScore = score; bestIndex = i; }
         if (invertLogic && score > bestScore) { bestScore = score; bestIndex = i; }
      }
      if (selection == bestIndex) moduleSolved();
      else penalty();
    }
  } else if (type == 8) {
    if (cut != -1) {
      int result = 0;
      if (modProgress == 0) result = modVal1 + modVal2;
      else if (modProgress == 1) result = modVal1 - modVal2;
      else if (modProgress == 2) result = modVal1 * modVal2;
      
      int correctWire = -1;
      if (result > 15) correctWire = 2; // Amarelo
      else if (result >= 10 && result <= 15) correctWire = 1; // Verde
      else correctWire = 0; // Vermelho
      
      if (cut == correctWire) moduleSolved();
      else penalty();
    }
  } else if (type == 9) {
    int intervalo = modVal1 == 0 ? 1500 : 500;
    bool aceso = ((currentTime - modTimer) % (intervalo * 2)) < intervalo;
    
    int pressed = 0;
    if (clickB1) pressed = 1; else if (clickB2) pressed = 2; else if (clickB3) pressed = 3; else if (clickB4) pressed = 4;
    if (pressed != 0) {
      if (modVal1 == 0 && pressed == 1 && aceso) moduleSolved();
      else if (modVal1 == 1 && pressed == 4 && !aceso) moduleSolved();
      else penalty();
    }
  } else if (type == 10) {
    int correctButton = bombLives < 3 ? 1 : 3;
    int correctTime = bombLives < 3 ? 4000 : 5000;
    
    bool holding = false;
    if (correctButton == 1) holding = stateB1;
    else if (correctButton == 3) holding = stateB3;
    
    if (holding) {
      if (modTimer == 0) modTimer = currentTime;
      modProgress = currentTime - modTimer;
      if (modProgress >= correctTime) moduleSolved();
    } else {
      if (modTimer != 0 && modProgress > 100 && modProgress < correctTime) penalty();
      modTimer = 0; modProgress = 0;
    }
  } else if (type == 11) {
    if (cardPresent) {
      if (identifiedAgentName != "AGENTE 1" && identifiedAgentName != "AGENTE 2" && identifiedAgentName != "AGENTE 3") {
         moduleSolved();
      } else penalty();
      cardPresent = false;
    }
  } else if (type == 12) {
    int h = map(rawReadingPot1, 0, 1022, 1, 12);
    if(h>12) h=12;
    int m = map(rawReadingPot2, 0, 1022, 0, 59);
    if(m>59) m=59;
    
    int targetH = bombSerial % 2 == 0 ? 4 : 9;
    int targetM = bombSerial % 2 == 0 ? 30 : 15;
    
    if (clickB4) {
      if (h == targetH && abs(m - targetM) <= 2) moduleSolved();
      else penalty();
      clickB4 = false; // Consome o click stop não acionar a screen de BOOM instantaneamente!
    }
  }
}