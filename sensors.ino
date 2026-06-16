void readSensors() {
  rawReadingPot1 = constrain(analogRead(pinPot1), 0, 1022);
  rawReadingPot2 = constrain(analogRead(pinPot2), 0, 1022);

  valPot1 = rawReadingPot1 / 1022.0;
  valPot2 = 1.0 - (rawReadingPot2 / 1022.0);

  stateB1 = (digitalRead(pinButton1) == LOW);
  stateB2 = (digitalRead(pinButton2) == LOW);
  stateB3 = (digitalRead(pinButton3) == LOW);
  stateB4 = (digitalRead(pinButton4) == LOW);
  redLedState = (stateB3 && stateB4);

  clickB1 = (stateB1 && !lastStateB1);
  clickB2 = (stateB2 && !lastStateB2);
  clickB3 = (stateB3 && !lastStateB3);
  clickB4 = (stateB4 && !lastStateB4);
  
  releaseB1 = (!stateB1 && lastStateB1);
  releaseB2 = (!stateB2 && lastStateB2);
  releaseB3 = (!stateB3 && lastStateB3);
  releaseB4 = (!stateB4 && lastStateB4);
  
  lastStateB1 = stateB1;
  lastStateB2 = stateB2;
  lastStateB3 = stateB3;
  lastStateB4 = stateB4;

  // --- Leitura do RFID ---
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    rfidID = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      rfidID += String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
      rfidID += String(mfrc522.uid.uidByte[i], HEX);
    }
    rfidID.toUpperCase();
    rfidID.trim();
    
    if (rfidID == AGENT_ID_1) identifiedAgentName = "AGENTE 1";
    else if (rfidID == AGENT_ID_2) identifiedAgentName = "AGENTE 2";
    else if (rfidID == AGENT_ID_3) identifiedAgentName = "AGENTE 3";
    else identifiedAgentName = "DESCONHECIDO";

    cardPresent = true;
    lastCardTime = currentTime;
    mfrc522.PICC_HaltA(); 
  }

  if (cardPresent && currentTime - lastCardTime > 2000) {
    cardPresent = false;
    rfidID = "";
    identifiedAgentName = "";
  }
}
