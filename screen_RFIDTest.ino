void drawScreenRFIDTest() {
  int offset = 0;

    u8g2.setFont(u8g2_font_ncenB08_tr); 
    int wT = u8g2.getStrWidth("TESTE DE RFID");
    u8g2.drawStr((128 - wT) / 2, 10, "TESTE DE RFID");
    u8g2.drawLine(offset, 13, 128, 13);
    
    u8g2.setFont(u8g2_font_5x7_tr);
    if (cardPresent) {
      if (identifiedAgentName != "DESCONHECIDO") {
        u8g2.drawStr(offset, 25, "Identificado:");
        u8g2.setFont(u8g2_font_ncenB08_tr);
        u8g2.setCursor(offset, 42);
        u8g2.print(identifiedAgentName);
      } else {
        u8g2.drawStr(offset, 25, "Desconhecido:");
        u8g2.setCursor(offset, 40);
        u8g2.print(rfidID);
      }
    } else {
      u8g2.drawStr(offset, 35, "Aproxime um card...");
    }

    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.setFont(u8g2_font_4x6_tr);
    u8g2.drawStr(offset, 62, "B1+B2:Voltar");

    if (stateB1 && stateB2) {
      currentScreen = 0;
      delay(300);
    }
  
}
