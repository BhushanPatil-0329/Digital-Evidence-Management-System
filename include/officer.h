/* ============================================================
   officer.h
   Manage officer records (add/view/update/deactivate).
   ============================================================ */

#ifndef OFFICER_H
#define OFFICER_H

#include "common.h"

void addOfficer(void);
void viewOfficers(void);
void updateOfficer(void);
void deactivateOfficer(void);

int  findOfficerByBadge(int badge);          /* returns index, -1 if not found */
int  findOfficerIndexByUsername(const char *username);
void printOfficer(const Officer *o, int index);

#endif /* OFFICER_H */
