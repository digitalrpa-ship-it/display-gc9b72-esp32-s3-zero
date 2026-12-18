/*
 * Teste_GC9B72 - teste simples do display redondo 2,1" 360x360 (driver GC9B72)
 * Placa: Waveshare ESP32-S3-Zero
 *
 * Creditos: o driver do GC9B72 e de MaliosDark (Arduino_GC9B72, licenca MIT),
 * com sequencia de inicializacao portada do projeto xboot (fb-gc9b72.c).
 * Este sketch apenas usa a biblioteca; ela nao esta incluida neste repositorio.
 *
 * Bibliotecas necessarias:
 *   1) "GFX Library for Arduino" (moononournation) - 1.4.7 (core esp32 2.0.x) ou mais nova (core esp32 3.x)
 *   2) Arduino_GC9B72 (https://github.com/MaliosDark/Arduino_GC9B72) - instalar via ZIP baixado do GitHub do autor
 *
 * Ligacao (Display -> ESP32-S3-Zero):
 *   VCC -> 3V3   (SOMENTE 3,3 V, nunca 5 V)
 *   GND -> GND
 *   SCL -> GP12  (SPI clock)
 *   SDA -> GP11  (SPI MOSI)
 *   RST -> GP8
 *   DC  -> GP9
 *   CS  -> GP10
 *   BL  -> GP7   (opcional: backlight. Solto ou HIGH = acesa; GND ou LOW = apagada)
 *   SDO e TE -> nao ligar
 *
 * Sequencia do teste (repete em loop):
 *   1. Cores solidas: vermelho, verde, azul, branco, preto
 *   2. Barras R / G / B com legenda (confere se as cores nao estao trocadas)
 *   3. Circulos concentricos e cruz central (confere centro e borda redonda)
 *   4. Texto e contador de ciclos
 */
#include <Arduino_GFX_Library.h>
#include <Arduino_GC9B72.h>

// Cores em RGB565 definidas aqui, para funcionar em qualquer versao da GFX
// (a partir da 1.5 a GFX trocou RED, GREEN... por RGB565_RED, RGB565_GREEN...)
#define COR_BLACK    0x0000
#define COR_WHITE    0xFFFF
#define COR_RED      0xF800
#define COR_GREEN    0x07E0
#define COR_BLUE     0x001F
#define COR_YELLOW   0xFFE0
#define COR_CYAN     0x07FF
#define COR_MAGENTA  0xF81F
#define COR_ORANGE   0xFD20
#define COR_DARKGREY 0x7BEF
#define COR_NAVY     0x000F

// ---- Pinos (ESP32-S3-Zero) ----
#define TFT_SCLK 12
#define TFT_MOSI 11
#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TFT_BL    7

#define SPI_HZ 20000000UL   // se aparecerem chuviscos, baixe para 10000000

Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, TFT_SCLK, TFT_MOSI, GFX_NOT_DEFINED);
Arduino_GFX *gfx = new Arduino_GC9B72(bus, TFT_RST, 0 /*rotacao*/, false /*IPS*/, 360, 360);

const int16_t W = 360, H = 360, CX = 180, CY = 180;
uint32_t ciclo = 0;

void textoCentral(const char *txt, int16_t y, uint8_t tam, uint16_t cor) {
  gfx->setTextSize(tam);
  gfx->setTextColor(cor);
  int16_t largura = strlen(txt) * 6 * tam;   // fonte padrao: 6 px por caractere
  gfx->setCursor(CX - largura / 2, y);
  gfx->print(txt);
}

void testeCoresSolidas() {
  const uint16_t cores[] = {COR_RED, COR_GREEN, COR_BLUE, COR_WHITE, COR_BLACK};
  const char *nomes[]  = {"VERMELHO", "VERDE", "AZUL", "BRANCO", "PRETO"};
  for (int i = 0; i < 5; i++) {
    Serial.printf("Cor solida: %s\n", nomes[i]);
    gfx->fillScreen(cores[i]);
    delay(800);
  }
}

void testeBarrasRGB() {
  Serial.println("Barras R/G/B");
  gfx->fillScreen(COR_BLACK);
  gfx->fillRect(60, 60, 80, 240, COR_RED);
  gfx->fillRect(140, 60, 80, 240, COR_GREEN);
  gfx->fillRect(220, 60, 80, 240, COR_BLUE);
  gfx->setTextSize(4);
  gfx->setTextColor(COR_BLACK);
  gfx->setCursor(88, 165);  gfx->print("R");
  gfx->setCursor(168, 165); gfx->print("G");
  gfx->setTextColor(COR_WHITE);
  gfx->setCursor(248, 165); gfx->print("B");
  delay(2500);
}

void testeGeometria() {
  Serial.println("Circulos e cruz");
  gfx->fillScreen(COR_BLACK);
  gfx->drawCircle(CX, CY, 179, COR_WHITE);    // deve encostar na borda do vidro
  gfx->drawCircle(CX, CY, 150, COR_YELLOW);
  gfx->drawCircle(CX, CY, 110, COR_CYAN);
  gfx->drawCircle(CX, CY, 70, COR_MAGENTA);
  gfx->fillCircle(CX, CY, 30, COR_ORANGE);
  gfx->drawFastHLine(0, CY, W, COR_DARKGREY);
  gfx->drawFastVLine(CX, 0, H, COR_DARKGREY);
  delay(2500);
}

void testeTexto() {
  Serial.println("Texto");
  gfx->fillScreen(COR_NAVY);
  textoCentral("GC9B72", 110, 5, COR_WHITE);
  textoCentral("360 x 360", 170, 3, COR_YELLOW);
  textoCentral("ESP32-S3-Zero", 210, 2, COR_GREEN);
  char buf[24];
  snprintf(buf, sizeof(buf), "Ciclo %lu", (unsigned long)ciclo);
  textoCentral(buf, 250, 2, COR_CYAN);
  delay(3000);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== Teste display GC9B72 360x360 ===");

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);   // acende a luz de fundo (neste modulo ela ja fica acesa com BL solto)

  if (!gfx->begin(SPI_HZ)) {
    Serial.println("ERRO: gfx->begin() falhou");
    while (true) delay(1000);
  }
  Serial.println("Display iniciado");
  gfx->fillScreen(COR_BLACK);
}

void loop() {
  ciclo++;
  Serial.printf("--- Ciclo %lu ---\n", (unsigned long)ciclo);
  testeCoresSolidas();
  testeBarrasRGB();
  testeGeometria();
  testeTexto();
}
