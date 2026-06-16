void drawScreenWireTest() {
  int offset = 0;

    u8g2.setFont(u8g2_font_ncenB08_tr); 
    int wT = u8g2.getStrWidth("TESTE DE FIOS");
    u8g2.drawStr((128 - wT) / 2, 10, "TESTE DE FIOS");
    u8g2.drawLine(0, 13, 128, 13);
    u8g2.setFont(u8g2_font_5x7_tr); 
    
    u8g2.setCursor(offset, 26); u8g2.print("Fio Vermelho: ");
    if (cutWires[0]) u8g2.print("[ CORTE ]"); else u8g2.print("[ OK ]");

    u8g2.setCursor(offset, 39); u8g2.print("Fio Verde: ");
    if (cutWires[1]) u8g2.print("[ CORTE ]"); else u8g2.print("[ OK ]");

    u8g2.setCursor(offset, 52); u8g2.print("Fio Amarelo: ");
    if (cutWires[2]) u8g2.print("[ CORTE ]"); else u8g2.print("[ OK ]");

    u8g2.setFont(u8g2_font_4x6_tr);
    u8g2.drawStr(offset, 62, "B1+B2:Voltar");

    if (stateB1 && stateB2) {
      currentScreen = 0;
      delay(300);
    }
  
}
