void drawActiveModule() {
  int offset = 10;
  int type = drawnModules[currentModule];
  
  if (solvedModules[currentModule]) {
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(offset + 10, 35, "MODULO");
    u8g2.drawStr(offset + 10, 50, "DESARMADO!");
    return;
  }
  
  u8g2.setFont(u8g2_font_5x7_tr);
  
  if (type == 0) {
    int w1 = u8g2.getStrWidth("Cortador Ativo.");
    u8g2.drawStr((128 - w1) / 2, 31, "Cortador Ativo.");
    int w2 = u8g2.getStrWidth("Aguardando corte...");
    u8g2.drawStr((128 - w2) / 2, 43, "Aguardando corte...");
  } else if (type == 1) {
    int frameX = 20;
    u8g2.drawFrame(frameX, 22, 30, 30);
    int x = valPot1 * 100; int y = valPot2 * 100;
    u8g2.drawHLine(frameX, 22 + (30 - (y*30/100)), 30);
    u8g2.drawVLine(frameX + (x*30/100), 22, 30);
    u8g2.setCursor(frameX + 35, 34); u8g2.print("Sinal X: "); u8g2.print(x);
    u8g2.setCursor(frameX + 35, 47); u8g2.print("Sinal Y: "); u8g2.print(y);
  } else if (type == 2) {
    int w1 = u8g2.getStrWidth("Autorizacao");
    u8g2.drawStr((128 - w1) / 2, 31, "Autorizacao");
    int w2 = u8g2.getStrWidth("Necessaria");
    u8g2.drawStr((128 - w2) / 2, 43, "Necessaria");
  } else if (type == 3) {
    const char* zonas[] = {"CENTRAL", "SUPERIOR", "INFERIOR"};
    
    char baseStr[20]; sprintf(baseStr, "Base: %d MHz", modVal1);
    int w1 = u8g2.getStrWidth(baseStr);
    u8g2.drawStr((128 - w1) / 2, 28, baseStr);
    
    char zoneStr[30]; sprintf(zoneStr, "Zona: %s", zonas[modVal2]);
    int w2 = u8g2.getStrWidth(zoneStr);
    u8g2.drawStr((128 - w2) / 2, 40, zoneStr);
    
    char tunnelStr[20]; sprintf(tunnelStr, "Tunn: %d MHz", 88 + (int)(valPot1 * 20));
    int w3 = u8g2.getStrWidth(tunnelStr);
    u8g2.drawStr((128 - w3) / 2, 52, tunnelStr);
  } else if (type == 4) {
    char signalStr[20];
    sprintf(signalStr, "Sinal: %s", modVal1 == 0 ? "ALPHA" : "BETA");
    int w1 = u8g2.getStrWidth(signalStr);
    u8g2.drawStr((128 - w1) / 2, 28, signalStr);
    int w2 = u8g2.getStrWidth("Aguardando corte...");
    u8g2.drawStr((128 - w2) / 2, 40, "Aguardando corte...");
  } else if (type == 5) {
    String names[5] = {"ALPHA", "BETA", "GAMMA", "DELTA", "OMEGA"};
    char protectionStr[20];
    sprintf(protectionStr, "Protocolo: %s", names[modVal1].c_str());
    int w = u8g2.getStrWidth(protectionStr);
    u8g2.drawStr((128 - w) / 2, 28, protectionStr); // Subiu de 40 stop 28
    
    // Barra de progress centrada (max 5 * 15 = 75px)
    int barX = (128 - 75) / 2;
    u8g2.drawFrame(barX, 36, 75, 7); // Subiu de 48 stop 36
    if (modProgress > 0) {
      u8g2.drawBox(barX, 36, modProgress * 15, 7); // Subiu de 48 stop 36
    }
  } else if (type == 6) {
    int w = u8g2.getStrWidth("Estabilizador Ativo");
    u8g2.drawStr((128 - w) / 2, 22, "Estabilizador Ativo");
    
    int frameX = (128 - 100) / 2;
    u8g2.drawFrame(frameX, 28, 100, 10);
    int p = valPot2 * 100;
    u8g2.drawBox(frameX + (p * 96 / 100), 30, 4, 6);
    
    char pressureStr[24];
    sprintf(pressureStr, "Pressao Interna: %d%%", p);
    int w2 = u8g2.getStrWidth(pressureStr);
    u8g2.drawStr(((128 - w2) / 2) - 2, 50, pressureStr);
  } else if (type == 7) {
    int selection = map(rawReadingPot1, 0, 1022, 0, 4);
    if (selection >= 4) selection = 3;
    
    // Letras estranhas do alphabet Grego (garantidas na u8g2_font_unifont_t_greek)
    uint16_t glyphs[16] = {
      0x03A8, // Ψ (Psi) - Y trident
      0x03A6, // Φ (Phi) - O isCut
      0x03A3, // Σ (Sigma) - E deitado
      0x03A9, // Ω (Omega) - Ferradura
      0x0394, // Δ (Delta) - Triangulo
      0x0398, // Θ (Theta) - O com dash
      0x039B, // Λ (Lambda) - V invertido
      0x039E, // Ξ (Xi) - Tres dashes
      0x03A0, // Π (Pi) - Mesinha
      0x03B1, // α (Alpha) - Peixinho
      0x03B3, // γ (Gamma) - Y laco
      0x03BB, // λ (Lambda min) - Y invertido
      0x03BC, // μ (Mu) - u com perna longa
      0x03BE, // ξ (Xi min) - Rabisco spring
      0x03C1, // ρ (Rho) - P redondo
      0x03C9  // ω (Omega min) - W redondo
    };
    int xs[4] = {14, 44, 74, 104}; // Alinhamento perfeitamente simétrico (margem esq=14, dir=14)
    
    u8g2.setFont(u8g2_font_unifont_t_greek);
    for (int i = 0; i < 4; i++) {
      u8g2.drawGlyph(xs[i], 42, glyphs[drawnSymbols[i]]);
    }
    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.drawStr(xs[selection] + 3, 18, "v");
    u8g2.drawStr(xs[selection] + 3, 25, "v");
    int wB4 = u8g2.getStrWidth("B4: Confirma");
    u8g2.drawStr(128 - wB4 - 2, 54, "B4: Confirma");
  } else if (type == 8) {
    char teamStr[30];
    const char* op = modProgress == 0 ? " + " : (modProgress == 1 ? " - " : (modProgress == 2 ? " * " : " / "));
    sprintf(teamStr, "Equacao: %d%s%d", modVal1, op, modVal2);
    int w = u8g2.getStrWidth(teamStr);
    u8g2.drawStr((128 - w) / 2, 36, teamStr);
  } else if (type == 9) {
    char reactionStr[20];
    if (modProgress == 0) strcpy(reactionStr, "Reacao: AGUARDE...");
    else strcpy(reactionStr, "Reacao: AGORA!");
    int w = u8g2.getStrWidth(reactionStr);
    u8g2.drawStr((128 - w) / 2, 22, reactionStr);
    
    int intervalo = modVal1 == 0 ? 1500 : 500;
    bool aceso = ((currentTime - modTimer) % (intervalo * 2)) < intervalo;
    if (aceso) u8g2.drawDisc(64, 40, 10);
    else u8g2.drawCircle(64, 40, 10);
  } else if (type == 10) {
    int w = u8g2.getStrWidth("SISTEMA DESESTABILIZADO");
    u8g2.drawStr(((128 - w) / 2) + 3, 28, "SISTEMA DESESTABILIZADO"); // Subiu um pouquinho e moveu 3px dir
    
    int frameX = (128 - 100) / 2;
    u8g2.drawFrame(frameX, 36, 100, 10); // Subiu e ficou mais colada no text
    int correctTime = bombLives < 3 ? 4000 : 5000;
    u8g2.drawBox(frameX, 36, map(modProgress, 0, correctTime, 0, 100), 10);
  } else if (type == 11) {
    int w1 = u8g2.getStrWidth("Acesso Negado.");
    u8g2.drawStr((128 - w1) / 2, 28, "Acesso Negado.");
    int w2 = u8g2.getStrWidth("Identifique-se.");
    u8g2.drawStr((128 - w2) / 2, 40, "Identifique-se.");
  } else if (type == 12) {
    int h = map(rawReadingPot1, 0, 1022, 1, 12);
    if(h>12) h=12;
    int m = map(rawReadingPot2, 0, 1022, 0, 59);
    if(m>59) m=59;
    
    // Centro subido stop Y=35 (era Y=45)
    int cx = 64, cy = 35, r = 18;
    u8g2.drawCircle(cx, cy, r);
    
    // Marcações dos 4 points cardeais
    u8g2.drawBox(cx - 1, cy - r - 1, 3, 3);     // 12 (topo)
    u8g2.drawBox(cx + r - 1, cy - 1, 3, 3);      // 3 (right)
    u8g2.drawBox(cx - 1, cy + r - 1, 3, 3);     // 6 (down)
    u8g2.drawBox(cx - r - 1, cy - 1, 3, 3);     // 9 (left)
    
    // Ponteiros
    float angleH = (h + m/60.0) * 6.2831 / 12.0 - 1.5707;
    float angleM = m * 6.2831 / 60.0 - 1.5707;
    u8g2.drawLine(cx, cy, cx + cos(angleH)*9,  cy + sin(angleH)*9);
    u8g2.drawLine(cx, cy, cx + cos(angleM)*15, cy + sin(angleM)*15);
    
    // Hora current e botão posicionados ao lado do relógio (Raio=18, Centro X=64. Limites: 46 e 82)
    u8g2.setFont(u8g2_font_5x7_tr);
    char hStr[6]; sprintf(hStr, "%02d:%02d", h, m);
    u8g2.drawStr(8, 35, hStr);        // Exibido na left
    u8g2.drawStr(90, 35, "B4:Conf");  // Exibido na right
  }
}