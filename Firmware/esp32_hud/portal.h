/*
 * portal.h  -  look & extra fields of the WiFiManager setup portal (GC9A01 HUD)
 *
 * One "Configure" page holds everything: WiFi, display language, location and
 * timezone. Styled like the HUD itself (ink / steel / amber / ice).
 */
#pragma once
#include <Arduino.h>
#include "i18n.h"

// ---------------- CSS (appended after WiFiManager's own style) ----------------
static const char PORTAL_HEAD[] PROGMEM = R"HTML(
<meta name='viewport' content='width=device-width,initial-scale=1,viewport-fit=cover'>
<meta name='theme-color' content='#05070A'>
<style>
:root{--ink:#05070A;--card:#101822;--field:#0A1119;--line:#223040;--steel:#8597A8;--ivory:#EAF0F6;--amber:#FFB224;--ice:#35D2DE}
html,body,body.invert{background:#05070A radial-gradient(120% 60% at 50% -10%,#172433 0,#05070A 70%) no-repeat;color:var(--ivory);margin:0}
body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,Helvetica,Arial,sans-serif;padding:18px 16px 40px;-webkit-font-smoothing:antialiased}
.wrap{display:block;margin:0 auto;width:100%;max-width:440px;min-width:0}
br{display:none}
h1{font-size:1.35rem;font-weight:700;letter-spacing:.14em;margin:6px 0 2px;color:var(--ivory)}
h3{font-size:.72rem;font-weight:500;letter-spacing:.24em;text-transform:uppercase;color:var(--steel);margin:0 0 18px}
a,body.invert a{color:var(--ivory);font-weight:600}
hr{border:0;border-top:1px solid var(--line);margin:22px 0}
label{display:block;margin:14px 2px 6px;color:var(--steel);font-size:.74rem;font-weight:600;letter-spacing:.09em;text-transform:uppercase}
input,select{display:block;width:100%;margin:0;padding:13px 14px;font-size:1rem;color:var(--ivory);background:var(--field);border:1px solid var(--line);border-radius:12px;-webkit-appearance:none;appearance:none;transition:border-color .15s,box-shadow .15s}
input::placeholder{color:#55657a}
input:focus,select:focus{outline:0;border-color:var(--ice);box-shadow:0 0 0 3px rgba(53,210,222,.18)}
select{padding-right:40px;background-image:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='12' height='8'%3E%3Cpath d='M1 1l5 5 5-5' stroke='%238597A8' stroke-width='2' fill='none'/%3E%3C/svg%3E");background-repeat:no-repeat;background-position:right 15px center}
input[type=checkbox]{display:inline-block;width:18px;height:18px;padding:0;margin:12px 8px 0 2px;vertical-align:middle;-webkit-appearance:auto;appearance:auto;accent-color:var(--amber)}
label[for=showpass]{display:inline;text-transform:none;letter-spacing:0;font-size:.9rem;font-weight:400;color:var(--steel)}
button,input[type=submit]{display:block;width:100%;margin:0;border:0;border-radius:14px;background:linear-gradient(180deg,#FFC24D,#FFB224);color:#1B1305;font-size:1.05rem;font-weight:700;letter-spacing:.06em;line-height:3.1rem;box-shadow:0 8px 24px rgba(255,178,36,.22);transition-delay:0s}
button.s{background:transparent;color:var(--steel);border:1px solid var(--line);box-shadow:none;font-weight:600;line-height:2.6rem;font-size:.95rem}
form{margin:12px 0}
.msg,body.invert .msg{background:var(--card);color:var(--ivory);border:1px solid var(--line);border-left:4px solid var(--ice);border-radius:12px;padding:14px 16px;margin:16px 0}
.msg.S{border-left-color:#22E06A}.msg.D{border-left-color:#FF3B30}
/* network list */
.wrap>div:not(.msg):not(.hud):not(.row){display:flex;align-items:center;justify-content:space-between;background:var(--card);border:1px solid var(--line);border-radius:12px;padding:12px 14px;margin:8px 0}
.wrap>div>a{flex:1;color:var(--ivory)}
.q{float:none;min-width:0}
body.invert .q[role=img]{-webkit-filter:invert(1);filter:invert(1);opacity:.75}
/* sections */
.sec{display:flex;align-items:center;gap:10px;margin:26px 0 4px;color:var(--amber);font-size:.8rem;font-weight:700;letter-spacing:.18em;text-transform:uppercase}
.sec:after{content:'';flex:1;height:1px;background:var(--line)}
body.wifi form[action='wifisave']:before{content:'WiFi';display:block;margin:22px 0 2px;color:var(--amber);font-size:.8rem;font-weight:700;letter-spacing:.18em}
.hint{margin:8px 2px 0;color:var(--steel);font-size:.82rem;line-height:1.4}
.hint b{color:var(--ivory)}
.two{display:flex;gap:10px}.two>div{flex:1;min-width:0}
form[action='wifisave'] button[type=submit]{margin-top:26px}
/* home */
.hud{display:flex;justify-content:center;margin:6px 0 26px}
.face{width:150px;height:150px;border-radius:50%;background:radial-gradient(circle at 50% 40%,#16212D 0,#0A1119 70%);border:3px solid var(--line);box-shadow:0 0 0 6px #070B10,0 0 40px rgba(53,210,222,.14);display:flex;flex-direction:column;align-items:center;justify-content:center}
.face b{font:700 2.3rem/1 ui-monospace,Menlo,monospace;letter-spacing:.04em;color:var(--ivory)}
.face i{font-style:normal;margin-top:8px;font-size:.62rem;letter-spacing:.3em;color:var(--steel)}
.face s{display:block;width:70px;height:4px;border-radius:2px;margin-top:12px;background:linear-gradient(90deg,var(--ice) 60%,#1A2633 60%);text-decoration:none}
.row{display:flex;gap:10px}.row form{flex:1;margin:0}
h1,h3{font-family:inherit}
form div,.two>div{padding:0;margin:0}
form[action^='/wifi?refresh'] button,form[action='/'] button{background:transparent;color:var(--steel);border:1px solid var(--line);box-shadow:none;font-weight:600;line-height:2.6rem;font-size:.95rem}
body.wifi form[action='wifisave']:before{text-transform:uppercase}
body.wifi .wrap:before{content:'Configure';display:block;text-align:center;font-size:1.2rem;font-weight:700;letter-spacing:.14em;text-transform:uppercase;margin:6px 0 18px}
</style>
)HTML";

// ---------------- home menu (replaces the default button list) ----------------
static const char PORTAL_MENU[] PROGMEM = R"HTML(
<div class='hud'><div class='face'><b id='clk'>--:--</b><s></s><i>SETUP</i></div></div>
<form action='/wifi' method='get'><button>Configure</button></form>
<div class='row'><form action='/info' method='get'><button class='s'>Info</button></form><form action='/exit' method='get'><button class='s'>Exit</button></form></div>
<script>(function(){var d=new Date(),p=function(n){return('0'+n).slice(-2)};document.getElementById('clk').textContent=p(d.getHours())+':'+p(d.getMinutes())})()</script>
)HTML";

// ---------------- city / timezone presets ----------------
struct TzPreset   { const char* name; const char* tz; };
struct CityPreset { const char* label; const char* lat; const char* lon; const char* tz; };

static const TzPreset TZ_PRESETS[] = {
  {"Europe: Berlin, Wien, Zürich, Madrid, Paris (CET)", "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"Europe: London, Dublin (GMT)",                       "GMT0BST,M3.5.0/1,M10.5.0"},
  {"Europe: Lisboa, Porto, Canarias (WET)",              "WET0WEST,M3.5.0/1,M10.5.0"},
  {"Europe: Kyiv, Helsinki, Athens (EET)",               "EET-2EEST,M3.5.0/3,M10.5.0/4"},
  {"Europe: Istanbul (UTC+3)",                           "<+03>-3"},
  {"Russia: Moskva, Sankt-Peterburg (MSK)",              "MSK-3"},
  {"Russia: Yekaterinburg (UTC+5)",                      "<+05>-5"},
  {"Russia: Novosibirsk (UTC+7)",                        "<+07>-7"},
  {"Russia: Vladivostok (UTC+10)",                       "<+10>-10"},
  {"America: New York, Toronto (Eastern)",               "EST5EDT,M3.2.0,M11.1.0"},
  {"America: Chicago (Central)",                         "CST6CDT,M3.2.0,M11.1.0"},
  {"America: Denver (Mountain)",                         "MST7MDT,M3.2.0,M11.1.0"},
  {"America: Los Angeles (Pacific)",                     "PST8PDT,M3.2.0,M11.1.0"},
  {"América: Ciudad de México (UTC-6)",                  "CST6"},
  {"América: Bogotá, Lima (UTC-5)",                      "<-05>5"},
  {"América: Santiago de Chile",                         "<-04>4<-03>,M9.1.6/24,M4.1.6/24"},
  {"América: Buenos Aires, São Paulo, Rio (UTC-3)",      "<-03>3"},
  {"Africa: Luanda, Lagos (UTC+1)",                      "WAT-1"},
  {"Africa: Maputo (UTC+2)",                             "CAT-2"},
  {"Asia: Dubai (UTC+4)",                                "<+04>-4"},
  {"Asia: India (UTC+5:30)",                             "IST-5:30"},
  {"Asia: Tokyo (UTC+9)",                                "JST-9"},
  {"Australia: Sydney",                                  "AEST-10AEDT,M10.1.0,M4.1.0/3"},
  {"UTC",                                                "UTC0"},
};

static const CityPreset CITY_PRESETS[] = {
  {"BERLIN",          "52.5200", "13.4050",  "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"HAMBURG",         "53.5511", "9.9937",   "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"MÜNCHEN",         "48.1351", "11.5820",  "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"KÖLN",            "50.9375", "6.9603",   "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"FRANKFURT",       "50.1109", "8.6821",   "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"WIEN",            "48.2082", "16.3738",  "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"ZÜRICH",          "47.3769", "8.5417",   "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"LONDON",          "51.5074", "-0.1278",  "GMT0BST,M3.5.0/1,M10.5.0"},
  {"PARIS",           "48.8566", "2.3522",   "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"MADRID",          "40.4168", "-3.7038",  "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"BARCELONA",       "41.3874", "2.1686",   "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"LISBOA",          "38.7223", "-9.1393",  "WET0WEST,M3.5.0/1,M10.5.0"},
  {"PORTO",           "41.1579", "-8.6291",  "WET0WEST,M3.5.0/1,M10.5.0"},
  {"KYIV",            "50.4501", "30.5234",  "EET-2EEST,M3.5.0/3,M10.5.0/4"},
  {"МОСКВА",          "55.7558", "37.6173",  "MSK-3"},
  {"САНКТ-ПЕТЕРБУРГ", "59.9343", "30.3351",  "MSK-3"},
  {"NEW YORK",        "40.7128", "-74.0060", "EST5EDT,M3.2.0,M11.1.0"},
  {"LOS ANGELES",     "34.0522", "-118.2437","PST8PDT,M3.2.0,M11.1.0"},
  {"CDMX",            "19.4326", "-99.1332", "CST6"},
  {"BOGOTÁ",          "4.7110",  "-74.0721", "<-05>5"},
  {"BUENOS AIRES",    "-34.6037","-58.3816", "<-03>3"},
  {"SÃO PAULO",       "-23.5505","-46.6333", "<-03>3"},
  {"RIO DE JANEIRO",  "-22.9068","-43.1729", "<-03>3"},
};

static String htmlEsc(const char* s) {
  String o;
  for (; *s; s++) {
    if (*s == '\'') o += F("&#39;"); else if (*s == '"') o += F("&quot;");
    else if (*s == '<') o += F("&lt;"); else if (*s == '>') o += F("&gt;");
    else if (*s == '&') o += F("&amp;"); else o += *s;
  }
  return o;
}

// Hint + "Display" section with the language drop-down (writes into hidden field #lang).
static String portalDisplaySection(Lang cur, const String& savedSsid) {
  String h;
  if (savedSsid.length()) {
    h += F("<p class='hint'>Leave SSID &amp; password empty to keep <b>");
    h += htmlEsc(savedSsid.c_str());
    h += F("</b>.</p>");
  }
  h += F("<div class='sec'>Display</div>"
         "<label for='langsel'>Language &middot; Sprache &middot; Idioma &middot; Язык</label>"
         "<select id='langsel' onchange=\"document.getElementById('lang').value=this.value\">");
  for (uint8_t i = 0; i < LANG_COUNT; i++) {
    h += F("<option value='"); h += LANG_CODE[i]; h += '\'';
    if (i == cur) h += F(" selected");
    h += '>'; h += LANG_NAME[i]; h += F("</option>");
  }
  h += F("</select>");
  return h;
}

// "Location & time" section: quick city pick fills City / Lat / Lon / Timezone.
static String portalLocationSection(const char* curCity) {
  String h = F("<div class='sec'>Location &amp; time</div>"
               "<label for='citysel'>Quick pick</label><select id='citysel' onchange='pc(this)'>"
               "<option value=''>— choose a city or enter below —</option>");
  for (size_t i = 0; i < sizeof(CITY_PRESETS) / sizeof(CITY_PRESETS[0]); i++) {
    const CityPreset& c = CITY_PRESETS[i];
    h += F("<option value='"); h += htmlEsc(c.label); h += '|'; h += c.lat; h += '|'; h += c.lon; h += '|';
    h += htmlEsc(c.tz); h += '\'';
    if (strcmp(curCity, c.label) == 0) h += F(" selected");
    h += '>'; h += htmlEsc(c.label); h += F("</option>");
  }
  h += F("</select>"
         "<script>function pc(s){if(!s.value)return;var v=s.value.split('|'),g=function(i){return document.getElementById(i)};"
         "g('city').value=v[0];g('lat').value=v[1];g('lon').value=v[2];g('tz').value=v[3];"
         "var t=g('tzsel');t.value=v[3];if(t.value!==v[3])t.value='';}</script>"
         "<p class='hint'>Or type your own: the city name is only the label on the display; "
         "latitude/longitude are used for the weather.</p>");
  return h;
}

// Timezone drop-down shown right before the raw POSIX field.
static String portalTzSelect(const char* curTz) {
  String h = F("<label for='tzsel'>Timezone</label><select id='tzsel' "
               "onchange=\"if(this.value)document.getElementById('tz').value=this.value\">"
               "<option value=''>Custom (POSIX string below)</option>");
  for (size_t i = 0; i < sizeof(TZ_PRESETS) / sizeof(TZ_PRESETS[0]); i++) {
    h += F("<option value='"); h += htmlEsc(TZ_PRESETS[i].tz); h += '\'';
    if (strcmp(curTz, TZ_PRESETS[i].tz) == 0) h += F(" selected");
    h += '>'; h += htmlEsc(TZ_PRESETS[i].name); h += F("</option>");
  }
  h += F("</select>");
  return h;
}
