/* ============================================================
   common.h
   Shared includes, constants, data structures, global arrays,
   and generic utility-function prototypes used across every
   module in the Digital Evidence Management System.
   ============================================================ */

#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ---------- Limits ---------- */
#define MAX_OFFICERS    100
#define MAX_CASES       300
#define MAX_EVIDENCE    500

#define NAME_LEN        60
#define RANK_LEN        40
#define CONTACT_LEN     30
#define USER_LEN        30
#define PASS_LEN        30
#define TITLE_LEN       80
#define DESC_LEN        250
#define STATUS_LEN      30
#define TYPE_LEN        40
#define LOC_LEN         60

/* ---------- File paths (relative to project root) ---------- */
#define OFFICERS_FILE   "data/officers.dat"
#define CASES_FILE      "data/cases.dat"
#define EVIDENCE_FILE   "data/evidence.dat"

/* ---------- Data structures ---------- */

typedef struct {
    int  badge;                    /* unique badge/ID number      */
    char name[NAME_LEN];
    char rank[RANK_LEN];            /* e.g. "Admin", "Investigator" */
    char contact[CONTACT_LEN];
    char username[USER_LEN];
    char password[PASS_LEN];        /* plain text - see README      */
    int  active;                    /* 1 = active, 0 = deactivated  */
} Officer;

typedef struct {
    int  caseId;
    char title[TITLE_LEN];
    char description[DESC_LEN];
    char status[STATUS_LEN];        /* Open / Under Investigation / Closed */
    int  day, month, year;          /* date opened                 */
    int  officerBadge;              /* officer assigned to the case */
} Case;

typedef struct {
    int  evidenceId;
    int  caseId;                    /* linked case                 */
    char description[DESC_LEN];
    char type[TYPE_LEN];            /* Physical/Digital/Document/Biological/Other */
    int  day, month, year;          /* date collected               */
    int  collectedByBadge;          /* officer who collected it     */
    char location[LOC_LEN];         /* storage location / locker #  */
    char status[STATUS_LEN];        /* In Custody/Released/Transferred/Disposed */
} Evidence;

/* ---------- Global state (defined in main.c) ---------- */
extern Officer  officers[MAX_OFFICERS];
extern int      officerCount;

extern Case     cases[MAX_CASES];
extern int      caseCount;

extern Evidence evidenceList[MAX_EVIDENCE];
extern int      evidenceCount;

extern int      currentOfficerIndex;   /* -1 = nobody logged in */

/* ---------- Generic utility prototypes (defined in main.c) ---------- */
void  flushInput(void);
int   readInt(const char *prompt, int minV, int maxV);
void  readLine(const char *prompt, char *buffer, int size);
void  toLowerStr(char *dst, const char *src);

int   isLeapYearGen(int year);
int   daysInMonthGen(int month, int year);
int   isValidDateGen(int d, int m, int y);
void  getCurrentDate(int *d, int *m, int *y);

#endif /* COMMON_H */
