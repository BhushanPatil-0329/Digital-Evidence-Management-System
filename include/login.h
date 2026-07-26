/* ============================================================
   login.h
   Authentication: first-time admin setup, login, logout,
   and session-state queries.
   ============================================================ */

#ifndef LOGIN_H
#define LOGIN_H

void firstTimeSetup(void);      /* create the first admin officer if none exist */
int  loginUser(void);           /* returns 1 on success, 0 if attempts exhausted */
void logoutUser(void);
int  isLoggedIn(void);
int  isCurrentUserAdmin(void);
const char *currentOfficerName(void);

#endif /* LOGIN_H */
