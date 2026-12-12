cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(ili9488_lvgl)

target_sources(app PRIVATE src/main.c)

# Aggiungi i file sorgente principali e tutti i file .c nella cartella ui
FILE(GLOB app_sources src/*.c)
FILE(GLOB_RECURSE ui_sources src/ui/*.c)

target_sources(app PRIVATE ${app_sources} ${ui_sources})


# Includi la cartella ui per trovare ui.h
target_include_directories(app PRIVATE src)
target_include_directories(app PRIVATE src/ui)
target_include_directories(app PRIVATE src/ui/fonts)
target_include_directories(app PRIVATE src/ui/screens)
