void drawScreenControls() {
  int offset = 0;

  u8g2.setFont(u8g2_font_ncenB08_tr); 
  int wT = u8g2.getStrWidth("CONTROLES");
  u8g2.drawStr((128 - wT) / 2, 9, "CONTROLES");
  u8g2.setFont(u8g2_font_4x6_tr); 
  int wA = u8g2.getStrWidth("Aperte botoes para testar");
  u8g2.drawStr((128 - wA) / 2, 16, "Aperte botoes para testar");
  
  u8g2.setFont(u8g2_font_5x7_tr); 
  float displayPot1 = ((int)(valPot1 * 10)) / 10.0;
  float displayPot2 = ((int)(valPot2 * 10)) / 10.0;
  u8g2.setCursor(18, 28); u8g2.print("E:"); u8g2.print(displayPot1, 2);
  u8g2.setCursor(80, 28); u8g2.print("D:"); u8g2.print(displayPot2, 2);

  int xPositions[4] = {27, 47, 67, 87};
  bool states[4] = {stateB1, stateB2, stateB3, stateB4};
  int yLeds = 32; int yButtons = 37; 

  for (int i = 0; i < 4; i++) {
    if (states[i]) u8g2.drawDisc(xPositions[i] + 7, yLeds, 3); 
    else u8g2.drawCircle(xPositions[i] + 7, yLeds, 3); 
    if (states[i]) u8g2.drawBox(xPositions[i], yButtons, 14, 10);
    else u8g2.drawFrame(xPositions[i], yButtons, 14, 10);
  }

  int yRedLed = 52;
  u8g2.setFont(u8g2_font_4x6_tr);
  int wL = u8g2.getStrWidth("Aperte btn 3/4: LED");
  int startLedX = (128 - (10 + wL)) / 2;
  if (redLedState) u8g2.drawDisc(startLedX + 3, yRedLed, 3); 
  else u8g2.drawCircle(startLedX + 3, yRedLed, 3); 
  u8g2.drawStr(startLedX + 10, yRedLed + 2, "Aperte btn 3/4: LED");
  u8g2.drawStr(offset, 62, "B1+B2:Voltar");

  if (stateB1 && stateB2) {
    currentScreen = 0;
    delay(300);
  }
}
