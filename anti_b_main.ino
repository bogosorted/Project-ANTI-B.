#include <U8g2lib.h>
#include "logo.h"
#include <SPI.h>
#include <DFRobotDFPlayerMini.h>
#include <EEPROM.h>
#include <EEPROM.h>
#include <MFRC522.h>

// --- Configuração do RFID RC522 ---
#define RST_PIN 5
#define SS_PIN 53
MFRC522 mfrc522(SS_PIN, RST_PIN);

// --- Instância do DFPlayer ---
DFRobotDFPlayerMini meuDFPlayer;

// --- Configuração do Display LCD 128x64 ---
U8G2_ST7920_128X64_F_SW_SPI u8g2(U8G2_R0, /* clock=*/ 8, /* date=*/ 9, /* CS=*/ 10, /* reset=*/ U8X8_PIN_NONE);

// --- Configuração do Contraste (V0) ---
const int pinLcdContrast = 11;
int contrastLevel = 200; 

// --- Endereços da EEPROM ---
const int addrContrast = 0;
const int addrVolume = 1;
const int addrDuration = 2;
const int addrMenuVolume = 3;
const int addrInitCode = 10;
const int addrTotalTeams = 12;
const int addrTop10 = 14;

// --- Definição dos pins dos Botões ---
const int pinButton1 = 48;
const int pinButton2 = 46;
const int pinButton3 = 44;
const int pinButton4 = 42;

// --- Definição dos pins dos LEDs ---
const int pinGreenLed1 = 22; 
const int pinGreenLed2 = 24; 
const int pinGreenLed3 = 26; 
const int pinGreenLed4 = 28;
const int pinRedLed = 30;

// --- Definição dos pins dos Potenciômetros ---
const int pinPot1 = A2;
const int pinPot2 = A3;

// --- Configuração dos Fios de Corte ---
const int wirePins[] = {34, 36, 32}; 

// Variáveis de Controle dos Fios
bool cutWires[3] = {false, false, false};
int lowCounter[3] = {0, 0, 0};
unsigned long lastResetTime[3] = {0, 0, 0};
unsigned long lastLowTime[3] = {0, 0, 0};

// --- Variáveis de Controle da Interface (UI) ---
int currentScreen = 0; 
int configSubScreen = 0; 
int selectedOption = 0; 

bool lastStateB1 = false;
bool lastStateB2 = false;
bool lastStateB3 = false;
bool lastStateB4 = false;

// Controle de Volume 
int lastVolume = -1;
int currentVolume = 50; 
int menuVolume = 50;
int lastMenuVolume = -1;
bool menuMusicPlaying = false;

// --- Variáveis do Jogo (A BOMBA) ---
int durationOption = 0; // 0 = 3 min, 1 = 5 min
unsigned long gameDuration = 180000UL;
unsigned long gameStartTime = 0;
unsigned long countdownStartTime = 0;
unsigned long nextBeepMs = 0;
unsigned long blinkLedStartTime = 0;
bool isGameActive = false;
bool explosionPlayed = false;
bool redLedBlinking = false;

// --- Variáveis Globais de Leitura ---
int rawReadingPot1 = 0;
int rawReadingPot2 = 0;
float valPot1 = 0.0;
float valPot2 = 0.0;

bool stateB1 = false;
bool stateB2 = false;
bool stateB3 = false;
bool stateB4 = false;
bool redLedState = false;

bool clickB1 = false;
bool clickB2 = false;
bool clickB3 = false;
bool clickB4 = false;

bool releaseB1 = false;
bool releaseB2 = false;
bool releaseB3 = false;
bool releaseB4 = false;

unsigned long menuMusicStartTime = 0;
bool loopCommandSent = false;
unsigned long lastPenaltyTime = 0;
unsigned long currentTime = 0;

// IDs dos Agentes
const String AGENT_ID_1 = "A5 B7 F6 04";
const String AGENT_ID_2 = "F1 FB 5A A4";
const String AGENT_ID_3 = "E3 ED C0 FC";

// Variáveis do RFID
String rfidID = "";
String identifiedAgentName = "";
bool cardPresent = false;
unsigned long lastCardTime = 0;

// Variáveis do Jogo KTANE
int drawnModules[4];
int currentModule = 0;
bool prevCutWires[3] = {false, false, false};
bool victory = false;

int modVal1 = 0;
int modVal2 = 0;
int modProgress = 0;
unsigned long modTimer = 0;

int modVal1_Arr[4] = {0,0,0,0};
int modVal2_Arr[4] = {0,0,0,0};
int modProgress_Arr[4] = {0,0,0,0};
unsigned long modTimer_Arr[4] = {0,0,0,0};

bool solvedModules[4] = {false, false, false, false};
bool insideModule = false;
bool moduleEntryProtected = false;
unsigned long moduleEntryTime = 0;
unsigned long testEndTime = 0;
int selectedHubModule = 0;
int testSubScreen = 0;
int bombSerial = 0;
int bombLives = 3;

long victoryLockTime = -1;
int drawnSymbols[4];

struct Record {
  unsigned long elapsedTime;
  char name[5];
};
Record top10[10];
int totalTeams = 0;
bool newRecord = false;
int recordPosition = -1;

void setup() {
  Serial1.begin(9600); 

  // --- LEITURA DA EEPROM ---
  contrastLevel = EEPROM.read(addrContrast);
  currentVolume = EEPROM.read(addrVolume);
  menuVolume = EEPROM.read(addrMenuVolume);
  durationOption = EEPROM.read(addrDuration);

  if (contrastLevel < 160 || contrastLevel > 210) contrastLevel = 200;
  if (currentVolume > 100) currentVolume = 50;
  if (menuVolume > 100) menuVolume = 50;
  if (durationOption > 1) durationOption = 0;
  gameDuration = (durationOption == 0) ? 180000UL : 300000UL;

  // --- LEITURA DO RANKING ---
  int initCode;
  EEPROM.get(addrInitCode, initCode);
  if (initCode != 0xB2C3) {
    initCode = 0xB2C3;
    EEPROM.put(addrInitCode, initCode);
    totalTeams = 0;
    EEPROM.put(addrTotalTeams, totalTeams);
    for(int i=0; i<10; i++) {
      top10[i].elapsedTime = 0xFFFFFFFF; 
      top10[i].name[0] = '\0';
    }
    EEPROM.put(addrTop10, top10);
  } else {
    EEPROM.get(addrTotalTeams, totalTeams);
    EEPROM.get(addrTop10, top10);
  }

  pinMode(pinLcdContrast, OUTPUT);
  analogWrite(pinLcdContrast, contrastLevel);

  u8g2.begin();
  
  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(pinButton1, INPUT_PULLUP);
  pinMode(pinButton2, INPUT_PULLUP);
  pinMode(pinButton3, INPUT_PULLUP);
  pinMode(pinButton4, INPUT_PULLUP);

  pinMode(pinGreenLed1, OUTPUT);
  pinMode(pinGreenLed2, OUTPUT);
  pinMode(pinGreenLed3, OUTPUT);
  pinMode(pinGreenLed4, OUTPUT);
  pinMode(pinRedLed, OUTPUT);

  for (int i = 0; i < 3; i++) {
    pinMode(wirePins[i], INPUT); 
  }

  u8g2.clearBuffer(); 
  
  u8g2.setFont(u8g2_font_4x6_tr);
  int wProject = u8g2.getStrWidth("Project");
  
  u8g2.setFont(u8g2_font_ncenB08_tr); 
  int wAntiB = u8g2.getStrWidth("ANTI B.");
  
  int maxTextWidth = (wProject > wAntiB) ? wProject : wAntiB;
  
  // Posicionar os textos na esquerda e a logo na direita
  int totalWidth = maxTextWidth + 10 + logo_width;
  int startX = (128 - totalWidth) / 2;
  int logoStartX = startX + maxTextWidth + 10;
  
  u8g2.setFont(u8g2_font_4x6_tr);
  u8g2.drawStr(startX + (maxTextWidth - wProject)/2, 28, "Project");
  
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(startX + (maxTextWidth - wAntiB)/2, 40, "ANTI B.");
  
  u8g2.drawXBMP(logoStartX, 22, logo_width, logo_height, logo_bits);
  
  u8g2.setFont(u8g2_font_4x6_tr);
  int wCesar = u8g2.getStrWidth("C.E.S.A.R");
  u8g2.drawStr(logoStartX + (logo_width - wCesar) / 2, 45, "C.E.S.A.R");
  
  u8g2.sendBuffer();

  if (meuDFPlayer.begin(Serial1, false)) {
    meuDFPlayer.volume(map(currentVolume, 0, 100, 0, 30));
    lastVolume = currentVolume;
  }
  
  delay(2000); // 2 seconds stop apreciar a art
}

void loop() {
  currentTime = millis();
  
  readSensors();
  checkWires();
  updateGame();
  updateLeds();
  updateDisplay();
}