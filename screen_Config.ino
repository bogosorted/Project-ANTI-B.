void drawScreenConfig() {
  int offset = 0;

    // ----------------------------------------------------
    // TELA 3: CONFIGURAÇÕES (COM SCROLL)
    // ----------------------------------------------------
    if (configSubScreen == 0) {
      char* configOptions[] = {"Contraste", "Volume Jogo", "Vol. Menu", "Tempo", "Limpar Ranking", "Voltar"};
      int numConfigOptions = 6;
      int configOption = map(rawReadingPot1, 0, 1022, 0, numConfigOptions);
      if (configOption >= numConfigOptions) configOption = numConfigOptions - 1; 

      u8g2.setFont(u8g2_font_ncenB08_tr); 
      int wT = u8g2.getStrWidth("CONFIGURACOES");
      u8g2.drawStr((128 - wT) / 2, 10, "CONFIGURACOES");
      u8g2.drawLine(0, 13, 128, 13);
      u8g2.setFont(u8g2_font_5x7_tr); 

      static int configWindow = 0;
      int maxVisibleConfig = 3;

      if (configOption < configWindow) {
        configWindow = configOption;
      } else if (configOption >= configWindow + maxVisibleConfig) {
        configWindow = configOption - maxVisibleConfig + 1;
      }

      int startYCfg = 24;
      int spacingCfg = 10;

      for (int i = 0; i < maxVisibleConfig; i++) {
        int idx = configWindow + i;
        if (idx >= numConfigOptions) break;

        u8g2.setCursor(10, startYCfg + (i * spacingCfg));
        if (configOption == idx) u8g2.print("> ");
        else u8g2.print("  ");

        u8g2.print(configOptions[idx]);
      }

      // Scrollbar Config
      u8g2.drawFrame(125, 18, 3, 34);
      int sH = 34 * maxVisibleConfig / numConfigOptions;
      int sRange = numConfigOptions - maxVisibleConfig;
      int sY = 18 + (sRange > 0 ? ((34 - sH) * configWindow / sRange) : 0);
      u8g2.drawBox(125, sY, 3, sH);

      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Voltar");
      int wF = u8g2.getStrWidth("B4:Conf");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Conf");

      if (clickB4) {
        if (configOption == 0) configSubScreen = 1; 
        else if (configOption == 1) configSubScreen = 2;
        else if (configOption == 2) configSubScreen = 5;
        else if (configOption == 3) configSubScreen = 3;
        else if (configOption == 4) configSubScreen = 4;
        else { 
          contrastLevel = EEPROM.read(addrContrast);
          if (contrastLevel < 160 || contrastLevel > 210) contrastLevel = 200;
          analogWrite(pinLcdContrast, contrastLevel);
          currentVolume = EEPROM.read(addrVolume);
          if (currentVolume > 100) currentVolume = 50;
          menuVolume = EEPROM.read(addrMenuVolume);
          if (menuVolume > 100) menuVolume = 50;
          meuDFPlayer.volume(map(menuVolume, 0, 100, 0, 30)); // volta a tocar a music do menu no volume correto
          lastVolume = currentVolume;
          durationOption = EEPROM.read(addrDuration);
          if (durationOption > 1) durationOption = 0;
          gameDuration = (durationOption == 0) ? 180000UL : 300000UL;
          currentScreen = 0;
        }
      }

      if (stateB1 && stateB2) {
        contrastLevel = EEPROM.read(addrContrast);
        if (contrastLevel < 160 || contrastLevel > 210) contrastLevel = 200;
        analogWrite(pinLcdContrast, contrastLevel);
        currentVolume = EEPROM.read(addrVolume);
        if (currentVolume > 100) currentVolume = 50;
        menuVolume = EEPROM.read(addrMenuVolume);
        if (menuVolume > 100) menuVolume = 50;
        meuDFPlayer.volume(map(menuVolume, 0, 100, 0, 30));
        lastVolume = currentVolume;
        durationOption = EEPROM.read(addrDuration);
        if (durationOption > 1) durationOption = 0;
        gameDuration = (durationOption == 0) ? 180000UL : 300000UL;
        currentScreen = 0;
        delay(300);
      }
    }
    else if (configSubScreen == 1) {
      contrastLevel = map(rawReadingPot1, 0, 1022, 160, 210);
      analogWrite(pinLcdContrast, contrastLevel);
      u8g2.setFont(u8g2_font_ncenB08_tr); 
      int wC = u8g2.getStrWidth("CONTRASTE");
      u8g2.drawStr((128 - wC)/2, 20, "CONTRASTE"); 
      char numC[5]; sprintf(numC, "%d", contrastLevel);
      int wN = u8g2.getStrWidth(numC);
      u8g2.drawStr((128 - wN)/2, 45, numC);
      u8g2.setFont(u8g2_font_5x7_tr);
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Volt");
      int wF = u8g2.getStrWidth("B4:Confirmar");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Confirmar");
      
      if (clickB4) {
        EEPROM.write(addrContrast, contrastLevel);
        configSubScreen = 0;
      }
      if (stateB1 && stateB2) {
        contrastLevel = EEPROM.read(addrContrast);
        if (contrastLevel < 160 || contrastLevel > 210) contrastLevel = 200;
        analogWrite(pinLcdContrast, contrastLevel);
        configSubScreen = 0;
        delay(300);
      }
    }
    else if (configSubScreen == 2) {
      currentVolume = map(rawReadingPot1, 0, 1022, 0, 100);
      if (currentVolume != lastVolume) {
        int volumeRealHardware = map(currentVolume, 0, 100, 0, 30);
        meuDFPlayer.volume(volumeRealHardware);
        lastVolume = currentVolume;
      }
      u8g2.setFont(u8g2_font_ncenB08_tr); 
      int wV = u8g2.getStrWidth("VOL. JOGO");
      u8g2.drawStr((128 - wV)/2, 20, "VOL. JOGO"); 
      char numV[5]; sprintf(numV, "%d", currentVolume);
      int wN = u8g2.getStrWidth(numV);
      u8g2.drawStr((128 - wN)/2, 45, numV);
      u8g2.setFont(u8g2_font_5x7_tr); 
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Volt");
      int wF = u8g2.getStrWidth("B4:Confirmar");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Confirmar");
      
      if (clickB4) {
        EEPROM.write(addrVolume, currentVolume);
        configSubScreen = 0;
      }
      if (stateB1 && stateB2) {
        currentVolume = EEPROM.read(addrVolume);
        if (currentVolume > 100) currentVolume = 50;
        meuDFPlayer.volume(map(menuVolume, 0, 100, 0, 30)); // Volta pra music do menu
        lastVolume = currentVolume;
        configSubScreen = 0;
        delay(300);
      }
    }
    else if (configSubScreen == 5) {
      menuVolume = map(rawReadingPot1, 0, 1022, 0, 100);
      if (menuVolume != lastMenuVolume) {
        meuDFPlayer.volume(map(menuVolume, 0, 100, 0, 30));
        lastMenuVolume = menuVolume;
      }
      
      u8g2.setFont(u8g2_font_ncenB08_tr); 
      int wM = u8g2.getStrWidth("VOL. MENU");
      u8g2.drawStr((128 - wM)/2, 20, "VOL. MENU"); 
      char numM[5]; sprintf(numM, "%d", menuVolume);
      int wN = u8g2.getStrWidth(numM);
      u8g2.drawStr((128 - wN)/2, 45, numM);
      u8g2.setFont(u8g2_font_5x7_tr); 
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Volt");
      int wF = u8g2.getStrWidth("B4:Confirmar");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Confirmar");
      
      if (clickB4) {
        EEPROM.write(addrMenuVolume, menuVolume);
        configSubScreen = 0;
      }
      if (stateB1 && stateB2) {
        menuVolume = EEPROM.read(addrMenuVolume);
        if (menuVolume > 100) menuVolume = 50;
        meuDFPlayer.volume(map(menuVolume, 0, 100, 0, 30));
        lastMenuVolume = menuVolume;
        configSubScreen = 0;
        delay(300);
      }
    }
    else if (configSubScreen == 3) {
      int selectedDurationOption = map(rawReadingPot1, 0, 1022, 0, 2);
      if (selectedDurationOption >= 2) selectedDurationOption = 1;

      u8g2.setFont(u8g2_font_ncenB08_tr); 
      int wT = u8g2.getStrWidth("TEMPO");
      u8g2.drawStr((128 - wT)/2, 20, "TEMPO");
      u8g2.setFont(u8g2_font_5x7_tr);
      int xT = (128 - u8g2.getStrWidth("> 3 Minutos")) / 2;
      u8g2.setCursor(xT, 38);
      u8g2.print(selectedDurationOption == 0 ? "> 3 Minutos" : "  3 Minutos");
      u8g2.setCursor(xT, 50);
      u8g2.print(selectedDurationOption == 1 ? "> 5 Minutos" : "  5 Minutos");
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(0, 62, "B1+B2:Volt");
      int wF = u8g2.getStrWidth("B4:Confirmar");
      u8g2.drawStr(128 - wF - 2, 62, "B4:Confirmar");

      if (clickB4) {
        durationOption = selectedDurationOption;
        gameDuration = (durationOption == 0) ? 180000UL : 300000UL;
        EEPROM.write(addrDuration, durationOption);
        configSubScreen = 0;
      }
      if (stateB1 && stateB2) {
        configSubScreen = 0;
        delay(300);
      }
    }
    else if (configSubScreen == 4) {
      u8g2.setFont(u8g2_font_ncenB08_tr);
      int wL = u8g2.getStrWidth("Limpando Recordes...");
      u8g2.drawStr((128 - wL)/2, 25, "Limpando Recordes...");
      for(int i=0; i<10; i++) {
        top10[i].elapsedTime = 0xFFFFFFFF;
        top10[i].name[0] = '\0';
      }
      totalTeams = 0;
      EEPROM.put(addrTotalTeams, totalTeams);
      EEPROM.put(addrTop10, top10);
      
      int wP = u8g2.getStrWidth("Pronto!");
      u8g2.drawStr((128 - wP)/2, 45, "Pronto!");
      u8g2.setFont(u8g2_font_5x7_tr);
      u8g2.setFont(u8g2_font_4x6_tr);
      u8g2.drawStr(offset, 62, "B1+B2:Volt");
      if (clickB4 || (stateB1 && stateB2)) {
        configSubScreen = 0;
        delay(300);
      }
    }
  
}
