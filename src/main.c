#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

typedef struct {
    uint64_t total_kb;
    uint64_t available_kb;
    uint64_t cached_kb;
} MemInfo;

static int read_meminfo(MemInfo *info) {
    FILE *fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("fopen /proc/meminfo");
        return -1;
    }

    char line[256];
    uint8_t found_mask = 0;

    while(fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "MemTotal:", sizeof("MemTotal:") - 1) == 0) {
            if(sscanf(line + sizeof("MemTotal:") - 1, "%" SCNu64, &info->total_kb) == 1) {
                found_mask |= (1U << 0);
            }
        } else if (strncmp(line, "MemAvailable:", sizeof("MemAvailable:") - 1) == 0) {
            if (sscanf(line + sizeof("MemAvailable:") - 1, "%" SCNu64, &info->available_kb) == 1) {
                found_mask |= (1U << 1);
            }
        } else if (strncmp(line, "Cached:", sizeof("Cached:") - 1) == 0) {
            if (sscanf(line + sizeof("Cached:") - 1, "%" SCNu64, &info->cached_kb) == 1) {
                found_mask |= (1U << 2);
            }
        }
        if (found_mask == 0x07){
            break;
        }
    }


    fclose(fp);
    return (found_mask == 0x07) ? 0 : -1;
}

int main(void) {
    MemInfo info = {0};

    if (read_meminfo(&info) != 0) {
        fprintf(stderr, "Error: failed to parse /proc/meminfo\n");
        return EXIT_FAILURE;
    }

    if (info.total_kb == 0) {
        fprintf(stderr, "Error: MemTotal is 0\n");
        return EXIT_FAILURE;
    }

    uint64_t used_kb = (info.total_kb >= info.available_kb) ? (info.total_kb - info.available_kb) : 0;

    double total_mb = (double)info.total_kb / 1024.0;
    double used_mb = (double)used_kb / 1024.0;
    double cached_mb = (double)info.cached_kb / 1024.0;
    double usage_pct = ((double)used_kb / (double)info.total_kb) * 100.0;

    printf("RAM: %.1f / %.1f MB (%.1f%%) | Cached: %.1f MB\n", used_mb, total_mb, usage_pct, cached_mb);

    return EXIT_SUCCESS;
}
