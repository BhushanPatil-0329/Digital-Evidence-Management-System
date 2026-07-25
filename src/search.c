/* ============================================================
   search.c
   Keyword search across cases and evidence, plus a
   cross-reference lookup of everything tied to one officer.
   ============================================================ */

#include "../include/common.h"
#include "../include/search.h"
#include "../include/case.h"
#include "../include/evidence.h"
#include "../include/officer.h"

void searchCasesByKeyword(void) {
    char keyword[TITLE_LEN], keywordLower[TITLE_LEN];
    readLine("Enter keyword (matches title/description): ", keyword, TITLE_LEN);
    toLowerStr(keywordLower, keyword);

    int found = 0;
    printf("\nMatching cases:\n");
    for (int i = 0; i < caseCount; i++) {
        char titleLower[TITLE_LEN], descLower[DESC_LEN];
        toLowerStr(titleLower, cases[i].title);
        toLowerStr(descLower, cases[i].description);

        if (strstr(titleLower, keywordLower) || strstr(descLower, keywordLower)) {
            printCase(&cases[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No matching cases found.\n");
}

void searchEvidenceByKeyword(void) {
    char keyword[TITLE_LEN], keywordLower[TITLE_LEN];
    readLine("Enter keyword (matches description/type): ", keyword, TITLE_LEN);
    toLowerStr(keywordLower, keyword);

    int found = 0;
    printf("\nMatching evidence:\n");
    for (int i = 0; i < evidenceCount; i++) {
        char descLower[DESC_LEN], typeLower[TYPE_LEN];
        toLowerStr(descLower, evidenceList[i].description);
        toLowerStr(typeLower, evidenceList[i].type);

        if (strstr(descLower, keywordLower) || strstr(typeLower, keywordLower)) {
            printEvidence(&evidenceList[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No matching evidence found.\n");
}

void searchByOfficerBadge(void) {
    int badge = readInt("Enter officer badge number: ", 1, 999999);
    int oIdx = findOfficerByBadge(badge);
    if (oIdx == -1) {
        printf("No officer found with that badge number.\n");
        return;
    }

    printf("\nOfficer: %s (Badge #%d)\n", officers[oIdx].name, badge);

    printf("\nCases assigned:\n");
    int foundCase = 0;
    for (int i = 0; i < caseCount; i++) {
        if (cases[i].officerBadge == badge) {
            printCase(&cases[i], i);
            foundCase = 1;
        }
    }
    if (!foundCase) printf("  No cases assigned to this officer.\n");

    printf("\nEvidence collected:\n");
    int foundEv = 0;
    for (int i = 0; i < evidenceCount; i++) {
        if (evidenceList[i].collectedByBadge == badge) {
            printEvidence(&evidenceList[i], i);
            foundEv = 1;
        }
    }
    if (!foundEv) printf("  No evidence collected by this officer.\n");
}
