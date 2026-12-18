# Teste do display redondo 2,1" GC9B72 com ESP32-S3-Zero

Sketch de teste para o display redondo **2,1" 360x360** com controlador **GC9B72** (EstarDyn), ligado a uma **Waveshare ESP32-S3-Zero**. Validado no hardware em dezembro de 2026: cores, geometria e texto aparecem corretamente.

Bibliotecas genéricas (GC9A01, ST7789, ST77916) não inicializam este controlador e deixam a tela branca. O driver específico [Arduino_GC9B72](https://github.com/MaliosDark/Arduino_GC9B72), de **MaliosDark**, é obrigatório.

## Créditos

Este projeto só existe graças ao trabalho de outras pessoas:

- **[MaliosDark/Arduino_GC9B72](https://github.com/MaliosDark/Arduino_GC9B72)**: driver GC9B72 para a GFX Library for Arduino, por MaliosDark, licença MIT. É ele que faz o display funcionar.
- **[xboot](https://github.com/xboot/xstar)**: origem da sequência de inicialização do GC9B72 (`fb-gc9b72.c`) usada pelo driver acima.
- **[GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX)**: biblioteca gráfica de moononournation.
- **[oldjiberjaber/ESP32-Plane-Radar](https://github.com/oldjiberjaber/ESP32-Plane-Radar)**: projeto que ajudou a identificar o driver correto deste display.

As bibliotecas **não estão copiadas** neste repositório. Instale-as a partir dos repositórios originais, para receber as atualizações e manter o crédito aos autores.

## Hardware

Pinagem do display (3,3 V):

| Pino | Função | Uso |
| --- | --- | --- |
| GND | Terra | Obrigatório |
| VCC | Alimentação | Obrigatório, **somente 3,3 V** |
| SCL | Clock SPI | Obrigatório |
| SDA | Dados SPI (MOSI) | Obrigatório |
| RST | Reset | Obrigatório |
| DC | Dado/comando | Obrigatório |
| CS | Chip select | Obrigatório |
| BL | Luz de fundo | Opcional (ver abaixo) |
| SDO | Leitura SPI | Não usado |
| TE | Sincronismo de quadro | Não usado |

### Pino BL (luz de fundo)

| Ligação do BL | Resultado |
| --- | --- |
| Desconectado | Tela acesa (o módulo tem pull-up interno no pino) |
| 3V3 ou GPIO em HIGH | Tela acesa |
| **GND** ou GPIO em LOW | **Tela apagada** (luz de fundo desligada) |
| GPIO com PWM (`analogWrite`) | Brilho ajustável de 0 a 255 |

Para apenas usar o display, o BL pode ficar desconectado. Para apagar a tela por hardware, ligue o BL ao GND. Para apagar ou ajustar o brilho pelo código, ligue o BL a um GPIO.

## Ligação ao ESP32-S3-Zero

Todos os sinais usam pinos com header físico (o GP14 foi evitado porque no S3-Zero é só uma ilha de cobre; o GP21 é do LED RGB).

| Display | ESP32-S3-Zero | Define no código |
| --- | --- | --- |
| VCC | 3V3 (OUT) | - |
| GND | GND | - |
| SCL | GP12 | `TFT_SCLK` |
| SDA | GP11 | `TFT_MOSI` |
| CS | GP10 | `TFT_CS` |
| DC | GP9 | `TFT_DC` |
| RST | GP8 | `TFT_RST` |
| BL | GP7 (opcional) | `TFT_BL` |
| SDO, TE | não ligar | - |

Nunca ligue o VCC do display no pino 5V da placa.

## Bibliotecas

| Biblioteca | Como instalar | Necessária |
| --- | --- | --- |
| [GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX) | Gerenciador de Bibliotecas da Arduino IDE | Sim |
| [Arduino_GC9B72](https://github.com/MaliosDark/Arduino_GC9B72) | No GitHub do autor: Code > Download ZIP; na IDE: Sketch > Incluir Biblioteca > Adicionar .ZIP | Sim |
| ArduinoJson | Gerenciador de Bibliotecas | Não, só para projetos que leem dados da internet |

A versão da GFX precisa combinar com o pacote de placas esp32:

| GFX Library for Arduino | Placa "esp32 by Espressif" |
| --- | --- |
| 1.4.7 | 2.0.x (ex.: 2.0.17) |
| 1.5 ou mais nova | 3.x |

A partir da GFX 1.5, as cores `RED`, `GREEN`, `BLUE` etc. viraram `RGB565_RED`, `RGB565_GREEN`... O sketch define as próprias cores (`COR_*`) para compilar em qualquer versão.

## Arduino IDE e gravação

1. Placa: **ESP32S3 Dev Module**.
2. **USB CDC On Boot: Enabled** para ver o Monitor Serial (115200).
3. Flash Size: 4MB.
4. Ligue a placa com um cabo USB-C de dados e escolha a porta em **Ferramentas > Porta**.
5. Se nenhuma porta aparecer: segure BOOT, aperte e solte RESET, solte BOOT.
6. Clique em Enviar e, ao terminar, aperte RESET.

## O que o teste mostra

O sketch [`Teste_GC9B72/Teste_GC9B72.ino`](Teste_GC9B72/Teste_GC9B72.ino) repete em loop:

1. Cores sólidas: vermelho, verde, azul, branco, preto
2. Barras R/G/B com legenda (confere se as cores não estão trocadas)
3. Círculos concêntricos e cruz central (o círculo branco deve encostar na borda)
4. Texto "GC9B72 / 360 x 360" com contador de ciclos

## Usar em outros projetos

```cpp
#include <Arduino_GFX_Library.h>
#include <Arduino_GC9B72.h>

Arduino_DataBus *bus = new Arduino_ESP32SPI(9 /*DC*/, 10 /*CS*/, 12 /*SCL*/, 11 /*SDA*/, GFX_NOT_DEFINED);
Arduino_GFX *gfx = new Arduino_GC9B72(bus, 8 /*RST*/, 0 /*rotacao*/, false /*IPS*/, 360, 360);

void setup() {
  gfx->begin(20000000);
  gfx->fillScreen(0x0000);
}
```

- **Rotação**: `gfx->setRotation(0..3)`.
- **Brilho**: BL num GPIO com `analogWrite(TFT_BL, 0..255)`; 0 apaga a tela.
- **Animações sem piscar**: `Arduino_Canvas` (buffer de 360x360x2 = 253 KB) com `flush()` a cada quadro; no S3-Zero ative a PSRAM.
- **Outros ESP32**: troque apenas os números dos pinos.
- **Alternativa**: a [LovyanGFX](https://github.com/lovyan03/LovyanGFX) também tem o painel `Panel_GC9B72`.

## Problemas comuns

| Sintoma | Causa | Solução |
| --- | --- | --- |
| `'RED' was not declared in this scope` | GFX 1.5+ renomeou as cores | Usar `COR_*` ou `RGB565_RED` |
| `esp32-hal-periman.h: No such file` | GFX nova com placa esp32 2.0.x | Placa 3.x ou GFX 1.4.7 |
| `Failed uploading: no upload port provided` | Nenhuma porta escolhida | Ferramentas > Porta; se não aparecer, BOOT + RESET |
| Tela branca acesa, sem imagem | Driver errado ou fiação SPI | Usar Arduino_GC9B72; conferir SCL, SDA, CS, DC, RST |
| Tela preta | Luz de fundo apagada | Conferir se o BL não está no GND ou num GPIO em LOW |
| Chuviscos ou pontos | Fios longos para 20 MHz | Baixar `SPI_HZ` para 10000000 |
| Cores em negativo | Painel com inversão | Trocar `false /*IPS*/` para `true` |

## Licença

O código deste repositório está sob a licença MIT (ver [LICENSE](LICENSE)). As bibliotecas citadas em Créditos têm as licenças de seus próprios autores.
