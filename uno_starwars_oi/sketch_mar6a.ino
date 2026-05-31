#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int yPos = SCREEN_HEIGHT; 
String mensagem = "EU TE AMO!"; // Tente frases maiores aqui

void setup() {
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); 
  }
  display.clearDisplay();
}

// Função para desenhar texto centralizado linha por linha
void drawCenteredString(String text, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  // O cálculo do X para centralizar: (Largura da Tela - Largura do Texto) / 2
  display.setCursor((SCREEN_WIDTH - w) / 2, y);
  display.print(text);
}

void desenhaCoracao(int x, int y) {
  display.fillCircle(x, y, 4, SSD1306_WHITE);
  display.fillCircle(x + 7, y, 4, SSD1306_WHITE);
  display.fillTriangle(x - 4, y + 1, x + 11, y + 1, x + 3, y + 12, SSD1306_WHITE);
}

void loop() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  // Se o texto for curto e caber em uma linha:
  // (Para textos gigantes que precisam quebrar sozinhos, 
  // o ideal é separar a string manualmente no código ou via Python)
  
  // Aqui desenhamos a mensagem centralizada
  drawCenteredString(mensagem, yPos);

  // Medimos o tamanho para colocar o coração abaixo
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(mensagem, 0, yPos, &x1, &y1, &w, &h);
  
  desenhaCoracao(58, yPos + h + 15);

  display.display();

  yPos -= 1;

  // Reset do loop
  if (yPos < -(int(h) - 30)) {
    yPos = SCREEN_HEIGHT;
  }

  delay(35);
}