void drawScreenRanking() {
  int offset = 0;

    playMenuMusic();
    // ----------------------------------------------------
    // TELA 7: RANKING / TOP 10
    // ----------------------------------------------------
    u8g2.setFont(u8g2_font_ncenB08_tr);
    int wTitle = u8g2.getStrWidth("TOP 10 RECORDES");
    u8g2.drawStr(offset + (128 - offset - wTitle) / 2, 10, "TOP 10 RECORDES");
    u8g2.drawLine(offset, 13, 128, 13);
    
    int numRecords = 0;
    for(int i=0; i<10; i++) {
        if(top10[i].name[0] != '\0' && top10[i].elapsedTime != 0xFFFFFFFF) numRecords++;
    }
    
    int maxVisible = 4;
    int scrollOffset = 0;
    if (numRecords > maxVisible) {
        scrollOffset = map(rawReadingPot1, 0, 1022, 0, numRecords - maxVisible + 1);
        if (scrollOffset > numRecords - maxVisible) scrollOffset = numRecords - maxVisible;
    }
    
    int y = 23;
    int exibidos = 0;
    u8g2.setFont(u8g2_font_5x7_tr);
    for(int i = scrollOffset; i < 10 && exibidos < maxVisible; i++) {
       if (top10[i].name[0] != '\0' && top10[i].elapsedTime != 0xFFFFFFFF) {
          u8g2.setCursor(16, y); 
          u8g2.print(i+1); u8g2.print(". "); u8g2.print(top10[i].name);
          u8g2.setCursor(84, y); 
          int min = top10[i].elapsedTime / 60000;
          int seg = (top10[i].elapsedTime % 60000) / 1000;
          char tStr[6]; sprintf(tStr, "%02d:%02d", min, seg);
          u8g2.print(tStr);
          y += 9;
          exibidos++;
       }
    }
    
    // --- Scrollbar Ranking ---
    if (numRecords > maxVisible) {
      u8g2.drawFrame(125, 16, 3, 37);
      int sH = 37 * maxVisible / numRecords;
      if (sH < 6) sH = 6; // Tamanho mínimo do slider
      int sRange = numRecords - maxVisible;
      int sY = 16 + (sRange > 0 ? ((37 - sH) * scrollOffset / sRange) : 0);
      u8g2.drawBox(125, sY, 3, sH);
    }
    
    if (numRecords == 0) {
        u8g2.drawStr(offset + 10, 30, "Nenhum record!");
    }
    
    // Fundo black embaixo stop limpar sobreposição case tenha
    u8g2.setDrawColor(0);
    u8g2.drawBox(offset, 54, 128 - offset, 10); 
    u8g2.setDrawColor(1);
    
    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.setFont(u8g2_font_4x6_tr);
    u8g2.drawStr(offset, 62, "B1+B2:Voltar");
    if (stateB1 && stateB2) currentScreen = 0;
  
}
