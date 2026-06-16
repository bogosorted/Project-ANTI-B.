void drawScreenHub() {
  int offset = 0;

    // ----------------------------------------------------
    // TELA 4: JOGO ATIVO - A BOMBA
    // ----------------------------------------------------
    long timeRemaining = gameTimeRemaining();

    int minutes = timeRemaining / 60000;
    int seconds = (timeRemaining % 60000) / 1000;
    
    char timerStr[6];
    sprintf(timerStr, "%02d:%02d", minutes, seconds);

    if (explosionPlayed) {
      u8g2.setFont(u8g2_font_logisoso18_tn);
      int textWidth = u8g2.getStrWidth(timerStr);
      u8g2.drawStr(offset + (128 - offset - textWidth) / 2, 20, timerStr);
      u8g2.drawLine(offset, 23, 128, 23);
      u8g2.setFont(u8g2_font_ncenB08_tr);
      int wExp = u8g2.getStrWidth("EXPLODIU!");
      u8g2.drawStr(offset + (128 - offset - wExp) / 2, 42, "EXPLODIU!");
      u8g2.setFont(u8g2_font_5x7_tr); 
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Sair");
      int wF = u8g2.getStrWidth("B4:Conf");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Conf");
      
      if (clickB4) {
         currentScreen = 7;
         isGameActive = false;
         redLedBlinking = false;
         explosionPlayed = false;
         meuDFPlayer.stop(); 
         meuDFPlayer.volume(map(currentVolume, 0, 100, 0, 30));
         delay(300);
      }
    } else if (victory) {
      u8g2.setFont(u8g2_font_logisoso18_tn);
      int textWidth = u8g2.getStrWidth(timerStr);
      u8g2.drawStr(offset + (128 - offset - textWidth) / 2, 20, timerStr);
      u8g2.drawLine(offset, 23, 128, 23);
      u8g2.setFont(u8g2_font_ncenB08_tr);
      if (newRecord) {
         char recStr[24];
         if (recordPosition == 0) {
             sprintf(recStr, "NOVO RECORDE!");
         } else {
             sprintf(recStr, "ENTROU NO TOP 10!");
         }
         int wRec = u8g2.getStrWidth(recStr);
         u8g2.drawStr((128 - wRec) / 2, 35, recStr);
         
         char teamStr[20]; sprintf(teamStr, "Dupla %d", totalTeams);
         int wEq = u8g2.getStrWidth(teamStr);
         u8g2.drawStr(offset + (128 - offset - wEq) / 2, 47, teamStr);
      } else {
         int wDes = u8g2.getStrWidth("DESARMADA!");
         u8g2.drawStr(offset + (128 - offset - wDes) / 2, 42, "DESARMADA!");
      }
      u8g2.setFont(u8g2_font_5x7_tr); 
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Sair");
      int wF = u8g2.getStrWidth("B4:Conf");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Conf");
      
      if (clickB4) {
         if (newRecord) {
            currentScreen = 10;
         } else {
            currentScreen = 7;
            isGameActive = false;
            redLedBlinking = false;
            explosionPlayed = false;
            meuDFPlayer.stop(); 
            meuDFPlayer.volume(map(currentVolume, 0, 100, 0, 30));
            delay(300);
         }
      }
    } else {
      // Cabecalho Compacto (Timer Esq + Serial Dir)
      u8g2.setFont(u8g2_font_ncenB08_tr);
      u8g2.drawStr(2, 10, timerStr);
      
      // Coracoes de vida no center da screen
      int startX = 64 - (bombLives * 8) / 2;
      for (int i = 0; i < bombLives; i++) {
        int xH = startX + (i * 8);
        int yH = 4;
        u8g2.drawPixel(xH+1, yH); u8g2.drawPixel(xH+3, yH);
        u8g2.drawHLine(xH, yH+1, 5);
        u8g2.drawHLine(xH, yH+2, 5);
        u8g2.drawHLine(xH+1, yH+3, 3);
        u8g2.drawPixel(xH+2, yH+4);
      }

      u8g2.setCursor(128 - 35, 10);
      u8g2.print("#"); u8g2.print(bombSerial);
      u8g2.drawLine(offset, 13, 128, 13);
      
      if (!insideModule) {
        // Modo HUB
        u8g2.setFont(u8g2_font_5x7_tr);
         for(int i=0; i<4; i++) {
            int yMod = 24 + (i * 9);
            int startX = 25;
            if (selectedHubModule == i) u8g2.drawStr(startX, yMod, ">");
            u8g2.setCursor(startX + 12, yMod);
            u8g2.print("Modulo "); u8g2.print(i + 1);
            if (solvedModules[i]) {
               u8g2.drawDisc(startX + 68, yMod - 3, 3); // Círculo preenchido
            } else {
               u8g2.drawCircle(startX + 68, yMod - 3, 3); // Círculo vazio
            }
         }
        u8g2.setFont(u8g2_font_4x6_tr);
        u8g2.drawStr(0, 62, "B1+B2:Sair");
        char teamStr[12]; sprintf(teamStr, "Dupla %d", totalTeams + 1);
        int wDup = u8g2.getStrWidth(teamStr);
        u8g2.drawStr(128 - wDup - 2, 62, teamStr);
      } else {
        // Inside Module
        drawActiveModule();
        u8g2.setFont(u8g2_font_5x7_tr); 
        u8g2.setFont(u8g2_font_4x6_tr);
        u8g2.drawStr(offset, 62, "B1+B2:Volt");
        char teamStr[12]; sprintf(teamStr, "Dupla %d", totalTeams + 1);
        int wDup = u8g2.getStrWidth(teamStr);
        u8g2.drawStr(128 - wDup - 2, 62, teamStr);
      }
    }

    if (stateB1 && stateB2) {
      if (insideModule && !victory && !explosionPlayed) {
         insideModule = false;
         delay(300);
      } else {
         currentScreen = 0;
         isGameActive = false;
         redLedBlinking = false;
         explosionPlayed = false;
         meuDFPlayer.volume(map(currentVolume, 0, 100, 0, 30));
         delay(300);
      }
    }
  
}
