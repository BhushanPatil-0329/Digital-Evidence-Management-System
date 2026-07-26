/* ============================================================
   login.c
   Authentication against the officers[] array. Also handles
   the very first run, where no officer accounts exist yet.
   ============================================================ */

#include "../include/common.h"
#include "../include/login.h"
#include "../include/officer.h"
#include "../include/file.h"

void firstTimeSetup(void) {
    printf("\n==============================================\n");
    printf(" No officer accounts found.\n");
    printf(" Let's create the first Admin account.\n");
    printf("==============================================\n");

    Officer o;
    memset(&o, 0, sizeof(Officer));

    o.badge = readInt("Badge number: ", 1, 999999);
    readLine("Full name: ", o.name, NAME_LEN);
    strncpy(o.rank, "Admin", RANK_LEN - 1);
    readLine("Contact number/email: ", o.contact, CONTACT_LEN);
    readLine("Choose a username: ", o.username, USER_LEN);
    readLine("Choose a password: ", o.password, PASS_LEN);
    o.active = 1;

    officers[officerCount++] = o;
    saveOfficers();

    printf("\nAdmin account created. Please log in.\n");
}

int loginUser(void) {
    char username[USER_LEN];
    char password[PASS_LEN];

    for (int attempt = 1; attempt <= 3; attempt++) {
        printf("\n----------- LOGIN (attempt %d of 3) -----------\n", attempt);
        readLine("Username: ", username, USER_LEN);
        readLine("Password: ", password, PASS_LEN);

        int idx = findOfficerIndexByUsername(username);
        if (idx != -1 && officers[idx].active &&
            strcmp(officers[idx].password, password) == 0) {
            currentOfficerIndex = idx;
            printf("\nWelcome, %s (%s).\n", officers[idx].name, officers[idx].rank);
            return 1;
        }
        printf("Invalid username/password, or account deactivated.\n");
    }

    printf("\nToo many failed attempts. Exiting.\n");
    return 0;
}

void logoutUser(void) {
    if (currentOfficerIndex != -1) {
        printf("Logged out %s.\n", officers[currentOfficerIndex].name);
    }
    currentOfficerIndex = -1;
}

int isLoggedIn(void) {
    return currentOfficerIndex != -1;
}

int isCurrentUserAdmin(void) {
    if (!isLoggedIn()) return 0;
    return strcmp(officers[currentOfficerIndex].rank, "Admin") == 0;
}

const char *currentOfficerName(void) {
    if (!isLoggedIn()) return "(not logged in)";
    return officers[currentOfficerIndex].name;
}
