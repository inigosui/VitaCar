// Pantalla del puente: varias páginas que se cambian con el botón BOOT o desde la Vita.
#pragma once
#include <Arduino.h>

enum DisplayPage { PAGE_SPEED, PAGE_STATUS, PAGE_SONG, PAGE_COUNT };

struct DisplayState {
    bool vita_connected = false;
    String vita_ip;
    String iphone;        // estado del iPhone
    bool iphone_ok = false;
    String title;         // canción ("" si no suena nada)
    String artist;
    bool playing = false;
    uint32_t pos_s = 0;   // segundos de la canción
    uint32_t dur_s = 0;
    String last_notif;
    String call;          // "" si no hay llamada
    int speed_kmh = -1;   // -1 = sin GPS
};

// Textos de la pantalla en el idioma que manda la Vita (sin tildes: la fuente no las tiene).
enum Text {
    T_PAGE_SPEED, T_PAGE_STATUS, T_PAGE_MUSIC, T_VITA_CONNECTED, T_VITA_WAITING, T_MUSIC, T_NOTIF,
    T_NO_GPS, T_NOTHING, T_CALL_ACTIVE, T_CALL, T_IPH_OFF, T_IPH_CONNECTING, T_IPH_CONNECTED, T_COUNT
};
const char *txt(Text t);

void display_begin();
// Ajustes de la Vita: idioma ("es", "en", "fr", "de", "it") y millas. Se guardan para el próximo arranque.
void display_set_settings(const char *lang, bool imperial);
// Redibuja solo lo que ha cambiado desde la última vez.
void display_update(const DisplayState &s);
// Pasa a la página siguiente (delta 1) o anterior (-1); se guarda para el próximo arranque.
void display_step_page(int delta);
DisplayPage display_page();
