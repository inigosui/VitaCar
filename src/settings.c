#include "settings.h"
#include "phone.h"

#include "third_party/cjson/cJSON.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#ifdef __vita__
#include <psp2/apputil.h>
#include <psp2/system_param.h>
#endif

static const char *const CODES[LANG_COUNT] = { "es", "en", "fr", "de", "it" };
static const char *const NAMES[LANG_COUNT] = { "Español", "English", "Français", "Deutsch", "Italiano" };

static Settings g_cur;
static Uint32 g_seen_seq;
static LinkState g_last_link = LINK_NO_WIFI;

const char *lang_code(int lang)
{
    return CODES[lang >= 0 && lang < LANG_COUNT ? lang : LANG_EN];
}

const char *lang_name(int lang)
{
    return NAMES[lang >= 0 && lang < LANG_COUNT ? lang : LANG_EN];
}

int lang_from_code(const char *code)
{
    for (int i = 0; code && i < LANG_COUNT; i++) {
        if (strncmp(code, CODES[i], 2) == 0)
            return i;
    }
    return -1;
}

static void file_path(char *buf, size_t n, bool make_dir)
{
#ifdef __vita__
    if (make_dir)
        mkdir("ux0:data/VitaCar", 0777);
    snprintf(buf, n, "ux0:data/VitaCar/settings.json");
#else
    const char *home = getenv("HOME");
    char dir[200];
    snprintf(dir, sizeof(dir), "%s/.cache/vitacar", home ? home : ".");
    if (make_dir)
        mkdir(dir, 0777);
    snprintf(buf, n, "%s/settings.json", dir);
#endif
}

/* Lo mismo que el mensaje "settings" del protocolo. */
static cJSON *to_json(const Settings *s)
{
    cJSON *obj = cJSON_CreateObject();
    cJSON_AddStringToObject(obj, "t", "settings");
    cJSON_AddStringToObject(obj, "lang", lang_code(s->lang));
    cJSON_AddStringToObject(obj, "units", s->imperial ? "imperial" : "metric");
    cJSON_AddStringToObject(obj, "temp", s->fahrenheit ? "f" : "c");
    cJSON_AddNumberToObject(obj, "clock", s->clock12 ? 12 : 24);
    cJSON_AddNumberToObject(obj, "ts", s->ts);
    return obj;
}

bool settings_from_json(const cJSON *obj, Settings *s)
{
    const cJSON *lang = cJSON_GetObjectItemCaseSensitive(obj, "lang");
    const cJSON *units = cJSON_GetObjectItemCaseSensitive(obj, "units");
    const cJSON *temp = cJSON_GetObjectItemCaseSensitive(obj, "temp");
    const cJSON *clock = cJSON_GetObjectItemCaseSensitive(obj, "clock");
    const cJSON *ts = cJSON_GetObjectItemCaseSensitive(obj, "ts");
    int l = cJSON_IsString(lang) ? lang_from_code(lang->valuestring) : -1;
    if (l < 0)
        return false;
    s->lang = l;
    s->imperial = cJSON_IsString(units) && strcmp(units->valuestring, "imperial") == 0;
    s->fahrenheit = cJSON_IsString(temp) && strcmp(temp->valuestring, "f") == 0;
    s->clock12 = cJSON_IsNumber(clock) && clock->valueint == 12;
    s->ts = cJSON_IsNumber(ts) && ts->valuedouble > 0 ? (uint32_t)ts->valuedouble : 0;
    return true;
}

static void save(void)
{
    char path[256];
    file_path(path, sizeof(path), true);
    cJSON *obj = to_json(&g_cur);
    char *text = cJSON_PrintUnformatted(obj);
    cJSON_Delete(obj);
    if (!text)
        return;
    FILE *f = fopen(path, "wb");
    if (f) {
        fwrite(text, 1, strlen(text), f);
        fclose(f);
    }
    cJSON_free(text);
}

static bool load(void)
{
    char path[256], buf[512];
    file_path(path, sizeof(path), false);
    FILE *f = fopen(path, "rb");
    if (!f)
        return false;
    size_t len = fread(buf, 1, sizeof(buf), f);
    fclose(f);
    cJSON *obj = len > 0 ? cJSON_ParseWithLength(buf, len) : NULL;
    bool ok = obj && settings_from_json(obj, &g_cur);
    cJSON_Delete(obj);
    return ok;
}

static void system_defaults(void)
{
    g_cur = (Settings){ .lang = LANG_EN };
#ifdef __vita__
    SceAppUtilInitParam init = {0};
    SceAppUtilBootParam boot = {0};
    sceAppUtilInit(&init, &boot);   /* puede estar ya iniciado: da igual */
    int lang = SCE_SYSTEM_PARAM_LANG_ENGLISH_US, fmt = SCE_SYSTEM_PARAM_TIME_FORMAT_24HR;
    sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG, &lang);
    sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_TIME_FORMAT, &fmt);
    switch (lang) {
    case SCE_SYSTEM_PARAM_LANG_SPANISH: g_cur.lang = LANG_ES; break;
    case SCE_SYSTEM_PARAM_LANG_FRENCH:  g_cur.lang = LANG_FR; break;
    case SCE_SYSTEM_PARAM_LANG_GERMAN:  g_cur.lang = LANG_DE; break;
    case SCE_SYSTEM_PARAM_LANG_ITALIAN: g_cur.lang = LANG_IT; break;
    default:                            g_cur.lang = LANG_EN; break;
    }
    /* Inglés de EE. UU.: millas y Fahrenheit, como allí. */
    g_cur.imperial = g_cur.fahrenheit = lang == SCE_SYSTEM_PARAM_LANG_ENGLISH_US;
    g_cur.clock12 = fmt == SCE_SYSTEM_PARAM_TIME_FORMAT_12HR;
#else
    int l = lang_from_code(getenv("LANG"));
    g_cur.lang = l >= 0 ? l : LANG_EN;
#endif
}

void settings_init(void)
{
    if (!load())
        system_defaults();
}

const Settings *settings(void)
{
    return &g_cur;
}

static void send_mine(void)
{
    phone_send_json(to_json(&g_cur));
}

void settings_set(const Settings *s)
{
    g_cur = *s;
    g_cur.ts = (uint32_t)time(NULL);
    save();
    send_mine();
}

void settings_poll(void)
{
    const PhoneState *ps = phone_state();
    /* Al conectar, la Vita manda los suyos; el móvil ya manda los suyos con el "hello". */
    if (ps->link == LINK_CONNECTED && g_last_link != LINK_CONNECTED)
        send_mine();
    g_last_link = ps->link;

    if (ps->settings_seq == g_seen_seq)
        return;
    g_seen_seq = ps->settings_seq;
    const Settings *r = &ps->settings;
    bool differ = r->lang != g_cur.lang || r->imperial != g_cur.imperial ||
                  r->fahrenheit != g_cur.fahrenheit || r->clock12 != g_cur.clock12;
    /* Gana el más reciente; si empatan (p. ej. los dos sin tocar), el del móvil. */
    if (r->ts > g_cur.ts || (r->ts == g_cur.ts && differ)) {
        g_cur = *r;
        save();
    } else if (r->ts < g_cur.ts) {
        send_mine();
    }
}
