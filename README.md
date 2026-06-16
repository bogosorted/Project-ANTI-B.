# ANTI B. - Simulador de Desarme de Bombas

![Cesar](assets/cesar.jpeg)

Projeto de software e hardware para um simulador de desarme de bombas tático. **Inspirado no sucesso "Keep Talking and Nobody Explodes"**, o ANTI B. é um jogo estritamente **cooperativo para 2 jogadores**.

A dinâmica exige comunicação impecável: enquanto um jogador atua como o **Especialista** (lendo um manual físico de instruções complexas), o outro assume o papel de **Desarmador**, operando o hardware sem ter ideia das regras lógicas por trás dela.

![Bomba Física](assets/bomba.jpg)

## Mecânicas e Módulos
Para garantir que nenhuma partida seja igual à outra, o código conta com um total de **13 módulos exclusivos** (focados em fios físicos, frequências de rádio, senhas, estabilizadores de pressão e símbolos criptográficos). 

A cada inicialização do sistema, o simulador **sorteia 4 módulos aleatórios** que deverão ser resolvidos simultaneamente antes que o tempo se esgote.

![Menu do Sistema](assets/menu.jpeg)

## Arquitetura de Hardware
* Placa: Arduino Mega
* Interface Visual: Display OLED 128x64 (I2C)
* Áudio: DFPlayer Mini (Serial)
* Entradas: 4x Push Buttons, 2x Potenciômetros, 1x MFRC522 (RFID)
* Mecânica: 3x Fios conectores (Corte físico verdadeiro)

## Estrutura do Código
A base de código está refatorada e modularizada para facilitar a manutenção. A compilação junta todos os arquivos presentes no diretório:

* anti_b_main.ino: Setup e variáveis globais.
* game.ino: Lógica de vidas, derrota, vitória e cronômetro.
* display.ino: Lógica de atualização gráfica global.
* modules.ino / modules_draw.ino / modules_update.ino: Regras, inputs e gráficos de cada um dos 13 mini-games.
* screen_*.ino: Interface de sistema (Hub principal, Menus, Ranking EEPROM).
* sensors.ino / wires.ino: Processamento de inputs e debouncing do hardware.

![Módulos do Jogo](assets/modulos_jogo.jpeg)

## Funcionalidades Principais
1. **Sistema de Vidas:** Penalidades (erros de lógica ou corte de fios incorretos) aceleram os batimentos cardíacos. 3 erros resultam em Game Over instantâneo.
2. **Navegação Analógica:** O potenciômetro esquerdo age como o scroll principal do sistema operacional.
3. **EEPROM Ranking:** Gravação persistente do tempo real de desarme para registro de recordes de Speedrun.

## Como Compilar e Rodar
1. Instale a Arduino IDE (1.8+ ou 2.x).
2. Adicione as bibliotecas dependentes: U8g2, DFRobotDFPlayerMini, MFRC522.
3. Abra anti_b_main.ino e selecione a placa Arduino Mega 2560.
4. Compile e faça o Upload.
