#include "parser.h"
#include "ui.h"
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    // Obtener información estática una sola vez
    char cpu_model[100];
    get_cpu_model(cpu_model, sizeof(cpu_model));
    int core_count = get_core_count();

    // Reservar memoria para las estadísticas y porcentajes de la CPU
    CPU_Stats *prev_stats = malloc(core_count * sizeof(CPU_Stats));
    CPU_Stats *curr_stats = malloc(core_count * sizeof(CPU_Stats));
    double *cpu_usage = malloc(core_count * sizeof(double));

    // Inicializar UI
    start_ui();
    timeout(100); 

    // Bucle principal del monitor
    while (1) {
        get_cpu_stats(prev_stats, core_count);
        sleep(2);
        get_cpu_stats(curr_stats, core_count);

        for (int i = 0; i < core_count; i++) {
            long long prev_idle = prev_stats[i].idle_total;
            long long curr_idle = curr_stats[i].idle_total;
            long long prev_total = prev_stats[i].total;
            long long curr_total = curr_stats[i].total;

            long long total_diff = curr_total - prev_total;
            long long idle_diff = curr_idle - prev_idle;

            if (total_diff > 0) {
                cpu_usage[i] = (1.0 - (double)idle_diff / (double)total_diff) * 100.0;
            } else {
                cpu_usage[i] = 0.0;
            }
        }
        
        long total_mem, used_mem;
        get_memory_info(&total_mem, &used_mem);

        draw_ui(cpu_model, core_count, total_mem, used_mem, cpu_usage);

        if (getch() == 'q') {
            break;
        }
    }

    // Limpieza
    stop_ui();
    free(prev_stats);
    free(curr_stats);
    free(cpu_usage);

    return 0;
}