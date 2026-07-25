/* ============================================================
   case.c
   Investigation-case management.
   ============================================================ */

#include "../include/common.h"
#include "../include/case.h"
#include "../include/officer.h"
#include "../include/evidence.h"
#include "../include/file.h"
#include "../include/login.h"

static int nextCaseId(void) {
    int maxId = 0;
    for (int i = 0; i < caseCount; i++) {
        if (cases[i].caseId > maxId) maxId = cases[i].caseId;
    }
    return maxId + 1;
}

int findCaseIndexById(int caseId) {
    for (int i = 0; i < caseCount; i++) {
        if (cases[i].caseId == caseId) return i;
    }
    return -1;
}

void printCase(const Case *c, int index) {
    printf("--------------------------------------------\n");
    if (index >= 0) printf("#%d  ", index + 1);
    printf("Case #%d [%s]\n", c->caseId, c->status);
    printf("Title      : %s\n", c->title);
    printf("Description: %s\n", c->description);
    printf("Opened on  : %02d-%02d-%04d\n", c->day, c->month, c->year);

    int oIdx = findOfficerByBadge(c->officerBadge);
    if (oIdx != -1)
        printf("Assigned to: %s (Badge #%d)\n", officers[oIdx].name, c->officerBadge);
    else
        printf("Assigned to: Badge #%d (officer record not found)\n", c->officerBadge);
}

void addCase(void) {
    if (caseCount >= MAX_CASES) {
        printf("Case storage is full (max %d).\n", MAX_CASES);
        return;
    }

    Case c;
    memset(&c, 0, sizeof(Case));
    c.caseId = nextCaseId();

    readLine("Case title: ", c.title, TITLE_LEN);
    readLine("Description: ", c.description, DESC_LEN);
    strncpy(c.status, "Open", STATUS_LEN - 1);

    int useToday = readInt("Use today's date as the date opened? (1=Yes, 0=Enter manually): ", 0, 1);
    if (useToday) {
        getCurrentDate(&c.day, &c.month, &c.year);
    } else {
        c.day   = readInt("Day (1-31): ", 1, 31);
        c.month = readInt("Month (1-12): ", 1, 12);
        c.year  = readInt("Year (e.g. 2026): ", 1970, 2200);
        if (!isValidDateGen(c.day, c.month, c.year)) {
            printf("That date does not exist. Case not added.\n");
            return;
        }
    }

    c.officerBadge = officers[currentOfficerIndex].badge;

    cases[caseCount++] = c;
    saveCases();
    printf("\nCase #%d created and assigned to you.\n", c.caseId);
}

void viewAllCases(void) {
    if (caseCount == 0) {
        printf("\nNo cases on record.\n");
        return;
    }
    printf("\nAll cases (%d total):\n", caseCount);
    for (int i = 0; i < caseCount; i++) {
        printCase(&cases[i], i);
    }
}

void viewCaseDetails(void) {
    int id = readInt("Enter case ID: ", 1, 999999);
    int idx = findCaseIndexById(id);
    if (idx == -1) {
        printf("No case found with ID #%d.\n", id);
        return;
    }

    printCase(&cases[idx], -1);

    printf("\nLinked evidence:\n");
    int found = 0;
    for (int i = 0; i < evidenceCount; i++) {
        if (evidenceList[i].caseId == id) {
            printEvidence(&evidenceList[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No evidence linked to this case yet.\n");
}

void updateCaseStatus(void) {
    int id = readInt("Enter case ID: ", 1, 999999);
    int idx = findCaseIndexById(id);
    if (idx == -1) {
        printf("No case found with ID #%d.\n", id);
        return;
    }

    printf("Current status: %s\n", cases[idx].status);
    printf("1. Open\n2. Under Investigation\n3. Closed\n");
    int choice = readInt("New status: ", 1, 3);

    const char *opts[] = {"Open", "Under Investigation", "Closed"};
    strncpy(cases[idx].status, opts[choice - 1], STATUS_LEN - 1);
    saveCases();
    printf("Case #%d status updated to '%s'.\n", id, cases[idx].status);
}

void deleteCase(void) {
    int id = readInt("Enter case ID to delete: ", 1, 999999);
    int idx = findCaseIndexById(id);
    if (idx == -1) {
        printf("No case found with ID #%d.\n", id);
        return;
    }

    for (int i = 0; i < evidenceCount; i++) {
        if (evidenceList[i].caseId == id) {
            printf("Cannot delete: evidence #%d is still linked to this case.\n", evidenceList[i].evidenceId);
            printf("Remove or reassign its evidence first.\n");
            return;
        }
    }

    for (int i = idx; i < caseCount - 1; i++) {
        cases[i] = cases[i + 1];
    }
    caseCount--;
    saveCases();
    printf("Case #%d deleted.\n", id);
}
