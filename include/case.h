/* ============================================================
   case.h
   Manage investigation cases.
   ============================================================ */

#ifndef CASE_H
#define CASE_H

#include "common.h"

void addCase(void);
void viewAllCases(void);
void viewCaseDetails(void);
void updateCaseStatus(void);
void deleteCase(void);

int  findCaseIndexById(int caseId);
void printCase(const Case *c, int index);

#endif /* CASE_H */
