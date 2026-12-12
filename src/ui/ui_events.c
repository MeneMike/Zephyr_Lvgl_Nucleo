
// LVGL version: 9.2.2
// Project name: Electrolux

#include "ui.h"
#include <stdio.h>

uint8_t stato = 0;

static lv_timer_t * countdown_timer = NULL;

static uint32_t tempo_impostato_sec = 70; 
static uint32_t tempo_rimanente_sec = 70;
static bool is_running = false;

/* Refresh Display */
static void aggiorna_display_timer(void)
{
    uint32_t minuti = tempo_rimanente_sec / 60;
    uint32_t secondi = tempo_rimanente_sec % 60;

    char buf[16];
    snprintf(buf, sizeof(buf), "%02u:%02u", minuti, secondi);
    lv_label_set_text(ui_Label5, buf);
}

/* 1000 ms LVGL */
static void countdown_1sec_cb(lv_timer_t * timer)
{
    if (tempo_rimanente_sec > 0) {
        tempo_rimanente_sec--;
        aggiorna_display_timer();
    }

    /* Check timer */
    if (tempo_rimanente_sec == 0) {
        lv_timer_pause(countdown_timer);
        is_running = false;

        /* TODO */
        lv_obj_set_style_text_color(ui_Label5, lv_color_hex(0xFF0000), LV_PART_MAIN);
		lv_label_set_text(ui_Label1, "RESET");
		stato = 2;
    }
}

/* ------------------------------------ */

void btn_start_clicked(lv_event_t * e)
{
    if (tempo_rimanente_sec == 0) {
        return; 
    }

    lv_obj_set_style_text_color(ui_Label5, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    if (countdown_timer == NULL) {
        countdown_timer = lv_timer_create(countdown_1sec_cb, 1000, NULL);
    } else {
        lv_timer_resume(countdown_timer);
    }
    is_running = true;
}

void btn_stop_clicked(lv_event_t * e)
{
    if (countdown_timer != NULL) {
        lv_timer_pause(countdown_timer);
    }
    is_running = false;
}


//***************************************************************************************** */
void button_click(lv_event_t * e)
{
	switch (stato)
	{
		case 2:
        tempo_rimanente_sec = tempo_impostato_sec;
		lv_obj_set_style_text_color(ui_Label5, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
		aggiorna_display_timer();
		lv_label_set_text(ui_Label1, "AVVIA");
		stato = 0;
        break;

		case 1:
        btn_stop_clicked(e);
		lv_label_set_text(ui_Label1, "RIAVVIA");
		stato = 0;
        break;

		case 0:
		if(tempo_rimanente_sec == 0)
		{
			tempo_rimanente_sec = tempo_impostato_sec;
		}
        btn_start_clicked(e);
		lv_label_set_text(ui_Label1, "PAUSA");
		stato = 1;
        break;

    	default:
        
        break;
	}
}