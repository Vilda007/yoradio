#ifndef myoptions_h
#define myoptions_h

// ----------------------------------------------------------------
// ZÁKLADNÍ NASTAVENÍ HARDWARU
// ----------------------------------------------------------------
// https://gemini.google.com/share/2d23501515df

// Typ desky (ESP32 WROOM)
#define ESP32_DEV

// --- DISPLEJ (3.2" ILI9341 240x320) ---
#define DSP_MODEL     DSP_ILI9341
#define BRIGHTNESS    100        // Výchozí jas
#define TFT_ROTATION  1          // Orientace (1 nebo 3 je landscape)

// Piny Displeje
#define TFT_CS        5
#define TFT_DC        2
#define TFT_RST       4
#define TFT_BL        22         // Podsvícení (lze nechat nezapojené nebo na 3.3V)

// --- DOTYKOVÁ VRSTVA (XPT2046/HR2046) ---
#define TS_MODEL      TS_XPT2046
#define TOUCH_CS      27
#define TOUCH_IRQ     34         // Musí být input-only pin (34-39)

// Kalibraèní data (budeš muset pravdìpodobnì pøecalibrovat v menu, toto je startovací bod)
#define TS_MINX       300
#define TS_MAXX       3800
#define TS_MINY       200
#define TS_MAXY       3750

// --- AUDIO MODUL (VS1003/VS1053) ---
// VS1003 je pinovì i softwarovì kompatibilní s ovladaèem VS1053
// Poznámka: VS1003 neumí nativnì AAC streamy, jen MP3/WMA/WAV.
#define D_VS1053
#define VS1053_CS     32
#define VS1053_DCS    33
#define VS1053_DREQ   35         // Musí být input pin

// --- SPI SBÌRNICE (Sdílená pro TFT, Touch a Audio) ---
#define SPI_SCK       18
#define SPI_MISO      19
#define SPI_MOSI      23

// ----------------------------------------------------------------
// OVLÁDÁNÍ A DALŠÍ FUNKCE
// ----------------------------------------------------------------

// Pokud nemáš fyzická tlaèítka/enkodér, necháme zakomentované
// a ovládání bude pouze pøes dotykový displej a web.

//#define ENCODER_A     14
//#define ENCODER_B     12
//#define ENCODER_BTN   13

// Aktivace I2S (pokud bys v budoucnu mìnil VS1003 za I2S DAC, nyní vypnuto)
//#define I2S_INTERNAL

#endif