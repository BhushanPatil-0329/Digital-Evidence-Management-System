/* ============================================================
   evidence.c
   Evidence-item management, linked to a case, with a simple
   chain-of-custody status field.
   ============================================================ */

#include "../include/common.h"
#include "../include/evidence.h"
#include "../include/case.h"
#include "../include/officer.h"
#include "../include/file.h"
#include "../include/login.h"

static int nextEvidenceId(void) {
    int maxId = 0;
    for (int i = 0; i < evidenceCount; i++) {
        if (evidenceList[i].evidenceId > maxId) maxId = evidenceList[i].evidenceId;
    }
    return maxId + 1;
}

int findEvidenceIndexById(int evidenceId) {
    for (int i = 0; i < evidenceCount; i++) {
        if (evidenceList[i].evidenceId == evidenceId) return i;
    }
    return -1;
}

void printEvidence(const Evidence *e, int index) {
    printf("--------------------------------------------\n");
    if (index >= 0) printf("#%d  ", index + 1);
    printf("Evidence #%d [%s]\n", e->evidenceId, e->status);
    printf("Linked case : #%d\n", e->caseId);
    printf("Type        : %s\n", e->type);
    printf("Description : %s\n", e->description);
    printf("Collected on: %02d-%02d-%04d\n", e->day, e->month, e->year);

    int oIdx = findOfficerByBadge(e->collectedByBadge);
    if (oIdx != -1)
        printf("Collected by: %s (Badge #%d)\n", officers[oIdx].name, e->collectedByBadge);
    else
        printf("Collected by: Badge #%d (officer record not found)\n", e->collectedByBadge);

    printf("Location    : %s\n", e->location);
}

void addEvidence(void) {
    if (evidenceCount >= MAX_EVIDENCE) {
        printf("Evidence storage is full (max %d).\n", MAX_EVIDENCE);
        return;
    }

    int caseId = readInt("Case ID this evidence belongs to: ", 1, 999999);
    if (findCaseIndexById(caseId) == -1) {
        printf("No case found with ID #%d. Add the case first.\n", caseId);
        return;
    }

    Evidence e;
    memset(&e, 0, sizeof(Evidence));
    e.evidenceId = nextEvidenceId();
    e.caseId = caseId;

    readLine("Description: ", e.description, DESC_LEN);

    printf("Type: 1.Physical 2.Digital 3.Document 4.Biological 5.Other\n");
    int typeChoice = readInt("Choose type: ", 1, 5);
    const char *types[] = {"Physical", "Digital", "Document", "Biological", "Other"};
    strncpy(e.type, types[typeChoice - 1], TYPE_LEN - 1);

    int useToday = readInt("Use today's date as date collected? (1=Yes, 0=Enter manually): ", 0, 1);
    if (useToday) {
        getCurrentDate(&e.day, &e.month, &e.year);
    } else {
        e.day   = readInt("Day (1-31): ", 1, 31);
        e.month = readInt("Month (1-12): ", 1, 12);
        e.year  = readInt("Year (e.g. 2026): ", 1970, 2200);
        if (!isValidDateGen(e.day, e.month, e.year)) {
            printf("That date does not exist. Evidence not added.\n");
            return;
        }
    }

    e.collectedByBadge = officers[currentOfficerIndex].badge;
    readLine("Storage location (e.g. Locker A-12): ", e.location, LOC_LEN);
    strncpy(e.status, "In Custody", STATUS_LEN - 1);

    evidenceList[evidenceCount++] = e;
    saveEvidence();
    printf("\nEvidence #%d logged and linked to case #%d.\n", e.evidenceId, caseId);
}

void viewEvidenceForCase(void) {
    int caseId = readInt("Case ID: ", 1, 999999);
    int found = 0;
    printf("\nEvidence linked to case #%d:\n", caseId);
    for (int i = 0; i < evidenceCount; i++) {
        if (evidenceList[i].caseId == caseId) {
            printEvidence(&evidenceList[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No evidence found for this case.\n");
}

void viewAllEvidence(void) {
    if (evidenceCount == 0) {
        printf("\nNo evidence on record.\n");
        return;
    }
    printf("\nAll evidence (%d total):\n", evidenceCount);
    for (int i = 0; i < evidenceCount; i++) {
        printEvidence(&evidenceList[i], i);
    }
}

void updateEvidenceStatus(void) {
    int id = readInt("Enter evidence ID: ", 1, 999999);
    int idx = findEvidenceIndexById(id);
    if (idx == -1) {
        printf("No evidence found with ID #%d.\n", id);
        return;
    }

    printf("Current status: %s\n", evidenceList[idx].status);
    printf("1. In Custody\n2. Released\n3. Transferred\n4. Disposed\n");
    int choice = readInt("New status: ", 1, 4);

    const char *opts[] = {"In Custody", "Released", "Transferred", "Disposed"};
    strncpy(evidenceList[idx].status, opts[choice - 1], STATUS_LEN - 1);
    saveEvidence();
    printf("Evidence #%d status updated to '%s'.\n", id, evidenceList[idx].status);
}

void deleteEvidence(void) {
    int id = readInt("Enter evidence ID to delete: ", 1, 999999);
    int idx = findEvidenceIndexById(id);
    if (idx == -1) {
        printf("No evidence found with ID #%d.\n", id);
        return;
    }

    for (int i = idx; i < evidenceCount - 1; i++) {
        evidenceList[i] = evidenceList[i + 1];
    }
    evidenceCount--;
    saveEvidence();
    printf("Evidence #%d deleted.\n", id);
}
