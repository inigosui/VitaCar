#pragma once

/* Ajustes del usuario: idioma, unidades, temperatura y reloj. Se guardan en la tarjeta y se
 * comparten con el móvil (mensaje "settings"): al conectar gana el cambio más reciente. */

#include <stdbool.h>
#include <stdint.h>

typedef enum { LANG_ES, LANG_EN, LANG_FR, LANG_DE, LANG_IT, LANG_COUNT } Lang;

typedef struct {
    int lang;           /* Lang */
    bool imperial;      /* millas y mph en vez de km y km/h */
    bool fahrenheit;
    bool clock12;       /* reloj de 12 horas (AM/PM) */
    uint32_t ts;        /* segundos desde 1970 del último cambio; 0 = valores por defecto */
} Settings;

/* Carga el archivo o, si no hay, toma idioma y reloj de la configuración de la Vita. */
void settings_init(void);
const Settings *settings(void);
/* Cambio hecho en la Vita: lo guarda y se lo manda al móvil. */
void settings_set(const Settings *s);
/* Hilo principal, una vez por frame: sincroniza con el móvil. */
void settings_poll(void);

/* Lee un mensaje "settings". Devuelve false si no trae un idioma conocido. */
struct cJSON;
bool settings_from_json(const struct cJSON *obj, Settings *s);

const char *lang_code(int lang);    /* "es", "en"… */
const char *lang_name(int lang);    /* en su propio idioma: "Español", "English"… */
int lang_from_code(const char *code);   /* -1 si no se conoce */
