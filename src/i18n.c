#include "i18n.h"
#include "settings.h"

#include <math.h>
#include <stdio.h>

static const char *const STRINGS[S_COUNT][LANG_COUNT] = {
#define X(id, es, en, fr, de, it) [id] = { es, en, fr, de, it },
#include "i18n_strings.h"
#undef X
};

static const char *const MONTHS[LANG_COUNT][12] = {
    { "enero", "febrero", "marzo", "abril", "mayo", "junio",
      "julio", "agosto", "septiembre", "octubre", "noviembre", "diciembre" },
    { "January", "February", "March", "April", "May", "June",
      "July", "August", "September", "October", "November", "December" },
    { "janvier", "février", "mars", "avril", "mai", "juin",
      "juillet", "août", "septembre", "octobre", "novembre", "décembre" },
    { "Januar", "Februar", "März", "April", "Mai", "Juni",
      "Juli", "August", "September", "Oktober", "November", "Dezember" },
    { "gennaio", "febbraio", "marzo", "aprile", "maggio", "giugno",
      "luglio", "agosto", "settembre", "ottobre", "novembre", "dicembre" },
};

static const char *const MONTHS_SHORT[LANG_COUNT][12] = {
    { "ene", "feb", "mar", "abr", "may", "jun", "jul", "ago", "sep", "oct", "nov", "dic" },
    { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" },
    { "janv.", "févr.", "mars", "avr.", "mai", "juin", "juil.", "août", "sept.", "oct.", "nov.", "déc." },
    { "Jan.", "Feb.", "März", "Apr.", "Mai", "Juni", "Juli", "Aug.", "Sep.", "Okt.", "Nov.", "Dez." },
    { "gen", "feb", "mar", "apr", "mag", "giu", "lug", "ago", "set", "ott", "nov", "dic" },
};

static const char *const WEEKDAYS[LANG_COUNT][7] = {
    { "Lunes", "Martes", "Miércoles", "Jueves", "Viernes", "Sábado", "Domingo" },
    { "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday" },
    { "Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi", "Dimanche" },
    { "Montag", "Dienstag", "Mittwoch", "Donnerstag", "Freitag", "Samstag", "Sonntag" },
    { "Lunedì", "Martedì", "Mercoledì", "Giovedì", "Venerdì", "Sabato", "Domenica" },
};

static const char *const WEEKDAYS_SHORT[LANG_COUNT][7] = {
    { "Lun", "Mar", "Mié", "Jue", "Vie", "Sáb", "Dom" },
    { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" },
    { "Lun", "Mar", "Mer", "Jeu", "Ven", "Sam", "Dim" },
    { "Mo", "Di", "Mi", "Do", "Fr", "Sa", "So" },
    { "Lun", "Mar", "Mer", "Gio", "Ven", "Sab", "Dom" },
};

static const char *const WEEKDAY_LETTERS[LANG_COUNT][7] = {
    { "L", "M", "X", "J", "V", "S", "D" },
    { "M", "T", "W", "T", "F", "S", "S" },
    { "L", "M", "M", "J", "V", "S", "D" },
    { "M", "D", "M", "D", "F", "S", "S" },
    { "L", "M", "M", "G", "V", "S", "D" },
};

static int lang(void)
{
    int l = settings()->lang;
    return l >= 0 && l < LANG_COUNT ? l : LANG_EN;
}

const char *tr(StrId id)
{
    if ((unsigned)id >= S_COUNT)
        return "";
    const char *s = STRINGS[id][lang()];
    return s ? s : STRINGS[id][LANG_EN];
}

/* ---------- Fechas ---------- */

static int clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

const char *month_name(int month)
{
    return MONTHS[lang()][clamp(month, 1, 12) - 1];
}

const char *weekday_name(int weekday)
{
    return WEEKDAYS[lang()][clamp(weekday, 0, 6)];
}

const char *weekday_letter(int weekday)
{
    return WEEKDAY_LETTERS[lang()][clamp(weekday, 0, 6)];
}

void fmt_month_year(char *buf, size_t n, int month, int year)
{
    snprintf(buf, n, "%s %d", month_name(month), year);
    if (buf[0] >= 'a' && buf[0] <= 'z')
        buf[0] -= 'a' - 'A';
}

void fmt_long_date(char *buf, size_t n, int weekday, int day, int month)
{
    const char *wd = weekday_name(weekday), *m = month_name(month);
    switch (lang()) {
    case LANG_ES: snprintf(buf, n, "%s, %d de %s", wd, day, m); break;
    case LANG_EN: snprintf(buf, n, "%s, %s %d", wd, m, day); break;
    case LANG_DE: snprintf(buf, n, "%s, %d. %s", wd, day, m); break;
    default:      snprintf(buf, n, "%s %d %s", wd, day, m); break;
    }
}

void fmt_short_date(char *buf, size_t n, int weekday, int day, int month)
{
    const char *wd = WEEKDAYS_SHORT[lang()][clamp(weekday, 0, 6)];
    const char *m = MONTHS_SHORT[lang()][clamp(month, 1, 12) - 1];
    switch (lang()) {
    case LANG_EN: snprintf(buf, n, "%s, %s %d", wd, m, day); break;
    case LANG_DE: snprintf(buf, n, "%s, %d. %s", wd, day, m); break;
    default:      snprintf(buf, n, "%s %d %s", wd, day, m); break;
    }
}

/* ---------- Horas ---------- */

void fmt_clock(char *buf, size_t n, int hour, int minute, int am_pm)
{
    if (!settings()->clock12) {
        snprintf(buf, n, "%d:%02d", hour, minute);
        return;
    }
    int h12 = hour % 12 == 0 ? 12 : hour % 12;
    if (am_pm)
        snprintf(buf, n, "%d:%02d %s", h12, minute, hour < 12 ? "AM" : "PM");
    else
        snprintf(buf, n, "%d:%02d", h12, minute);
}

void fmt_hhmm(char *buf, size_t n, const char *hhmm)
{
    int h, m;
    if (hhmm && sscanf(hhmm, "%d:%d", &h, &m) == 2 && h >= 0 && h < 24 && m >= 0 && m < 60)
        fmt_clock(buf, n, h, m, 1);
    else
        snprintf(buf, n, "%s", hhmm ? hhmm : "");
}

/* ---------- Unidades ---------- */

#define M_PER_MILE  1609.344f
#define FT_PER_M    3.28084f

int speed_value(float mps)
{
    return (int)lroundf(mps * (settings()->imperial ? 3600.0f / M_PER_MILE : 3.6f));
}

const char *speed_unit(void)
{
    return settings()->imperial ? "mph" : "km/h";
}

/* Un decimal con la coma o el punto de cada idioma. */
static void one_decimal(char *buf, size_t n, float v, const char *unit)
{
    int tenths = (int)lroundf(v * 10);
    snprintf(buf, n, "%d%c%d %s", tenths / 10, lang() == LANG_EN ? '.' : ',', tenths % 10, unit);
}

void fmt_distance(char *buf, size_t n, float m)
{
    if (settings()->imperial) {
        float mi = m / M_PER_MILE;
        if (mi < 0.1f)
            snprintf(buf, n, "%d ft", (int)lroundf(m * FT_PER_M / 50) * 50);
        else if (mi < 100)
            one_decimal(buf, n, mi, "mi");
        else
            snprintf(buf, n, "%d mi", (int)lroundf(mi));
        return;
    }
    if (m < 1000)
        snprintf(buf, n, "%d m", (int)lroundf(m / 10) * 10);
    else if (m < 100000)
        one_decimal(buf, n, m / 1000, "km");
    else
        snprintf(buf, n, "%d km", (int)lroundf(m / 1000));
}

void fmt_duration(char *buf, size_t n, float s)
{
    int min = (int)lroundf(s / 60);
    if (min < 1)
        min = 1;
    if (min < 60)
        snprintf(buf, n, "%d min", min);
    else
        snprintf(buf, n, "%d h %02d min", min / 60, min % 60);
}

int temp_value(float c)
{
    return (int)lroundf(settings()->fahrenheit ? c * 9 / 5 + 32 : c);
}
