/* ============================================================
   file.c
   Straightforward binary persistence for all three record
   types. Each .dat file is just a raw array of its struct.
   ============================================================ */

#include "../include/common.h"
#include "../include/file.h"

/* ---------- Officers ---------- */

void loadOfficers(void) {
    FILE *fp = fopen(OFFICERS_FILE, "rb");
    officerCount = 0;
    if (!fp) return;

    Officer o;
    while (officerCount < MAX_OFFICERS && fread(&o, sizeof(Officer), 1, fp) == 1) {
        officers[officerCount++] = o;
    }
    fclose(fp);
}

void saveOfficers(void) {
    FILE *fp = fopen(OFFICERS_FILE, "wb");
    if (!fp) {
        printf("Warning: could not write to %s (check that 'data/' exists).\n", OFFICERS_FILE);
        return;
    }
    fwrite(officers, sizeof(Officer), officerCount, fp);
    fclose(fp);
}

/* ---------- Cases ---------- */

void loadCases(void) {
    FILE *fp = fopen(CASES_FILE, "rb");
    caseCount = 0;
    if (!fp) return;

    Case c;
    while (caseCount < MAX_CASES && fread(&c, sizeof(Case), 1, fp) == 1) {
        cases[caseCount++] = c;
    }
    fclose(fp);
}

void saveCases(void) {
    FILE *fp = fopen(CASES_FILE, "wb");
    if (!fp) {
        printf("Warning: could not write to %s (check that 'data/' exists).\n", CASES_FILE);
        return;
    }
    fwrite(cases, sizeof(Case), caseCount, fp);
    fclose(fp);
}

/* ---------- Evidence ---------- */

void loadEvidence(void) {
    FILE *fp = fopen(EVIDENCE_FILE, "rb");
    evidenceCount = 0;
    if (!fp) return;

    Evidence e;
    while (evidenceCount < MAX_EVIDENCE && fread(&e, sizeof(Evidence), 1, fp) == 1) {
        evidenceList[evidenceCount++] = e;
    }
    fclose(fp);
}

void saveEvidence(void) {
    FILE *fp = fopen(EVIDENCE_FILE, "wb");
    if (!fp) {
        printf("Warning: could not write to %s (check that 'data/' exists).\n", EVIDENCE_FILE);
        return;
    }
    fwrite(evidenceList, sizeof(Evidence), evidenceCount, fp);
    fclose(fp);
}
