void drawScreenMenu() {
  int offset = 0;

    playMenuMusic();
    // ----------------------------------------------------
    // TELA 0: MENU PRINCIPAL (COM SCROLL DINÂMICO)
    // ----------------------------------------------------
    u8g2.setFont(u8g2_font_ncenB08_tr); 
    
    selectedOption = map(rawReadingPot1, 0, 1022, 0, 7);
    if (selectedOption >= 7) selectedOption = 6; 

    int wT = u8g2.getStrWidth("Projeto ANTI B.");
    u8g2.drawStr((128 - wT) / 2, 10, "Projeto ANTI B.");
    u8g2.drawLine(0, 13, 128, 13);

    static int menuWindow = 0;
    int maxVisible = 3;

    if (selectedOption < menuWindow) {
      menuWindow = selectedOption;
    } else if (selectedOption >= menuWindow + maxVisible) {
      menuWindow = selectedOption - maxVisible + 1;
    }

    const char* optionNames[] = {"1. JOGAR", "2. TOP 10", "3. CONFIGURAR", "4. CONTROLES", "5. TESTE FIOS", "6. TESTE RFID", "7. TESTE MOD"};
    int startY = 28;
    int spacingY = 15;

    // --- Scrollbar Menu ---
    int numOptions = 7;
    u8g2.drawFrame(125, 20, 3, 40);
    int scrollH = 40 * maxVisible / numOptions; 
    int range = numOptions - maxVisible;
    int scrollY = 20 + (range > 0 ? ((40 - scrollH) * menuWindow / range) : 0);
    u8g2.drawBox(125, scrollY, 3, scrollH);

    for (int i = 0; i < maxVisible; i++) {
      int indexReal = menuWindow + i;
      if (indexReal < numOptions) { 
        if (selectedOption == indexReal) {
          u8g2.drawStr(12, startY + (i * spacingY), ">");
        }
        u8g2.drawStr(12 + 12, startY + (i * spacingY), optionNames[indexReal]);
      }
    }

    if (clickB4) {
      if (selectedOption == 0) {
        currentScreen = 9; // Vai stop a countdown regressiva
        countdownStartTime = millis();
        stopMenuMusic();
      }
      if (selectedOption == 1) currentScreen = 7;  // Ranking (2º)
      if (selectedOption == 2) { currentScreen = 3; configSubScreen = 0; } // Configurar (3º)
      if (selectedOption == 3) currentScreen = 1;  // Controles (4º)
      if (selectedOption == 4) { currentScreen = 2; } // Teste Fios (5º)
      if (selectedOption == 5) currentScreen = 6;  // RFID (6º)
      if (selectedOption == 6) { currentScreen = 8; testSubScreen = 0; } // Teste Modulos (7º)
    }
  
}
