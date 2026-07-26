/* ============================================================
   graph.c
   ASCII bar-chart visualisations.
   ============================================================ */

#include "../include/common.h"
#include "../include/graph.h"

static const char *monthNameLocal(int m) {
    static const char *names[] = {
        "January","February","March","April","May","June",
        "July","August","September","October","November","December"
    };
    if (m < 1 || m > 12) return "Invalid";
    return names[m - 1];
}

void showCasesPerMonthChart(void) {
    int year = readInt("Enter year to chart (e.g. 2026): ", 1970, 2200);

    int counts[12] = {0};
    for (int i = 0; i < caseCount; i++) {
        if (cases[i].year == year) counts[cases[i].month - 1]++;
    }

    int maxCount = 1;
    for (int i = 0; i < 12; i++) if (counts[i] > maxCount) maxCount = counts[i];
    int scale = (maxCount > 40) ? (maxCount / 40 + 1) : 1;

    printf("\n========== Cases Opened per Month: %d ==========\n", year);
    for (int i = 0; i < 12; i++) {
        printf("%-10s| ", monthNameLocal(i + 1));
        int bars = counts[i] / scale;
        for (int b = 0; b < bars; b++) putchar('#');
        printf(" (%d)\n", counts[i]);
    }
    if (scale > 1) printf("\n(Each '#' represents %d case(s))\n", scale);
    printf("==================================================\n");
}

void showEvidenceByTypeChart(void) {
    const char *types[] = {"Physical", "Digital", "Document", "Biological", "Other"};
    int counts[5] = {0};

    for (int i = 0; i < evidenceCount; i++) {
        int matched = 0;
        for (int t = 0; t < 4; t++) {
            if (strcmp(evidenceList[i].type, types[t]) == 0) {
                counts[t]++;
                matched = 1;
                break;
            }
        }
        if (!matched) counts[4]++;   /* Other */
    }

    int maxCount = 1;
    for (int i = 0; i < 5; i++) if (counts[i] > maxCount) maxCount = counts[i];
    int scale = (maxCount > 40) ? (maxCount / 40 + 1) : 1;

    printf("\n============ Evidence by Type ============\n");
    for (int i = 0; i < 5; i++) {
        printf("%-10s| ", types[i]);
        int bars = counts[i] / scale;
        for (int b = 0; b < bars; b++) putchar('#');
        printf(" (%d)\n", counts[i]);
    }
    if (scale > 1) printf("\n(Each '#' represents %d item(s))\n", scale);
    printf("============================================\n");
}
