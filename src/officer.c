/* ============================================================
   officer.c
   Officer record management. Officers double as user accounts
   (username/password) for logging into the system.
   ============================================================ */

#include "../include/common.h"
#include "../include/officer.h"
#include "../include/file.h"

int findOfficerByBadge(int badge) {
    for (int i = 0; i < officerCount; i++) {
        if (officers[i].badge == badge) return i;
    }
    return -1;
}

int findOfficerIndexByUsername(const char *username) {
    for (int i = 0; i < officerCount; i++) {
        if (strcmp(officers[i].username, username) == 0) return i;
    }
    return -1;
}

void printOfficer(const Officer *o, int index) {
    printf("--------------------------------------------\n");
    if (index >= 0) printf("#%d  ", index + 1);
    printf("Badge #%d %s\n", o->badge, o->active ? "" : "[DEACTIVATED]");
    printf("Name    : %s\n", o->name);
    printf("Rank    : %s\n", o->rank);
    printf("Contact : %s\n", o->contact);
    printf("Username: %s\n", o->username);
}

void addOfficer(void) {
    if (officerCount >= MAX_OFFICERS) {
        printf("Officer storage is full (max %d).\n", MAX_OFFICERS);
        return;
    }

    Officer o;
    memset(&o, 0, sizeof(Officer));

    o.badge = readInt("Badge number: ", 1, 999999);
    if (findOfficerByBadge(o.badge) != -1) {
        printf("An officer with that badge number already exists.\n");
        return;
    }

    readLine("Full name: ", o.name, NAME_LEN);
    readLine("Rank (e.g. Admin / Investigator / Analyst): ", o.rank, RANK_LEN);
    readLine("Contact number/email: ", o.contact, CONTACT_LEN);

    char username[USER_LEN];
    readLine("Username: ", username, USER_LEN);
    if (findOfficerIndexByUsername(username) != -1) {
        printf("That username is already taken. Officer not added.\n");
        return;
    }
    strncpy(o.username, username, USER_LEN - 1);

    readLine("Password: ", o.password, PASS_LEN);
    o.active = 1;

    officers[officerCount++] = o;
    saveOfficers();
    printf("\nOfficer '%s' (Badge #%d) added successfully.\n", o.name, o.badge);
}

void viewOfficers(void) {
    if (officerCount == 0) {
        printf("\nNo officers on record.\n");
        return;
    }
    printf("\nAll officers (%d total):\n", officerCount);
    for (int i = 0; i < officerCount; i++) {
        printOfficer(&officers[i], i);
    }
}

void updateOfficer(void) {
    int badge = readInt("Enter badge number of officer to update: ", 1, 999999);
    int idx = findOfficerByBadge(badge);
    if (idx == -1) {
        printf("No officer found with that badge number.\n");
        return;
    }

    Officer *o = &officers[idx];
    printOfficer(o, idx);

    printf("\nLeave a field blank to keep its current value.\n");
    char buf[DESC_LEN];

    readLine("New name: ", buf, NAME_LEN);
    if (strlen(buf) > 0) strncpy(o->name, buf, NAME_LEN - 1);

    readLine("New rank: ", buf, RANK_LEN);
    if (strlen(buf) > 0) strncpy(o->rank, buf, RANK_LEN - 1);

    readLine("New contact: ", buf, CONTACT_LEN);
    if (strlen(buf) > 0) strncpy(o->contact, buf, CONTACT_LEN - 1);

    readLine("New password: ", buf, PASS_LEN);
    if (strlen(buf) > 0) strncpy(o->password, buf, PASS_LEN - 1);

    saveOfficers();
    printf("Officer record updated.\n");
}

void deactivateOfficer(void) {
    int badge = readInt("Enter badge number of officer to deactivate: ", 1, 999999);
    int idx = findOfficerByBadge(badge);
    if (idx == -1) {
        printf("No officer found with that badge number.\n");
        return;
    }
    /* Soft delete only: cases/evidence keep referencing this badge,
       so records are never orphaned. */
    officers[idx].active = 0;
    saveOfficers();
    printf("Officer #%d deactivated (account disabled, history preserved).\n", badge);
}
