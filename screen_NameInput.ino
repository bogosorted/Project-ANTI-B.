void drawScreenNameInput() {
  int offset = 0;

      static int letterIdx = 0;
      static char tempName[5] = "AAAA";

      int charVal = map(rawReadingPot1, 0, 1022, 0, 26);
      if (charVal >= 26) charVal = 25;
      char c = 'A' + charVal;

      u8g2.setFont(u8g2_font_ncenB08_tr);
      int wT = u8g2.getStrWidth("NOVO RECORDE!");
      u8g2.drawStr((128 - wT)/2, 15, "NOVO RECORDE!");

      u8g2.setFont(u8g2_font_5x7_tr);
      int wI = u8g2.getStrWidth("Insira suas Iniciais:");
      u8g2.drawStr((128 - wI)/2, 28, "Insira suas Iniciais:");

      u8g2.setFont(u8g2_font_ncenB08_tr);
      char dStr[2]; dStr[1] = '\0';
      int startX = 35;
      for (int i = 0; i < 4; i++) {
        if (i == letterIdx) {
          dStr[0] = c;
          u8g2.drawStr(startX + i*15, 50, dStr);
          u8g2.drawLine(startX + i*15, 52, startX + i*15 + 8, 52);
        } else if (i < letterIdx) {
          dStr[0] = tempName[i];
          u8g2.drawStr(startX + i*15, 50, dStr);
        } else {
          dStr[0] = '_';
          u8g2.drawStr(startX + i*15, 50, dStr);
        }
      }

      u8g2.setFont(u8g2_font_4x6_tr);
      int wB4 = u8g2.getStrWidth("B4: Confirma");
      u8g2.drawStr(128 - wB4 - 2, 62, "B4: Confirma");
      if (letterIdx > 0) {
        u8g2.drawStr(2, 62, "B3: Voltar");
      }

      if (clickB3 && letterIdx > 0) {
        letterIdx--;
        tempName[letterIdx] = 'A'; // Optional visual reset
      }

      if (clickB4) {
        tempName[letterIdx] = c;
        letterIdx++;
        if (letterIdx >= 4) {
          tempName[4] = '\0';
          strcpy(top10[recordPosition].name, tempName);
          EEPROM.put(addrTop10, top10);
          
          letterIdx = 0;
          tempName[0] = 'A'; tempName[1] = 'A'; tempName[2] = 'A'; tempName[3] = 'A';
          
          currentScreen = 7;
          isGameActive = false;
          redLedBlinking = false;
          explosionPlayed = false;
          meuDFPlayer.stop(); 
          meuDFPlayer.volume(map(currentVolume, 0, 100, 0, 30));
          delay(300);
        }
      }
  
}
