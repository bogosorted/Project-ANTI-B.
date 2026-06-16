void startBomb() {
  randomSeed(millis() + analogRead(A0));
  
  // Apaga LEDs Verdes
  digitalWrite(pinGreenLed1, LOW);
  digitalWrite(pinGreenLed2, LOW);
  digitalWrite(pinGreenLed3, LOW);
  digitalWrite(pinGreenLed4, LOW);
  
  // Módulos de wire: 0 (Fios Simples), 4 (Fio Temporizado), 8 (Fio Lógico)
  // Módulos de RFID: 2 (RFID Requerido), 11 (Impostor)
  // Outros: 1,3,5,6,7,9,10,12
  int wireModules[] = {0, 4, 8};
  int rfidModules[] = {2, 11};
  int otherModules[] = {1, 3, 5, 6, 7, 9, 10, 12};
  int numOthers = 8;
  
  // 1) Sorteia exatamente 1 módulo de wire
  drawnModules[0] = wireModules[random(0, 3)];
  // 2) Sorteia exatamente 1 módulo de RFID
  drawnModules[1] = rfidModules[random(0, 2)];
  
  // 3) Sorteia 2 módulos dos "outros" (sem repetir)
  int drawnOthers = 0;
  while(drawnOthers < 2) {
    int r = otherModules[random(0, numOthers)];
    bool alreadyHas = false;
    for(int i=0; i < 2 + drawnOthers; i++) {
      if(drawnModules[i] == r) alreadyHas = true;
    }
    if(!alreadyHas) {
      drawnModules[2 + drawnOthers] = r;
      drawnOthers++;
    }
  }
  
  // 4) Embaralha as 4 posições stop ficar aleatório
  for(int i=3; i>0; i--) {
    int j = random(0, i+1);
    int temp = drawnModules[i];
    drawnModules[i] = drawnModules[j];
    drawnModules[j] = temp;
  }
  
  for(int i=0; i<3; i++) prevCutWires[i] = cutWires[i];
  
  bombSerial = random(100, 999);
  for(int i=0; i<4; i++) solvedModules[i] = false;
  
  for(int i=0; i<4; i++) {
    currentModule = i;
    prepareModule();
    modVal1_Arr[i] = modVal1;
    modVal2_Arr[i] = modVal2;
    modProgress_Arr[i] = modProgress;
    modTimer_Arr[i] = modTimer;
  }
  
  insideModule = false;
  currentModule = 0;
  bombLives = 3;
  moduleEntryProtected = true; // Protege contra B4 residual
}

void prepareModule() {
  int type = drawnModules[currentModule];
  modVal1 = 0; modVal2 = 0; modProgress = 0; modTimer = 0;
  
  if(type == 0) { } // Fios Simples (usa bombSerial)
  else if(type == 1) { modVal1 = random(10, 90); modVal2 = random(10, 90); } // Radar
  else if(type == 2) { } // RFID Requerido
  else if(type == 3) { modVal1 = random(88, 108); modVal2 = random(0, 3); } // Radio (modVal2 = zona secreta)
  else if(type == 4) modVal1 = random(0, 2); // Fio Temporizado
  else if(type == 5) { modProgress = 0; modVal1 = random(0, 5); } // Senha Botoes
  else if(type == 6) modTimer = 0; // Pressao
  else if(type == 7) { 
    for(int i=0; i<4; i++) {
      bool isDuplicate;
      do {
        isDuplicate = false;
        drawnSymbols[i] = random(0, 16);
        for(int j=0; j<i; j++) if(drawnSymbols[j] == drawnSymbols[i]) isDuplicate = true;
      } while(isDuplicate);
    }
  }
  else if(type == 8) { modVal1 = random(1, 10); modVal2 = random(1, 10); modProgress = random(0, 3); } // Matematica (Progresso guarda operation)
  else if(type == 9) { modTimer = currentTime; modVal1 = random(0, 2); } // Reflexo (0=lento, 1=fast)
  else if(type == 10) modProgress = 0; // Pressao 2
  else if(type == 11) { } // Impostor
  else if(type == 12) { modVal1 = 0; modVal2 = 0; } // Relogio Analógico
}

void moduleSolved() {
  solvedModules[currentModule] = true;
  insideModule = false;
  
  bool hasWon = true;
  for(int i=0; i<4; i++) if(!solvedModules[i]) hasWon = false;
  if(hasWon) {
    victory = true;
    victoryLockTime = gameTimeRemaining();
    meuDFPlayer.playFolder(2, 4); // Som de vitória
    
    unsigned long usedTime = gameDuration - victoryLockTime;
    newRecord = false;
    recordPosition = -1;
    
    for(int i=0; i<10; i++) {
      if (usedTime < top10[i].elapsedTime) {
        newRecord = true;
        recordPosition = i;
        for(int j=9; j>i; j--) {
          top10[j] = top10[j-1];
        }
        top10[i].elapsedTime = usedTime;
        strcpy(top10[i].name, "----");
        // Salvaremos na EEPROM apenas DEPOIS que o player inserir as letters na Tela 10
        break;
      }
    }
    
    totalTeams++;
    EEPROM.write(addrTotalTeams, totalTeams);
    
    meuDFPlayer.playFolder(2, 4); // Som de victory
  }
}

void penalty() {
  if (millis() - lastPenaltyTime < 500) return; // Cooldown anti-bounce
  lastPenaltyTime = millis();
  
  bombLives--;
  if (bombLives <= 0) {
    gameDuration = 0; // Força explosão no próximo frame
  }
}

