/* ============================================================
   report.c
   Aggregate statistics: case status breakdown, per-officer
   workload, and evidence custody-status breakdown.
   ============================================================ */

#include "../include/common.h"
#include "../include/report.h"

void showCaseStatusReport(void) {
    int open = 0, investigating = 0, closed = 0;
    for (int i = 0; i < caseCount; i++) {
        if      (strcmp(cases[i].status, "Open") == 0)                 open++;
        else if (strcmp(cases[i].status, "Under Investigation") == 0)  investigating++;
        else if (strcmp(cases[i].status, "Closed") == 0)                closed++;
    }

    printf("\n============= CASE STATUS REPORT =============\n");
    printf("Total cases          : %d\n", caseCount);
    printf("Open                 : %d\n", open);
    printf("Under Investigation  : %d\n", investigating);
    printf("Closed               : %d\n", closed);
    printf("================================================\n");
}

void showOfficerWorkloadReport(void) {
    if (officerCount == 0) {
        printf("\nNo officers on record.\n");
        return;
    }

    printf("\n=============== OFFICER WORKLOAD ===============\n");
    for (int i = 0; i < officerCount; i++) {
        int caseTotal = 0, evTotal = 0;
        for (int j = 0; j < caseCount; j++)
            if (cases[j].officerBadge == officers[i].badge) caseTotal++;
        for (int j = 0; j < evidenceCount; j++)
            if (evidenceList[j].collectedByBadge == officers[i].badge) evTotal++;

        printf("%-25s (Badge #%-6d)%s : %d case(s), %d evidence item(s)\n",
               officers[i].name, officers[i].badge,
               officers[i].active ? "" : " [INACTIVE]",
               caseTotal, evTotal);
    }
    printf("=================================================\n");
}

void showEvidenceCustodyReport(void) {
    int inCustody = 0, released = 0, transferred = 0, disposed = 0;
    int physical = 0, digital = 0, document = 0, biological = 0, other = 0;

    for (int i = 0; i < evidenceCount; i++) {
        if      (strcmp(evidenceList[i].status, "In Custody") == 0)   inCustody++;
        else if (strcmp(evidenceList[i].status, "Released") == 0)     released++;
        else if (strcmp(evidenceList[i].status, "Transferred") == 0)  transferred++;
        else if (strcmp(evidenceList[i].status, "Disposed") == 0)     disposed++;

        if      (strcmp(evidenceList[i].type, "Physical") == 0)   physical++;
        else if (strcmp(evidenceList[i].type, "Digital") == 0)    digital++;
        else if (strcmp(evidenceList[i].type, "Document") == 0)   document++;
        else if (strcmp(evidenceList[i].type, "Biological") == 0) biological++;
        else                                                       other++;
    }

    printf("\n============ EVIDENCE CUSTODY REPORT ============\n");
    printf("Total evidence items : %d\n", evidenceCount);
    printf("  In Custody   : %d\n", inCustody);
    printf("  Released     : %d\n", released);
    printf("  Transferred  : %d\n", transferred);
    printf("  Disposed     : %d\n", disposed);
    printf("\nBy type:\n");
    printf("  Physical     : %d\n", physical);
    printf("  Digital      : %d\n", digital);
    printf("  Document     : %d\n", document);
    printf("  Biological   : %d\n", biological);
    printf("  Other        : %d\n", other);
    printf("===================================================\n");
}
