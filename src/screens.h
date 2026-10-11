#pragma once

#include "app.h"

void screens_update(App *app, float dt);
void screens_draw(App *app);
void screens_input(App *app, InputAction action);
void screens_touch(App *app, float x, float y);
/* Dedo moviéndose: (dx, dy) es lo que se ha movido desde el último aviso. */
void screens_drag(App *app, float x, float y, float dx, float dy);
/* Arrastre del dedo de (x, y) con desplazamiento (dx, dy). */
void screens_swipe(App *app, float x, float y, float dx, float dy);
