void drawScreenModuleTest() {
  int offset = 0;

    // ----------------------------------------------------
    // TELA 8: TESTE INDIVIDUAL DE MÓDULOS
    // ----------------------------------------------------
    const char* modNames[] = {"Fios Simples", "Radar X/Y", "RFID Agente", "Radio MHz", "Fio Relogio", "Protocolo", "Estabilizador", "Simbolos", "Equacao Fio", "Reacao", "Pressao Longa", "RFID Impostor", "Relogio Analog"};
    int numModules = 13;
    
    if (testSubScreen == 0) {
      // --- LISTA DE MÓDULOS ---
      u8g2.setFont(u8g2_font_ncenB08_tr);
      int wT = u8g2.getStrWidth("TESTE DE MODULOS");
      u8g2.drawStr((128 - wT) / 2, 10, "TESTE DE MODULOS");
      u8g2.drawLine(0, 13, 128, 13);
      
      int sel = map(rawReadingPot1, 0, 1022, 0, numModules);
      if (sel >= numModules) sel = numModules - 1;
      
      static int modWindow = 0;
      int maxVis = 4;
      if (sel < modWindow) modWindow = sel;
      else if (sel >= modWindow + maxVis) modWindow = sel - maxVis + 1;
      
      // Scrollbar
      u8g2.drawFrame(125, 16, 3, 44);
      int sH = 44 * maxVis / numModules;
      int sRange = numModules - maxVis;
      int sY = 16 + (sRange > 0 ? ((44 - sH) * modWindow / sRange) : 0);
      u8g2.drawBox(125, sY, 3, sH);
      
      u8g2.setFont(u8g2_font_5x7_tr);
      for (int i = 0; i < maxVis; i++) {
        int idx = modWindow + i;
        if (idx >= numModules) break;
        int yM = 25 + (i * 10);
        if (sel == idx) u8g2.drawStr(12, yM, ">");
        u8g2.setCursor(24, yM);
        u8g2.print(modNames[idx]);
      }
      
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Voltar");
      int wF = u8g2.getStrWidth("B4:Testar");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Testar");
      
      if (clickB4) {
        // Iniciar test do módulo selected
        drawnModules[0] = sel;
        currentModule = 0;
        for(int i=0; i<4; i++) solvedModules[i] = false;
        bombSerial = random(100, 999);
        bombLives = 3;
        victory = false;
        explosionPlayed = false;
        gameStartTime = millis();
        gameDuration = 300000UL; // 5 min stop test
        for(int i=0; i<3; i++) prevCutWires[i] = cutWires[i];
        prepareModule();
        modVal1_Arr[0] = modVal1;
        modVal2_Arr[0] = modVal2;
        modProgress_Arr[0] = modProgress;
        modTimer_Arr[0] = modTimer;
        moduleEntryProtected = true;
        moduleEntryTime = millis();
        testSubScreen = 1;
        delay(200);
      }
      
      if (stateB1 && stateB2) { currentScreen = 0; delay(300); }
      
    } else if (testSubScreen == 1) {
      // --- DENTRO DO MÓDULO DE TESTE ---
      long timeRemaining = gameTimeRemaining();
      int minutes = timeRemaining / 60000;
      int seconds = (timeRemaining % 60000) / 1000;
      char timerStr[6];
      sprintf(timerStr, "%02d:%02d", minutes, seconds);
      
      // Cabeçalho: Timer + Vidas + Serial
      u8g2.setFont(u8g2_font_ncenB08_tr);
      u8g2.drawStr(2, 10, timerStr);
      
      int startX = 64 - (bombLives * 8) / 2;
      for (int i = 0; i < bombLives; i++) {
        int xH = startX + (i * 8); int yH = 4;
        u8g2.drawPixel(xH+1, yH); u8g2.drawPixel(xH+3, yH);
        u8g2.drawHLine(xH, yH+1, 5); u8g2.drawHLine(xH, yH+2, 5);
        u8g2.drawHLine(xH+1, yH+3, 3); u8g2.drawPixel(xH+2, yH+4);
      }
      
      u8g2.setCursor(128 - 35, 10);
      u8g2.print("#"); u8g2.print(bombSerial);
      u8g2.drawLine(offset, 13, 128, 13);
      
      if (solvedModules[0]) {
        // Módulo solved com sucesso
        u8g2.setFont(u8g2_font_ncenB08_tr);
        int wM = u8g2.getStrWidth("MODULO OK!");
        u8g2.drawStr((128 - wM) / 2, 35, "MODULO OK!");
        u8g2.setFont(u8g2_font_5x7_tr);
        int wN = u8g2.getStrWidth(modNames[drawnModules[0]]);
        u8g2.drawStr((128 - wN) / 2, 50, modNames[drawnModules[0]]);
        u8g2.setFont(u8g2_font_4x6_tr);
        u8g2.drawStr(0, 62, "B1+B2:Voltar");
        int wF = u8g2.getStrWidth("B4:Repetir");
        u8g2.drawStr(128 - wF - 2, 62, "B4:Repetir");
        if (clickB4 && (millis() - testEndTime > 1000)) {
          solvedModules[0] = false;
          bombLives = 3;
          gameStartTime = millis();
          gameDuration = 300000UL;
          for(int i=0; i<3; i++) prevCutWires[i] = cutWires[i];
          prepareModule();
          modVal1_Arr[0] = modVal1; modVal2_Arr[0] = modVal2;
          modProgress_Arr[0] = modProgress; modTimer_Arr[0] = modTimer;
          moduleEntryProtected = true;
          moduleEntryTime = millis();
        }
      } else if (bombLives <= 0) {
        // Falhou - sem lives
        u8g2.setFont(u8g2_font_ncenB08_tr);
        int wM = u8g2.getStrWidth("BOOM!");
        u8g2.drawStr((128 - wM) / 2, 35, "BOOM!");
        u8g2.setFont(u8g2_font_5x7_tr);
        int wN = u8g2.getStrWidth(modNames[drawnModules[0]]);
        u8g2.drawStr((128 - wN) / 2, 50, modNames[drawnModules[0]]);
        u8g2.setFont(u8g2_font_4x6_tr);
        u8g2.drawStr(0, 62, "B1+B2:Voltar");
        int wF = u8g2.getStrWidth("B4:Repetir");
        u8g2.drawStr(128 - wF - 2, 62, "B4:Repetir");
        if (clickB4 && (millis() - testEndTime > 1000)) {
          solvedModules[0] = false;
          bombLives = 3;
          gameDuration = 300000UL;
          gameStartTime = millis();
          for(int i=0; i<3; i++) prevCutWires[i] = cutWires[i];
          prepareModule();
          modVal1_Arr[0] = modVal1; modVal2_Arr[0] = modVal2;
          modProgress_Arr[0] = modProgress; modTimer_Arr[0] = modTimer;
          moduleEntryProtected = true;
          moduleEntryTime = millis();
        }
      } else {
        // Módulo ativo - desenhar e processar
        drawActiveModule();
        u8g2.setFont(u8g2_font_5x7_tr);
        u8g2.setFont(u8g2_font_4x6_tr);
        u8g2.drawStr(offset, 62, "B1+B2:Voltar");
        
        // Nome do módulo no canto direito com font compacta 4x6 stop evitar sobreposição
        u8g2.setFont(u8g2_font_4x6_tr);
        const char* nameStr = modNames[drawnModules[0]];
        int wName = u8g2.getStrWidth(nameStr);
        u8g2.drawStr(128 - wName - 2, 62, nameStr);
      }
      
      if (stateB1 && stateB2) {
        testSubScreen = 0;
        delay(300);
      }
    }
  
}
