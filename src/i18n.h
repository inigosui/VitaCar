#pragma once

/* Traducciones y formatos (fechas, horas, unidades) según los ajustes del usuario. */

#include <stddef.h>

typedef enum {
#define X(id, es, en, fr, de, it) id,
#include "i18n_strings.h"
#undef X
    S_COUNT
} StrId;

/* Texto en el idioma elegido. */
const char *tr(StrId id);

/* Fechas. month 1..12; weekday 0 = lunes … 6 = domingo. */
const char *month_name(int month);
const char *weekday_name(int weekday);
const char *weekday_letter(int weekday);   /* cabecera del calendario */
void fmt_month_year(char *buf, size_t n, int month, int year);        /* "Octubre 2026" */
void fmt_long_date(char *buf, size_t n, int weekday, int day, int month); /* "Lunes, 11 de octubre" */
void fmt_short_date(char *buf, size_t n, int weekday, int day, int month); /* "Lun 11 oct" */

/* Horas en 24 h o 12 h. Sin am_pm, la de 12 h va sin "AM"/"PM" (barra lateral). */
void fmt_clock(char *buf, size_t n, int hour, int minute, int am_pm);
/* Convierte una hora "HH:mm" que manda el móvil. Si no se entiende, la copia tal cual. */
void fmt_hhmm(char *buf, size_t n, const char *hhmm);

/* Unidades. */
int speed_value(float mps);                 /* km/h o mph, redondeado */
const char *speed_unit(void);               /* "km/h" o "mph" */
void fmt_distance(char *buf, size_t n, float meters);
void fmt_duration(char *buf, size_t n, float seconds);
int temp_value(float celsius);              /* °C o °F, redondeado */
