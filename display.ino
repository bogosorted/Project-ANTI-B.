void playMenuMusic() {
  if (!menuMusicPlaying) {
    meuDFPlayer.volume(map(menuVolume, 0, 100, 0, 30));
    meuDFPlayer.playFolder(2, 5);
    menuMusicPlaying = true;
    menuMusicStartTime = millis();
    loopCommandSent = false;
  }
}

void keepMenuMusic() {
  if (menuMusicPlaying && !loopCommandSent && (millis() - menuMusicStartTime > 600)) {
    meuDFPlayer.enableLoop(); 
    loopCommandSent = true;
  }
}

void stopMenuMusic() {
  if (menuMusicPlaying) {
    meuDFPlayer.pause();
    menuMusicPlaying = false;
  }
}

void updateDisplay() {
  keepMenuMusic();
  u8g2.clearBuffer(); 
  
  bool showPot1 = false;
  bool showPot2 = false;

  if (currentScreen == 0 || currentScreen == 3 || currentScreen == 7 || currentScreen == 8 || currentScreen == 10) {
    showPot1 = true; // scroll menus
    if (currentScreen == 8 && testSubScreen == 1) {
      int type = drawnModules[0];
      showPot1 = (type == 1 || type == 3 || type == 7 || type == 12);
      showPot2 = (type == 1 || type == 6 || type == 12);
    }
  } else if (currentScreen == 4) {
    if (victory || explosionPlayed) {
      showPot1 = false;
      showPot2 = false;
    } else if (!insideModule) {
      showPot1 = true; // scroll hub
    } else {
      int type = drawnModules[selectedHubModule];
      showPot1 = (type == 1 || type == 3 || type == 7 || type == 12);
      showPot2 = (type == 1 || type == 6 || type == 12);
    }
  } else if (currentScreen == 1) {
    showPot1 = true;
    showPot2 = true;
  }

  if (showPot1) {
    int cx = 7; 
    int cy = 46; 
    int r = 5;  
    u8g2.drawCircle(cx, cy, r);
    float angle = valPot1 * (1.75 * PI) - (PI / 2.0);
    u8g2.drawLine(cx, cy, cx + cos(angle) * r, cy + sin(angle) * r);
  }
  if (showPot2) {
    int cx = 121; 
    int cy = 46; 
    int r = 5;  
    u8g2.drawCircle(cx, cy, r);
    float angle = valPot2 * (1.75 * PI) - (PI / 2.0);
    u8g2.drawLine(cx, cy, cx + cos(angle) * r, cy + sin(angle) * r);
  }

  switch(currentScreen) {
    case 0: drawScreenMenu(); break;
    case 1: drawScreenControls(); break;
    case 2: drawScreenWireTest(); break;
    case 3: drawScreenConfig(); break;
    case 4: drawScreenHub(); break;
    case 6: drawScreenRFIDTest(); break;
    case 7: drawScreenRanking(); break;
    case 8: drawScreenModuleTest(); break;
    case 9: drawScreenCountdown(); break;
    case 10: drawScreenNameInput(); break;
  }

  u8g2.sendBuffer();
}
