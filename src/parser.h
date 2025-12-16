#ifndef PARSER_H
#define PARSER_H

// Estructura para almacenar los tiempos de la CPU para un núcleo
typedef struct {
    long long user, nice, system, idle, iowait, irq, softirq, steal;
    long long total;
    long long idle_total;
} CPU_Stats;

// Funciones que leerán y procesarán la información
void get_cpu_model(char *model_buffer, int size);
int get_core_count();
void get_memory_info(long *total_mem_kb, long *used_mem_kb);
void get_cpu_stats(CPU_Stats *stats, int core_count);

#endif // PARSER_H