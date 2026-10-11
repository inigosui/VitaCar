/* Pantallas informativas: Tiempo y Ajustes. */

#include "screens_internal.h"
#include "audio.h"
#include "sysinfo.h"

#include <math.h>
#include <stdio.h>

/* ---------- Tiempo ---------- */

/* Códigos meteorológicos WMO que devuelve Open-Meteo. */
const char *weather_text(int code)
{
    if (code == 0) return tr(S_WX_CLEAR);
    if (code <= 2) return tr(S_WX_PARTLY);
    if (code == 3) return tr(S_WX_CLOUDY);
    if (code <= 48) return tr(S_WX_FOG);
    if (code <= 57) return tr(S_WX_DRIZZLE);
    if (code <= 67) return tr(S_WX_RAIN);
    if (code <= 77) return tr(S_WX_SNOW);
    if (code <= 82) return tr(S_WX_SHOWERS);
    if (code <= 86) return tr(S_WX_SNOW_SHOWERS);
    return tr(S_WX_STORM);
}

IconId weather_icon(int code)
{
    if (code <= 2) return ICON_WEATHER;
    if (code <= 48) return ICON_CLOUD;
    return ICON_RAIN;
}

void weather_draw(App *app)
{
    (void)app;
    const PhoneState *ps = phone_state();
    float cx = CONTENT_X + CONTENT_W / 2.0f;
    SDL_Color accent = APPS[APP_WEATHER].color;

    if (!ps->weather_valid) {
        icon_tile(ICON_WEATHER, cx, 190, 140, accent);
        ui_text(FONT_TITLE, tr(S_APP_WEATHER), cx, 286, COL_TEXT, ALIGN_CENTER);
        ui_text(FONT_BODY, tr(phone_is_bridge() ? S_WX_BRIDGE : ps->link == LINK_CONNECTED ? S_WX_WAITING : S_WX_CONNECT),
                cx, 338, COL_TEXT_DIM, ALIGN_CENTER);
        hint_bar(tr(S_HINT_HOME));
        return;
    }

    char buf[32];
    icon_tile(weather_icon(ps->weather_code), CONTENT_X + 230, 230, 200, accent);
    float tx = CONTENT_X + 400;
    ui_text_fit(FONT_BODY, ps->place[0] ? ps->place : tr(S_WX_YOUR_PLACE), tx, 112, CONTENT_W - 440, COL_TEXT_DIM, ALIGN_LEFT);
    snprintf(buf, sizeof(buf), "%d°", temp_value(ps->temp));
    ui_text(FONT_HUGE, buf, tx - 4, 136, COL_TEXT, ALIGN_LEFT);
    ui_text(FONT_TITLE, weather_text(ps->weather_code), tx, 258, COL_TEXT, ALIGN_LEFT);
    snprintf(buf, sizeof(buf), tr(S_WX_MAX_MIN), temp_value(ps->temp_max), temp_value(ps->temp_min));
    ui_text(FONT_BODY, buf, tx, 310, COL_TEXT_DIM, ALIGN_LEFT);
    hint_bar(tr(S_HINT_WEATHER));
}

/* ---------- Ajustes ---------- */

/* Izquierda: lo que se puede cambiar (se comparte con el móvil). Derecha: estado. */
#define SET_X       (CONTENT_X + 32)
#define SET_W       420
#define SET_Y       112
#define SET_ROW_H   76
#define OPT_COUNT   4       /* más "Pantalla de la placa" si está conectado el puente del iPhone */
#define STAT_X      (SET_X + SET_W + 24)
#define STAT_W      (SCREEN_W - 32 - STAT_X)
#define STAT_ROW_H  74

static int option_count(void)
{
    return phone_is_bridge() && phone_state()->bridge_page >= 0 ? OPT_COUNT + 1 : OPT_COUNT;
}

static const char *option_value(const Settings *s, int i)
{
    static const StrId PAGES[] = { S_BRIDGE_SPEED, S_BRIDGE_STATUS, S_APP_MUSIC };
    switch (i) {
    case 4:  return tr(PAGES[phone_state()->bridge_page]);
    case 0:  return lang_name(s->lang);
    case 1:  return tr(s->imperial ? S_SET_IMPERIAL : S_SET_METRIC);
    case 2:  return s->fahrenheit ? "Fahrenheit (°F)" : "Celsius (°C)";
    default: return tr(s->clock12 ? S_SET_12H : S_SET_24H);
    }
}

static void change_option(int i, int dir)
{
    if (i == OPT_COUNT) {
        phone_bridge_screen(dir);   /* lo guarda el puente y avisa de la página nueva */
        return;
    }
    Settings s = *settings();
    switch (i) {
    case 0:  s.lang = (s.lang + dir + LANG_COUNT) % LANG_COUNT; break;
    case 1:  s.imperial = !s.imperial; break;
    case 2:  s.fahrenheit = !s.fahrenheit; break;
    default: s.clock12 = !s.clock12; break;
    }
    settings_set(&s);
}

static void draw_option(int i, const char *label, const char *value, bool focused)
{
    float y = SET_Y + i * SET_ROW_H, h = SET_ROW_H - 12;
    if (focused)
        ui_fill_round_rect(SET_X - 4, y - 4, SET_W + 8, h + 8, 20, COL_WHITE);
    ui_fill_round_rect(SET_X, y, SET_W, h, 16, COL_PANEL);
    ui_text(FONT_SMALL, label, SET_X + 20, y + 8, COL_TEXT_DIM, ALIGN_LEFT);
    /* ‹ valor › : tocar a la izquierda va hacia atrás y a la derecha hacia delante. */
    float vy = y + 32, ax = SET_X + SET_W - 30;
    ui_fill_triangle(SET_X + 22, vy + 14, SET_X + 32, vy + 6, SET_X + 32, vy + 22, COL_TEXT_DIM);
    ui_fill_triangle(ax + 10, vy + 14, ax, vy + 6, ax, vy + 22, COL_TEXT_DIM);
    ui_text_fit(FONT_BODY, value, SET_X + SET_W / 2.0f, vy - 2, SET_W - 100, COL_TEXT, ALIGN_CENTER);
}

static void draw_status_row(int i, const char *label, const char *value)
{
    float y = SET_Y + i * STAT_ROW_H, h = STAT_ROW_H - 10;
    ui_fill_round_rect(STAT_X, y, STAT_W, h, 14, COL_PANEL);
    ui_text_fit(FONT_SMALL, label, STAT_X + 18, y + 6, STAT_W - 36, COL_TEXT_DIM, ALIGN_LEFT);
    ui_text_fit(FONT_LABEL, value, STAT_X + 18, y + 30, STAT_W - 36, COL_TEXT, ALIGN_LEFT);
}

void settings_draw(App *app)
{
    const PhoneState *ps = phone_state();
    const Settings *s = settings();

    ui_text(FONT_TITLE, tr(S_APP_SETTINGS), SET_X, 30, COL_TEXT, ALIGN_LEFT);
    ui_text_fit(FONT_SMALL, tr(S_SET_SYNC_NOTE), STAT_X + STAT_W, 52, STAT_W, COL_TEXT_DIM, ALIGN_RIGHT);

    const StrId labels[OPT_COUNT + 1] = { S_SET_LANGUAGE, S_SET_UNITS, S_SET_TEMP, S_SET_CLOCK, S_SET_BRIDGE_SCREEN };
    if (app->settings_focus >= option_count())
        app->settings_focus = option_count() - 1;
    for (int i = 0; i < option_count(); i++)
        draw_option(i, tr(labels[i]), option_value(s, i), i == app->settings_focus);

    char battery[48], phone[96];
    snprintf(battery, sizeof(battery), "%d%%%s", sys_battery_percent(),
             sys_battery_charging() ? tr(S_CHARGING) : "");
    if (ps->link == LINK_CONNECTED)
        snprintf(phone, sizeof(phone), "%s", ps->phone_name[0] ? ps->phone_name : tr(S_CONNECTED));
    else
        snprintf(phone, sizeof(phone), "%s", tr(ps->link == LINK_SEARCHING ? S_SEARCHING : S_NO_WIFI));
    const char *sound = tr(!ps->audio_active ? S_SET_SOUND_PHONE : audio_playing() ? S_SET_SOUND_VITA : S_SET_SOUND_LOADING);

    draw_status_row(0, tr(S_SET_VITA_BATTERY), battery);
    draw_status_row(1, tr(S_PHONE), phone);
    draw_status_row(2, tr(S_SET_SOUND), sound);
    draw_status_row(3, tr(S_WIFI_NETWORK), ps->ssid[0] ? ps->ssid : "—");
    draw_status_row(4, tr(S_SET_VERSION), APP_VERSION);

    hint_bar(tr(S_HINT_SETTINGS));
}

bool settings_input(App *app, InputAction action)
{
    int *f = &app->settings_focus;
    switch (action) {
    case IN_UP:      if (*f > 0) (*f)--; return true;
    case IN_DOWN:    if (*f < option_count() - 1) (*f)++; return true;
    case IN_LEFT:    if (*f < option_count()) change_option(*f, -1); return true;
    case IN_RIGHT:
    case IN_CONFIRM: if (*f < option_count()) change_option(*f, 1); return true;
    default:         return false;
    }
}

void settings_touch(App *app, float x, float y)
{
    for (int i = 0; i < option_count(); i++) {
        float ry = SET_Y + i * SET_ROW_H;
        if (hit_rect(x, y, SET_X, ry, SET_W, SET_ROW_H - 12)) {
            app->settings_focus = i;
            change_option(i, x < SET_X + SET_W / 3.0f ? -1 : 1);
            return;
        }
    }
}
