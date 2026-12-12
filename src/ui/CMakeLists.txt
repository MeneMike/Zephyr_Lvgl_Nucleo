SET(SOURCES screens/ui_Screen2.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    fonts/ui_font_7seg100.c
    fonts/ui_font_7seg50.c)

add_library(ui ${SOURCES})
