// Weather screen for the Custom Widgets screensaver.
//
// Any custom widget whose label starts with "WEATHER" is drawn with this layout
// instead of plain text. Text after the word is the place name, e.g. "WEATHER Joburg".
// The widget URL must be an Open-Meteo forecast request, see WEATHER.md.
//
// Include after tft and the c_* theme colours are declared.
#ifndef WEATHER_H
#define WEATHER_H

#define WX_MIN_INTERVAL 600   // Open-Meteo updates every 15 min, so don't ask more often than 10

#define WX_SUN    0xFE60
#define WX_MOON   0xE71C
#define WX_CLOUD  0xCE79
#define WX_DARK   0x7BEF
#define WX_STORM  0x4A8B   // storm clouds, clearly darker than rain clouds on the real panel
#define WX_RAIN   0x4D7F
#define WX_SNOW   0xFFFF
#define WX_BOLT   0xFFE0
#define WX_TRACK  0x2945
#define WX_SUB    0xAD55   // secondary text, brighter than c_dim so it reads from a distance

enum WxKind { WX_K_CLEAR, WX_K_PARTLY, WX_K_CLOUD, WX_K_FOG, WX_K_DRIZZLE, WX_K_RAIN, WX_K_SHOWER, WX_K_SNOW, WX_K_STORM };

// WMO weather codes, as used by Open-Meteo
static WxKind wx_kind(int code) {
  if (code <= 1) return WX_K_CLEAR;
  if (code == 2) return WX_K_PARTLY;
  if (code == 3) return WX_K_CLOUD;
  if (code == 45 || code == 48) return WX_K_FOG;
  if (code >= 51 && code <= 57) return WX_K_DRIZZLE;
  if (code >= 61 && code <= 67) return WX_K_RAIN;
  if (code >= 71 && code <= 77) return WX_K_SNOW;
  if (code >= 80 && code <= 82) return WX_K_SHOWER;
  if (code == 85 || code == 86) return WX_K_SNOW;
  if (code >= 95) return WX_K_STORM;
  return WX_K_CLOUD;
}

static const char* wx_text(int code) {
  switch (code) {
    case 0:  return "Clear";
    case 1:  return "Mostly clear";
    case 2:  return "Partly cloudy";
    case 3:  return "Overcast";
    case 45: case 48: return "Fog";
    case 51: case 53: case 55: return "Drizzle";
    case 56: case 57: return "Icy drizzle";
    case 61: return "Light rain";
    case 63: return "Rain";
    case 65: return "Heavy rain";
    case 66: case 67: return "Freezing rain";
    case 71: return "Light snow";
    case 73: return "Snow";
    case 75: return "Heavy snow";
    case 77: return "Snow grains";
    case 80: return "Light showers";
    case 81: return "Showers";
    case 82: return "Heavy showers";
    case 85: case 86: return "Snow showers";
    case 95: return "Thunderstorm";
    case 96: case 99: return "Storm with hail";
  }
  return "Unknown";
}

static bool wx_is_weather(const String& label) {
  return strncasecmp(label.c_str(), "WEATHER", 7) == 0;
}

static String wx_place(const String& label) {
  const char* p = label.c_str() + 7;
  while (*p == ' ' || *p == ':' || *p == '-') p++;
  return *p ? String(p) : String("Weather");
}

// "2026-12-28" -> "Mon"
static const char* wx_day(const char* d) {
  static const char* names[] = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
  static const int t[] = {0,3,2,5,0,3,5,1,4,6,2,4};
  int y, m, day;
  if (!d || sscanf(d, "%d-%d-%d", &y, &m, &day) != 3 || m < 1 || m > 12) return "--";
  if (m < 3) y--;
  return names[(y + y/4 - y/100 + y/400 + t[m-1] + day) % 7];
}

static String wx_num(JsonVariant v) {
  if (v.isNull()) return String("--");
  return String((int)lroundf(v.as<float>()));
}

// ─── Icons ── drawn from shapes on a 100x100 design grid, scaled to any size

static void wx_sun(TFT_eSPI& g, float s, float cx, float cy, float r) {
  for (int i = 0; i < 8; i++) {
    float a = i * (float)PI / 4;
    float ca = cosf(a), sa = sinf(a);
    g.drawWideLine((cx + ca*r*1.4f)*s, (cy + sa*r*1.4f)*s, (cx + ca*r*1.8f)*s, (cy + sa*r*1.8f)*s, 6*s, WX_SUN);
  }
  g.fillSmoothCircle(cx*s, cy*s, r*s, WX_SUN);
}

static void wx_moon(TFT_eSPI& g, float s, float cx, float cy, float r) {
  g.fillSmoothCircle(cx*s, cy*s, r*s, WX_MOON);
  g.fillSmoothCircle((cx + r*0.45f)*s, (cy - r*0.35f)*s, r*0.82f*s, c_bg);
}

static void wx_cloud(TFT_eSPI& g, float s, float dy, uint16_t col) {
  g.fillSmoothCircle(30*s, (58+dy)*s, 17*s, col);
  g.fillSmoothCircle(51*s, (46+dy)*s, 23*s, col);
  g.fillSmoothCircle(73*s, (57+dy)*s, 18*s, col);
  g.fillRect(30*s, (55+dy)*s, 43*s, 20*s, col);
}

static void wx_icon(TFT_eSPI& g, int size, WxKind k, bool day) {
  float s = size / 100.0f;
  switch (k) {
    case WX_K_CLEAR:
      if (day) wx_sun(g, s, 50, 50, 25); else wx_moon(g, s, 50, 50, 33);
      break;
    case WX_K_PARTLY:
      if (day) wx_sun(g, s, 66, 32, 17); else wx_moon(g, s, 66, 30, 23);
      wx_cloud(g, s, 14, WX_CLOUD);
      break;
    case WX_K_CLOUD:
      wx_cloud(g, s, 4, WX_CLOUD);
      break;
    case WX_K_FOG:
      wx_cloud(g, s, -14, WX_CLOUD);
      for (int i = 0; i < 3; i++) g.drawWideLine((18+i*6)*s, (72+i*11)*s, (82-i*6)*s, (72+i*11)*s, 5*s, WX_DARK);
      break;
    case WX_K_DRIZZLE:
      wx_cloud(g, s, -12, WX_CLOUD);
      for (int i = 0; i < 3; i++) g.drawWideLine((33+i*18)*s, 74*s, (30+i*18)*s, 82*s, 5*s, WX_RAIN);
      break;
    case WX_K_SHOWER:
      if (day) wx_sun(g, s, 70, 26, 14); else wx_moon(g, s, 70, 22, 19);
      // fall through
    case WX_K_RAIN:
      wx_cloud(g, s, k == WX_K_SHOWER ? -4 : -12, k == WX_K_SHOWER ? WX_CLOUD : WX_DARK);
      for (int i = 0; i < 3; i++) g.drawWideLine((35+i*18)*s, 77*s, (28+i*18)*s, 94*s, 6*s, WX_RAIN);
      break;
    case WX_K_SNOW:
      wx_cloud(g, s, -12, WX_CLOUD);
      for (int i = 0; i < 3; i++) g.fillSmoothCircle((32+i*19)*s, (i == 1 ? 89 : 77)*s, max(2.0f, 5*s), WX_SNOW);
      break;
    case WX_K_STORM:
      wx_cloud(g, s, -12, WX_STORM);
      g.fillTriangle(54*s, 56*s, 38*s, 80*s, 52*s, 80*s, WX_BOLT);
      g.fillTriangle(48*s, 74*s, 63*s, 74*s, 44*s, 98*s, WX_BOLT);
      break;
  }
}

// Draws through a sprite so edges blend properly and nothing flickers
static void wx_push_icon(int x, int y, int size, int code, bool day) {
  TFT_eSprite spr(&tft);
  spr.setColorDepth(16);
  if (!spr.createSprite(size, size)) return;
  spr.fillSprite(c_bg);
  wx_icon(spr, size, wx_kind(code), day);
  spr.pushSprite(x, y);
  spr.deleteSprite();
}

static void wx_drop(int x, int y, uint16_t col) {
  tft.fillTriangle(x, y, x - 5, y + 10, x + 5, y + 10, col);
  tft.fillCircle(x, y + 11, 5, col);
}

static void wx_reset_font() {
  tft.setFreeFont(nullptr);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
}

static void wx_message(const String& place, const char* msg) {
  tft.fillScreen(c_bg);
  tft.setTextSize(1);
  tft.setTextColor(c_acc, c_bg);
  tft.setFreeFont(&FreeSans9pt7b);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(place, 10, 6);
  tft.setTextColor(c_dim, c_bg);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(msg, 160, 120);
  wx_reset_font();
}

// Time at the forecast location, "" if the clock isn't set yet. Open-Meteo sends the
// place's current UTC offset (daylight saving included) when the URL has timezone=auto.
static String wx_clock(time_t utc, long offset) {
  if (utc < 1600000000) return String("");
  time_t local = utc + offset;
  struct tm t;
  gmtime_r(&local, &t);
  char buf[6];
  strftime(buf, sizeof(buf), "%H:%M", &t);
  return String(buf);
}

// utc: current time, or 0 if unknown. stale: data is old because updates are failing.
static void wx_draw(const String& label, const String& json, time_t utc, bool stale, int idx, int count) {
  String place = wx_place(label);
  if (json.length() == 0) { wx_message(place, "Waiting for weather..."); return; }
  JsonDocument doc;
  if (deserializeJson(doc, json)) { wx_message(place, "Could not read weather data"); return; }
  JsonObject cur = doc["current"], daily = doc["daily"];
  if (cur.isNull() || daily.isNull()) { wx_message(place, "Check the widget URL"); return; }

  tft.fillScreen(c_bg);
  tft.setTextSize(1);

  // Header
  tft.setFreeFont(&FreeSans9pt7b);
  tft.setTextColor(c_acc, c_bg);
  tft.setTextDatum(TL_DATUM);
  while (place.length() > 1 && tft.textWidth(place) > 170) place.remove(place.length() - 1);
  tft.drawString(place, 10, 5);
  tft.setTextDatum(TR_DATUM);
  if (stale) { tft.setTextColor(TFT_ORANGE, c_bg); tft.drawString("offline", 310, 5); }
  else       { tft.setTextColor(c_txt, c_bg);      tft.drawString(wx_clock(utc, doc["utc_offset_seconds"] | 0L), 310, 5); }
  if (count > 1) for (int i = 0; i < count; i++) tft.fillCircle(192 + i*8, 12, 2, i == idx ? c_acc : c_dim);
  tft.drawFastHLine(0, 24, 320, c_acc);

  // Now
  int code = cur["weather_code"] | -1;
  wx_push_icon(12, 30, 84, code, (cur["is_day"] | 1) != 0);

  String t = wx_num(cur["temperature_2m"]);
  tft.setFreeFont(&FreeSansBold24pt7b);
  tft.setTextColor(c_txt, c_bg);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(t, 108, 34);
  int tx = 108 + tft.textWidth(t) + 8;
  tft.drawCircle(tx, 39, 5, c_txt);
  tft.drawCircle(tx, 39, 4, c_txt);

  tft.setFreeFont(&FreeSans9pt7b);
  tft.setTextDatum(TR_DATUM);
  tft.drawString("High " + wx_num(daily["temperature_2m_max"][0]), 310, 36);
  tft.setTextColor(WX_SUB, c_bg);
  tft.drawString("Low " + wx_num(daily["temperature_2m_min"][0]), 310, 57);

  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(c_txt, c_bg);
  tft.setFreeFont(&FreeSans12pt7b);
  tft.drawString(wx_text(code), 108, 78);

  tft.setFreeFont(nullptr);
  tft.setTextColor(WX_SUB, c_bg);
  tft.drawString("Feels " + wx_num(cur["apparent_temperature"]) + "   Wind " + wx_num(cur["wind_speed_10m"]) + " km/h", 108, 102, 2);

  // Rain today
  JsonVariant rv = daily["precipitation_probability_max"][0];
  int rain = rv.isNull() ? 0 : constrain(rv.as<int>(), 0, 100);
  wx_drop(22, 125, WX_RAIN);
  tft.setTextColor(c_txt, c_bg);
  tft.drawString("Rain today", 36, 126, 2);
  tft.fillRoundRect(108, 130, 142, 8, 4, WX_TRACK);
  if (rain > 0) tft.fillRoundRect(108, 130, max(8, 142 * rain / 100), 8, 4, WX_RAIN);
  tft.setFreeFont(&FreeSansBold9pt7b);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(WX_RAIN, c_bg);
  tft.drawString(wx_num(rv) + "%", 310, 127);

  // Next three days
  tft.drawFastHLine(10, 150, 300, WX_TRACK);
  for (int i = 1; i <= 3; i++) {
    int x = (i - 1) * 106 + 4;
    if (i > 1) tft.drawFastVLine(x - 1, 158, 76, WX_TRACK);
    tft.setTextDatum(TL_DATUM);
    tft.setFreeFont(&FreeSans9pt7b);
    tft.setTextColor(c_acc, c_bg);
    tft.drawString(wx_day(daily["time"][i] | ""), x + 8, 157);
    wx_push_icon(x + 4, 180, 48, daily["weather_code"][i] | -1, true);

    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(WX_RAIN, c_bg);
    tft.drawString(wx_num(daily["precipitation_probability_max"][i]) + "%", x + 98, 157);
    tft.setTextColor(c_txt, c_bg);
    tft.setFreeFont(&FreeSansBold12pt7b);
    tft.drawString(wx_num(daily["temperature_2m_max"][i]), x + 98, 184);
    tft.setTextColor(WX_SUB, c_bg);
    tft.setFreeFont(&FreeSans9pt7b);
    tft.drawString(wx_num(daily["temperature_2m_min"][i]), x + 98, 211);
  }
  wx_reset_font();
}

#endif
