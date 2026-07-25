/* ============================================================
   main.c
   Entry point: defines the global data arrays declared in
   common.h, implements generic input/date utilities, enforces
   the login gate, and drives the top-level menu.
   ============================================================ */

#include "../include/common.h"
#include "../include/login.h"
#include "../include/officer.h"
#include "../include/case.h"
#include "../include/evidence.h"
#include "../include/search.h"
#include "../include/report.h"
#include "../include/graph.h"
#include "../include/file.h"

/* ---------- Global data (declared extern in common.h) ---------- */
Officer  officers[MAX_OFFICERS];
int      officerCount = 0;

Case     cases[MAX_CASES];
int      caseCount = 0;

Evidence evidenceList[MAX_EVIDENCE];
int      evidenceCount = 0;

int      currentOfficerIndex = -1;

/* ---------- Generic input helpers ---------- */

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int readInt(const char *prompt, int minV, int maxV) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1 && val >= minV && val <= maxV) {
            flushInput();
            return val;
        }
        printf("  Invalid input. Please enter a number between %d and %d.\n", minV, maxV);
        flushInput();
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    }
}

void toLowerStr(char *dst, const char *src) {
    int i = 0;
    for (; src[i]; i++) dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

/* ---------- Generic date helpers ---------- */

int isLeapYearGen(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonthGen(int month, int year) {
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYearGen(year)) return 29;
    return days[month - 1];
}

int isValidDateGen(int d, int m, int y) {
    if (y < 1970 || y > 2200) return 0;
    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > daysInMonthGen(m, y)) return 0;
    return 1;
}

void getCurrentDate(int *d, int *m, int *y) {
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    *d = lt->tm_mday;
    *m = lt->tm_mon + 1;
    *y = lt->tm_year + 1900;
}

/* ---------- Menu ---------- */

static void printMenu(void) {
    printf("\n==================================================\n");
    printf("     DIGITAL EVIDENCE MANAGEMENT SYSTEM\n");
    printf("     Logged in as: %s%s\n",
           currentOfficerName(), isCurrentUserAdmin() ? " (Admin)" : "");
    printf("==================================================\n");
    printf(" -- Cases --\n");
    printf("  1. Add Case\n");
    printf("  2. View All Cases\n");
    printf("  3. View Case Details (with linked evidence)\n");
    printf("  4. Update Case Status\n");
    printf("  5. Delete Case\n");
    printf(" -- Evidence --\n");
    printf("  6. Add Evidence\n");
    printf("  7. View Evidence for a Case\n");
    printf("  8. View All Evidence\n");
    printf("  9. Update Evidence Status\n");
    printf(" 10. Delete Evidence\n");
    printf(" -- Officers --\n");
    printf(" 11. Add Officer          [Admin only]\n");
    printf(" 12. View Officers\n");
    printf(" 13. Update Officer\n");
    printf(" 14. Deactivate Officer   [Admin only]\n");
    printf(" -- Search --\n");
    printf(" 15. Search Cases by Keyword\n");
    printf(" 16. Search Evidence by Keyword\n");
    printf(" 17. Search Everything by Officer Badge\n");
    printf(" -- Reports & Charts --\n");
    printf(" 18. Case Status Report\n");
    printf(" 19. Officer Workload Report\n");
    printf(" 20. Evidence Custody Report\n");
    printf(" 21. Cases-per-Month Chart\n");
    printf(" 22. Evidence-by-Type Chart\n");
    printf(" -- Session --\n");
    printf(" 23. Logout\n");
    printf(" 24. Exit\n");
    printf("==================================================\n");
}

static void requireAdmin(void (*action)(void)) {
    if (!isCurrentUserAdmin()) {
        printf("Permission denied: this action requires an Admin account.\n");
        return;
    }
    action();
}

int main(void) {
    loadOfficers();
    loadCases();
    loadEvidence();

    if (officerCount == 0) {
        firstTimeSetup();
    }

    int running = 1;
    while (running) {
        if (!isLoggedIn()) {
            if (!loginUser()) {
                running = 0;
                break;
            }
        }

        printMenu();
        int choice = readInt("Choose an option (1-24): ", 1, 24);

        switch (choice) {
            case 1:  addCase();                 break;
            case 2:  viewAllCases();            break;
            case 3:  viewCaseDetails();         break;
            case 4:  updateCaseStatus();        break;
            case 5:  deleteCase();              break;
            case 6:  addEvidence();             break;
            case 7:  viewEvidenceForCase();     break;
            case 8:  viewAllEvidence();         break;
            case 9:  updateEvidenceStatus();    break;
            case 10: deleteEvidence();          break;
            case 11: requireAdmin(addOfficer);  break;
            case 12: viewOfficers();            break;
            case 13: updateOfficer();           break;
            case 14: requireAdmin(deactivateOfficer); break;
            case 15: searchCasesByKeyword();    break;
            case 16: searchEvidenceByKeyword(); break;
            case 17: searchByOfficerBadge();    break;
            case 18: showCaseStatusReport();    break;
            case 19: showOfficerWorkloadReport(); break;
            case 20: showEvidenceCustodyReport(); break;
            case 21: showCasesPerMonthChart();  break;
            case 22: showEvidenceByTypeChart(); break;
            case 23: logoutUser();              break;
            case 24:
                printf("\nGoodbye!\n");
                running = 0;
                break;
        }
    }

    return 0;
}
