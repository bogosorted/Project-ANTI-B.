void drawScreenCountdown() {
  int offset = 0;

    unsigned long elapsedTime = millis() - countdownStartTime;
    int countdown = 3 - (elapsedTime / 1000);
    
    if (countdown > 0) {
      // Moldura de 3 pixels de thickness nas borders
      u8g2.drawBox(0, 0, 128, 3);
      u8g2.drawBox(0, 61, 128, 3);
      u8g2.drawBox(0, 0, 3, 64);
      u8g2.drawBox(125, 0, 3, 64);

      u8g2.setFont(u8g2_font_logisoso42_tn);
      char numStr[10];
      sprintf(numStr, "%d", countdown);
      int w = u8g2.getStrWidth(numStr);
      u8g2.drawStr((128 - w)/2, 55, numStr);
    } else {
      currentScreen = 4; 
      isGameActive = true;
      explosionPlayed = false;
      redLedBlinking = false;
      victory = false;
      gameStartTime = millis();
      nextBeepMs = 0;
      gameDuration = (durationOption == 0) ? 180000UL : 300000UL;
      meuDFPlayer.volume(map(currentVolume, 0, 100, 0, 30));
      meuDFPlayer.playFolder(2, durationOption + 1);
      startBomb();
    }
  
}
