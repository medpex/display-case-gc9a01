/*
 * i18n.h  -  UI languages for the GC9A01 HUD (DE / EN / ES / PT / RU)
 *
 * All UI strings are UTF-8. drawing goes through a tiny UTF-8 renderer that
 * reuses the classic 5x7 glcdfont for ASCII + CP437 accents (é á ñ ç ü ...)
 * and adds hand-drawn 5x7 glyphs for Cyrillic and ã / õ, so every language
 * keeps the exact same pixel look and size.
 *
 * Pure C++ (no Arduino dependencies) so it can also be compiled on a PC for
 * layout tests.
 */
#pragma once
#include <stdint.h>
#include <string.h>

#ifndef PROGMEM
#define PROGMEM
#endif

// ---------------- languages ----------------
enum Lang : uint8_t { LANG_DE = 0, LANG_EN, LANG_ES, LANG_PT, LANG_RU, LANG_COUNT };
static const char* const LANG_CODE[LANG_COUNT] = { "de", "en", "es", "pt", "ru" };
static const char* const LANG_NAME[LANG_COUNT] = { "Deutsch", "English", "Español", "Português", "Русский" };

static Lang langFromCode(const char* c) {
  for (uint8_t i = 0; i < LANG_COUNT; i++) if (c && strncmp(c, LANG_CODE[i], 2) == 0) return (Lang)i;
  return LANG_DE;
}

// ---------------- string table ----------------
struct LangStrings {
  const char* wd[7];          // weekdays, Sunday first
  const char* mo[12];         // month names (short)
  const char* dateFmt;        // clock eyebrow: 'W'=weekday 'D'=day 'M'=month (e.g. "W . D. M")
  const char* wk;             // calendar week abbreviation
  // holidays (German public holidays, shown in every language)
  const char *hNewYear, *hLabour, *hUnity, *hXmas1, *hXmas2, *hGoodFri, *hEasterMon, *hAscension, *hWhitMon;
  // weather (WMO code groups)
  const char *wClear, *wMainly, *wPartly, *wOvercast, *wFog, *wDrizzle, *wRain, *wSnow, *wShowers, *wSnowShowers, *wThunder;
  // screens
  const char *wxLoading, *sun, *daylight, *rise, *set, *today;
  const char *waitNtp, *noWifi;
  // setup messages on the display
  const char *setupTitle, *setupJoin, *wifiOk, *syncing, *wifiNo, *offline, *clockAfterSync, *setupHold;
};

static const LangStrings LANGS[LANG_COUNT] = {
  { // ---------------- DE ----------------
    {"Sonntag","Montag","Dienstag","Mittwoch","Donnerstag","Freitag","Samstag"},
    {"Jan","Feb","März","April","Mai","Juni","Juli","Aug","Sep","Okt","Nov","Dez"},
    "W . D. M", "KW",
    "Neujahr","Tag der Arbeit","Tag dt. Einheit","1. Weihnacht","2. Weihnacht","Karfreitag","Ostermontag","Himmelfahrt","Pfingstmontag",
    "Klar","Heiter","Wolkig","Bedeckt","Nebel","Niesel","Regen","Schnee","Schauer","Schneeschauer","Gewitter",
    "WETTER LÄDT","SONNE","TAGESLICHT","auf","unter","HEUTE",
    "WLAN OK - warte NTP","kein WLAN",
    "WLAN Setup","Hotspot verbinden:","WLAN OK","Zeit-Sync","WLAN fehlt","offline","Uhr nach Zeit-Sync","Setup-Modus"
  },
  { // ---------------- EN ----------------
    {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"},
    {"Jan","Feb","Mar","Apr","May","June","July","Aug","Sep","Oct","Nov","Dec"},
    "W . M D", "WK",
    "New Year's Day","Labour Day","German Unity Day","Christmas Day","Boxing Day","Good Friday","Easter Monday","Ascension Day","Whit Monday",
    "Clear","Mostly clear","Partly cloudy","Overcast","Fog","Drizzle","Rain","Snow","Showers","Snow showers","Thunderstorm",
    "LOADING","SUN","DAYLIGHT","rise","set","TODAY",
    "WiFi OK - waiting NTP","no WiFi",
    "WiFi Setup","join hotspot:","WiFi OK","syncing time","No WiFi","offline","clock after time sync","Setup mode"
  },
  { // ---------------- ES ----------------
    {"Domingo","Lunes","Martes","Miércoles","Jueves","Viernes","Sábado"},
    {"Ene","Feb","Mar","Abr","May","Jun","Jul","Ago","Sep","Oct","Nov","Dic"},
    "W . D M", "SEM",
    "Año Nuevo","Día del Trabajo","Unidad Alemana","Navidad","San Esteban","Viernes Santo","Lunes de Pascua","Ascensión","Lunes Pentecostés",
    "Despejado","Poco nuboso","Nuboso","Cubierto","Niebla","Llovizna","Lluvia","Nieve","Chubascos","Chubascos nieve","Tormenta",
    "CARGANDO","SOL","LUZ DIURNA","salida","puesta","HOY",
    "WiFi OK - espera NTP","sin WiFi",
    "Config. WiFi","conecta al hotspot:","WiFi OK","sincronizando","Sin WiFi","sin conexión","reloj tras sincronizar","Modo config."
  },
  { // ---------------- PT ----------------
    {"Domingo","Segunda-feira","Terça-feira","Quarta-feira","Quinta-feira","Sexta-feira","Sábado"},
    {"Jan","Fev","Mar","Abr","Mai","Jun","Jul","Ago","Set","Out","Nov","Dez"},
    "W . D M", "SEM",
    "Ano Novo","Dia do Trabalhador","Unidade Alemã","Natal","2.º dia de Natal","Sexta-feira Santa","Segunda de Páscoa","Ascensão","Segunda Pentecostes",
    "Limpo","Pouco nublado","Nublado","Encoberto","Nevoeiro","Chuvisco","Chuva","Neve","Aguaceiros","Aguaceiros neve","Trovoada",
    "CARREGANDO","SOL","LUZ DO DIA","nascer","pôr","HOJE",
    "WiFi OK - aguarda NTP","sem WiFi",
    "Config. WiFi","ligue ao hotspot:","WiFi OK","sincronizando","Sem WiFi","offline","relógio após sinc.","Modo config."
  },
  { // ---------------- RU ----------------
    {"Воскресенье","Понедельник","Вторник","Среда","Четверг","Пятница","Суббота"},
    {"янв","фев","мар","апр","май","июн","июл","авг","сен","окт","ноя","дек"},
    "W . D M", "НЕД",
    "Новый год","День труда","День единства ФРГ","Рождество","2-й день Рождества","Страстная пятница","Светлый понедельник","Вознесение","Духов день",
    "Ясно","Малооблачно","Облачно","Пасмурно","Туман","Морось","Дождь","Снег","Ливень","Снегопад","Гроза",
    "ЗАГРУЗКА","СОЛНЦЕ","СВЕТОВОЙ ДЕНЬ","восход","закат","СЕГОДНЯ",
    "WiFi OK - ждём NTP","нет WiFi",
    "Настройка WiFi","подключитесь к:","WiFi OK","синхр. времени","Нет WiFi","офлайн","часы после синхр.","Режим настройки"
  },
};

// ---------------- UTF-8 -> 5x7 glyph ----------------
// Custom glyphs, glcdfont column format (5 bytes, bit0 = top row). Sorted by code point.
struct Glyph5 { uint16_t cp; uint8_t col[5]; };
static const Glyph5 EXTRA_GLYPHS[] PROGMEM = {
  {0x00E3, {0x22,0x55,0x55,0x56,0x79}},  // ã
  {0x00F5, {0x3A,0x45,0x45,0x46,0x39}},  // õ
  {0x0401, {0x7E,0x4B,0x4A,0x4B,0x42}},  // Ё
  {0x0411, {0x7F,0x49,0x49,0x49,0x31}},  // Б
  {0x0413, {0x7F,0x01,0x01,0x01,0x01}},  // Г
  {0x0414, {0x60,0x3F,0x21,0x3F,0x60}},  // Д
  {0x0416, {0x63,0x14,0x7F,0x14,0x63}},  // Ж
  {0x0417, {0x22,0x41,0x49,0x49,0x36}},  // З
  {0x0418, {0x7F,0x10,0x08,0x04,0x7F}},  // И
  {0x0419, {0x7E,0x11,0x09,0x05,0x7E}},  // Й
  {0x041B, {0x40,0x3E,0x01,0x01,0x7F}},  // Л
  {0x041F, {0x7F,0x01,0x01,0x01,0x7F}},  // П
  {0x0423, {0x27,0x48,0x48,0x48,0x3F}},  // У
  {0x0424, {0x0C,0x12,0x7F,0x12,0x0C}},  // Ф
  {0x0426, {0x3F,0x20,0x20,0x3F,0x60}},  // Ц
  {0x0427, {0x07,0x08,0x08,0x08,0x7F}},  // Ч
  {0x0428, {0x7F,0x40,0x7F,0x40,0x7F}},  // Ш
  {0x0429, {0x3F,0x20,0x3F,0x20,0x7F}},  // Щ
  {0x042A, {0x01,0x7F,0x48,0x48,0x30}},  // Ъ
  {0x042B, {0x7F,0x48,0x30,0x00,0x7F}},  // Ы
  {0x042C, {0x7F,0x48,0x48,0x48,0x30}},  // Ь
  {0x042D, {0x22,0x41,0x49,0x49,0x3E}},  // Э
  {0x042E, {0x7F,0x08,0x3E,0x41,0x3E}},  // Ю
  {0x042F, {0x46,0x29,0x19,0x09,0x7F}},  // Я
  {0x0431, {0x3C,0x4A,0x49,0x49,0x30}},  // б
  {0x0432, {0x7C,0x54,0x54,0x54,0x28}},  // в
  {0x0433, {0x7C,0x04,0x04,0x04,0x04}},  // г
  {0x0434, {0x60,0x3C,0x24,0x3C,0x60}},  // д
  {0x0436, {0x44,0x28,0x7C,0x28,0x44}},  // ж
  {0x0437, {0x00,0x44,0x54,0x54,0x28}},  // з
  {0x0438, {0x7C,0x20,0x10,0x08,0x7C}},  // и
  {0x0439, {0x7C,0x21,0x12,0x09,0x7C}},  // й
  {0x043A, {0x7C,0x10,0x28,0x44,0x00}},  // к
  {0x043B, {0x40,0x38,0x04,0x04,0x7C}},  // л
  {0x043C, {0x7C,0x08,0x10,0x08,0x7C}},  // м
  {0x043D, {0x7C,0x10,0x10,0x10,0x7C}},  // н
  {0x043F, {0x7C,0x04,0x04,0x04,0x7C}},  // п
  {0x0442, {0x04,0x04,0x7C,0x04,0x04}},  // т
  {0x0444, {0x18,0x24,0x7F,0x24,0x18}},  // ф
  {0x0446, {0x3C,0x20,0x20,0x3C,0x60}},  // ц
  {0x0447, {0x0C,0x10,0x10,0x10,0x7C}},  // ч
  {0x0448, {0x7C,0x40,0x7C,0x40,0x7C}},  // ш
  {0x0449, {0x3C,0x20,0x3C,0x20,0x7C}},  // щ
  {0x044A, {0x04,0x7C,0x50,0x50,0x20}},  // ъ
  {0x044B, {0x7C,0x50,0x20,0x00,0x7C}},  // ы
  {0x044C, {0x7C,0x50,0x50,0x50,0x20}},  // ь
  {0x044D, {0x00,0x44,0x54,0x54,0x38}},  // э
  {0x044E, {0x7C,0x10,0x38,0x44,0x38}},  // ю
  {0x044F, {0x48,0x34,0x14,0x14,0x7C}},  // я
};

// Characters available in the CP437 part of glcdfont (index < 176 -> no offset quirk).
struct CpMap { uint16_t cp; uint8_t idx; };
static const CpMap CP437_MAP[] PROGMEM = {
  {0x00A1,0xAD},{0x00AA,0xA6},{0x00B0,0xF8},{0x00BA,0xA7},{0x00BF,0xA8},
  {0x00C4,0x8E},{0x00C7,0x80},{0x00C9,0x90},{0x00D1,0xA5},{0x00D6,0x99},{0x00DC,0x9A},
  {0x00DF,0xE1},{0x00E0,0x85},{0x00E1,0xA0},{0x00E2,0x83},{0x00E4,0x84},{0x00E7,0x87},
  {0x00E8,0x8A},{0x00E9,0x82},{0x00EA,0x88},{0x00EB,0x89},{0x00ED,0xA1},{0x00EE,0x8C},
  {0x00EF,0x8B},{0x00F1,0xA4},{0x00F3,0xA2},{0x00F4,0x93},{0x00F6,0x94},{0x00FA,0xA3},
  {0x00FB,0x96},{0x00F9,0x97},{0x00FC,0x81},{0x0451,0x89} /* ё -> ë */,
};

// Cyrillic letters that look exactly like a Latin glyph.
struct AliasMap { uint16_t cp; char ascii; };
static const AliasMap CYR_ALIAS[] PROGMEM = {
  {0x0410,'A'},{0x0412,'B'},{0x0415,'E'},{0x041A,'K'},{0x041C,'M'},{0x041D,'H'},{0x041E,'O'},
  {0x0420,'P'},{0x0421,'C'},{0x0422,'T'},{0x0425,'X'},{0x0430,'a'},{0x0435,'e'},{0x043E,'o'},
  {0x0440,'p'},{0x0441,'c'},{0x0443,'y'},{0x0445,'x'},
};

// Decode one UTF-8 code point; advances *s. Invalid bytes yield '?'.
static uint32_t utf8Next(const char** s) {
  const uint8_t* p = (const uint8_t*)*s;
  uint32_t c = p[0];
  int n = 0;
  if (c < 0x80) n = 0;
  else if ((c & 0xE0) == 0xC0) { c &= 0x1F; n = 1; }
  else if ((c & 0xF0) == 0xE0) { c &= 0x0F; n = 2; }
  else if ((c & 0xF8) == 0xF0) { c &= 0x07; n = 3; }
  else { (*s)++; return '?'; }
  for (int i = 1; i <= n; i++) {
    if ((p[i] & 0xC0) != 0x80) { *s += i; return '?'; }
    c = (c << 6) | (p[i] & 0x3F);
  }
  *s += n + 1;
  return c;
}

// Number of displayed characters (code points) in a UTF-8 string.
static int utf8Len(const char* s) {
  int n = 0;
  while (*s) { utf8Next(&s); n++; }
  return n;
}

// Resolve a code point to 5 glyph columns. `font` is the classic glcdfont table.
static void glyphCols(uint32_t cp, const unsigned char* font, uint8_t out[5]) {
  int idx = -1;
  if (cp >= 0x20 && cp < 0x7F) idx = (int)cp;
  if (idx < 0) for (const auto& m : CP437_MAP) if (m.cp == cp) { idx = m.idx; break; }
  if (idx < 0) for (const auto& a : CYR_ALIAS) if (a.cp == cp) { idx = (uint8_t)a.ascii; break; }
  if (idx < 0) for (const auto& gl : EXTRA_GLYPHS) if (gl.cp == cp) { memcpy(out, gl.col, 5); return; }
  if (idx < 0) {
    // accented capitals without a glyph -> plain letter
    if      (cp >= 0xC0 && cp <= 0xC5) idx = 'A';
    else if (cp >= 0xC8 && cp <= 0xCB) idx = 'E';
    else if (cp >= 0xCC && cp <= 0xCF) idx = 'I';
    else if (cp >= 0xD2 && cp <= 0xD6) idx = 'O';
    else if (cp >= 0xD9 && cp <= 0xDC) idx = 'U';
    else idx = '?';
  }
  for (int i = 0; i < 5; i++) out[i] = font[idx * 5 + i];
}
