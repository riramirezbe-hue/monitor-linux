#ifndef UI_H
#define UI_H

#include "parser.h" // Necesitamos la definición de CPU_Stats

void start_ui();
void stop_ui();
void draw_ui(const char *cpu_model, int core_count, long total_mem, long used_mem, double *cpu_usage);

#endif // UI_H