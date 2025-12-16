#include "ui.h"
#include <ncurses.h>

void start_ui() {
    initscr();
    noecho();
    curs_set(0);
    start_color();
    // Define un par de colores (texto blanco sobre fondo azul)
    init_pair(1, COLOR_WHITE, COLOR_BLUE); 
}

void stop_ui() {
    endwin();
}

void draw_ui(const char *cpu_model, int core_count, long total_mem, long used_mem, double *cpu_usage) {
    // Limpiar la pantalla
    clear(); 
    
    // Dibuja un banner de color
    bkgd(COLOR_PAIR(1));
    attron(A_BOLD);
    mvprintw(1, 2, "--- MONITOR DE SISTEMA LINUX --- (Presiona 'q' para salir)");
    attroff(A_BOLD);
    bkgd(0);

    // Información del sistema
    mvprintw(3, 2, "CPU Model      : %s", cpu_model);
    mvprintw(4, 2, "Memoria Total  : %.2f GB", (double)total_mem / (1024.0 * 1024.0));
    mvprintw(5, 2, "Memoria Usada  : %.2f GB (%.1f%%)", (double)used_mem / (1024.0 * 1024.0),
                                                    (double)used_mem * 100.0 / total_mem);
    
    // Carga de la CPU por núcleo
    mvprintw(7, 2, "--- Carga de CPU por Nucleo ---");
    for (int i = 0; i < core_count; ++i) {
        int y = 9 + i;
        mvprintw(y, 4, "Core %-2d: [%-20s] %.1f%%", i, "", cpu_usage[i]);
        
        // Dibuja la barra de carga
        int bar_width = (int)(cpu_usage[i] / 5.0); // 20 caracteres de barra
        attron(A_REVERSE);
        for(int j=0; j < bar_width; ++j) {
            mvprintw(y, 14 + j, " ");
        }
        attroff(A_REVERSE);
    }
    
    // Actualiza la pantalla para mostrar los cambios
    refresh();
}