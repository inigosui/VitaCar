#include "screens_internal.h"

#include <stdio.h>

#define HANGUP_Y  320
#define HANGUP_R  56

static void draw_active_call(const PhoneState *ps)
{
    float cx = CONTENT_X + CONTENT_W / 2.0f;
    char buf[16];
    Uint32 secs = (SDL_GetTicks() - ps->call_since) / 1000;
    snprintf(buf, sizeof(buf), "%u:%02u", (unsigned)(secs / 60), (unsigned)(secs % 60));

    ui_text(FONT_BODY, tr(S_CALL_IN_CALL), cx, 70, COL_GREEN, ALIGN_CENTER);
    /* En llamadas salientes Android no da el número. */
    const char *who = ps->call_name[0] ? ps->call_name : ps->call_number[0] ? ps->call_number : tr(S_CALL_ONGOING);
    ui_text_fit(FONT_TITLE, who, cx, 130, CONTENT_W - 80, COL_TEXT, ALIGN_CENTER);
    ui_text(FONT_BODY, buf, cx, 190, COL_TEXT_DIM, ALIGN_CENTER);

    ui_fill_circle(cx, HANGUP_Y, HANGUP_R + 7, COL_WHITE);
    ui_fill_circle(cx, HANGUP_Y, HANGUP_R, COL_RED);
    icon_draw(ICON_PHONE, cx, HANGUP_Y, HANGUP_R * 1.1f, COL_WHITE, COL_RED);
    ui_text(FONT_LABEL, tr(S_CALL_HANGUP), cx, HANGUP_Y + HANGUP_R + 14, COL_TEXT, ALIGN_CENTER);
}

/* Diagnóstico de la búsqueda: ayuda a saber si la red deja pasar las preguntas. */
static void draw_discovery(const PhoneState *ps, float x, float w)
{
    const char *const SOURCES[] = {
        [TARGET_NONE] = "—",
        [TARGET_MANUAL] = tr(S_PH_SOURCE_MANUAL),
        [TARGET_DISCOVERED] = tr(S_PH_SOURCE_REPLY),
        [TARGET_GATEWAY] = tr(S_PH_SOURCE_GATEWAY),
    };
    char line[160];
    snprintf(line, sizeof(line), tr(S_PH_DISC_LINE),
             ps->vita_ip[0] ? ps->vita_ip : "—", ps->disc_sent, ps->disc_rx);
    ui_text_fit(FONT_SMALL, line, x + 8, 436, w - 16, COL_TEXT_DIM, ALIGN_LEFT);
    if (ps->disc_err)
        snprintf(line, sizeof(line), tr(S_PH_TRYING_ERR),
                 SOURCES[ps->target_src], (unsigned)ps->disc_err);
    else
        snprintf(line, sizeof(line), tr(S_PH_TRYING), SOURCES[ps->target_src]);
    ui_text_fit(FONT_SMALL, line, x + 8, 462, w - 16, COL_TEXT_DIM, ALIGN_LEFT);
}

static void draw_status(const PhoneState *ps)
{
    float x = CONTENT_X + 48, w = CONTENT_W - 96;
    icon_tile(ICON_PHONE, x + 44, 76, 88, APPS[APP_PHONE].color);

    const char *title, *subtitle;
    SDL_Color sub_col;
    if (ps->link == LINK_CONNECTED) {
        title = ps->phone_name[0] ? ps->phone_name : tr(S_PHONE);
        subtitle = tr(S_CONNECTED);
        sub_col = COL_GREEN;
    } else if (ps->link == LINK_SEARCHING) {
        title = tr(S_PH_LOOKING);
        subtitle = tr(S_PH_OPEN_APP);
        sub_col = COL_AMBER;
    } else {
        title = tr(S_NO_WIFI);
        subtitle = tr(S_PH_NO_NETWORK);
        sub_col = COL_TEXT_DIM;
    }
    ui_text_fit(FONT_TITLE, title, x + 112, 38, w - 112, COL_TEXT, ALIGN_LEFT);
    ui_text_wrap(FONT_BODY, subtitle, x + 112, 86, w - 112, 2, sub_col);

    if (ps->link == LINK_CONNECTED) {
        char battery[32];
        if (ps->battery >= 0)
            snprintf(battery, sizeof(battery), "%d%%%s", ps->battery, ps->charging ? tr(S_CHARGING) : "");
        else
            snprintf(battery, sizeof(battery), "—");
        const char *rows[][2] = {
            { tr(S_PH_BATTERY), battery },
            { tr(S_WIFI_NETWORK), ps->ssid[0] ? ps->ssid : "—" },
            { tr(S_PH_IP), ps->phone_ip },
        };
        for (int i = 0; i < 3; i++) {
            float y = 160 + i * 76;
            ui_fill_round_rect(x, y, w, 62, 16, COL_PANEL);
            float ty = y + (62 - ui_font_height(FONT_BODY)) / 2.0f;
            ui_text(FONT_BODY, rows[i][0], x + 24, ty, COL_TEXT, ALIGN_LEFT);
            ui_text_fit(FONT_BODY, rows[i][1], x + w - 24, ty, w / 2, COL_TEXT_DIM, ALIGN_RIGHT);
        }
        hint_bar(tr(S_HINT_PHONE));
        return;
    }

    const char *const STEPS[] = { tr(S_PH_STEP1), tr(S_PH_STEP2), tr(S_PH_STEP3) };
    ui_fill_round_rect(x, 160, w, 262, 18, COL_PANEL);
    for (int i = 0; i < 3; i++)
        ui_text_wrap(FONT_LABEL, STEPS[i], x + 24, 180 + i * 80, w - 48, 2, COL_TEXT);
    if (ps->link == LINK_SEARCHING)
        draw_discovery(ps, x, w);
    hint_bar(tr(S_HINT_HOME));
}

void phone_app_draw(App *app)
{
    (void)app;
    const PhoneState *ps = phone_state();
    if (ps->call == CALL_ACTIVE)
        draw_active_call(ps);
    else
        draw_status(ps);
}

bool phone_app_input(App *app, InputAction action)
{
    if (phone_state()->call == CALL_ACTIVE && action == IN_CONFIRM) {
        phone_call_cmd("hangup");
        show_toast(app, tr(S_CALL_HANGING_UP));
        return true;
    }
    return false;
}

void phone_app_touch(App *app, float x, float y)
{
    if (phone_state()->call == CALL_ACTIVE &&
        hit_circle(x, y, CONTENT_X + CONTENT_W / 2.0f, HANGUP_Y, HANGUP_R + 10)) {
        phone_call_cmd("hangup");
        show_toast(app, tr(S_CALL_HANGING_UP));
    }
}
