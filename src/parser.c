#include "parser.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Obtiene el nombre del modelo de la CPU
void get_cpu_model(char *model_buffer, int size) {
    FILE *fp = fopen("/proc/cpuinfo", "r");
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "model name")) {
            char *colon = strchr(line, ':');
            if (colon) {
                // Avanza para saltar el ':' y el espacio
                char *model = colon + 2; 
                // Elimina el salto de línea al final si existe
                model[strcspn(model, "\n")] = 0; 
                strncpy(model_buffer, model, size - 1);
                model_buffer[size - 1] = '\0'; // Asegurar terminación nula
            }
            break; // Encontramos el modelo, no necesitamos seguir leyendo
        }
    }
    fclose(fp);
}

// Cuenta el número de núcleos buscando la palabra "processor"
int get_core_count() {
    FILE *fp = fopen("/proc/cpuinfo", "r");
    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "processor")) {
            count++;
        }
    }
    fclose(fp);
    return count > 0 ? count : 1; // Devuelve al menos 1
}

// Obtiene la información de la memoria RAM
void get_memory_info(long *total_mem_kb, long *used_mem_kb) {
    FILE *fp = fopen("/proc/meminfo", "r");
    char line[256];
    long mem_total = -1, mem_available = -1, mem_free = -1;
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "MemTotal:")) sscanf(line, "MemTotal: %ld kB", &mem_total);
        if (strstr(line, "MemAvailable:")) sscanf(line, "MemAvailable: %ld kB", &mem_available);
        if (strstr(line, "MemFree:")) sscanf(line, "MemFree: %ld kB", &mem_free);
    }
    fclose(fp);
    
    // MemAvailable es una mejor métrica de la memoria "usable" que MemFree
    long available = (mem_available != -1) ? mem_available : mem_free;
    *total_mem_kb = mem_total;
    *used_mem_kb = mem_total - available;
}

// Lee las estadísticas de tiempo para cada núcleo de /proc/stat
void get_cpu_stats(CPU_Stats *stats, int core_count) {
    FILE *fp = fopen("/proc/stat", "r");
    char line[256];
    // Ignorar la primera línea agregada "cpu"
    fgets(line, sizeof(line), fp); 
    
    for (int i = 0; i < core_count; ++i) {
        fgets(line, sizeof(line), fp);
        sscanf(line, "cpu%*d %lld %lld %lld %lld %lld %lld %lld %lld",
               &stats[i].user, &stats[i].nice, &stats[i].system, &stats[i].idle,
               &stats[i].iowait, &stats[i].irq, &stats[i].softirq, &stats[i].steal);
        
        stats[i].idle_total = stats[i].idle + stats[i].iowait;
        stats[i].total = stats[i].user + stats[i].nice + stats[i].system + stats[i].idle +
                        stats[i].iowait + stats[i].irq + stats[i].softirq + stats[i].steal;
    }
    fclose(fp);
}