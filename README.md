# Digital-Evidence-Management-System
# Digital Evidence Management System (C)

A modular, console-based system for managing law-enforcement style
case files and evidence chain-of-custody records, written in pure C
(C99, standard library only — no external dependencies).

## Project Structure

```
Digital-Evidence-Management-System-C/
│
├── include/
│   ├── common.h      # shared constants, structs, globals, generic utils
│   ├── login.h        # authentication declarations
│   ├── case.h           # case CRUD declarations
│   ├── officer.h         # officer CRUD declarations
│   ├── evidence.h          # evidence CRUD declarations
│   ├── search.h              # keyword/cross-reference search declarations
│   ├── report.h                # reporting declarations
│   ├── graph.h                  # ASCII chart declarations
│   └── file.h                     # persistence declarations
│
├── src/
│   ├── main.c        # entry point, globals, generic utils, menu loop
│   ├── login.c         # first-time admin setup, login/logout
│   ├── case.c            # case management
│   ├── officer.c           # officer management
│   ├── evidence.c            # evidence + chain-of-custody status
│   ├── search.c                 # keyword & badge cross-reference search
│   ├── report.c                   # case/officer/evidence reports
│   ├── graph.c                      # ASCII bar charts
│   └── file.c                          # cases.dat/officers.dat/evidence.dat I/O
│
├── data/
│   ├── officers.dat  # binary officer records (created/updated at runtime)
│   ├── cases.dat       # binary case records
│   └── evidence.dat      # binary evidence records
│
├── README.md
├── LICENSE
└── .gitignore
```

## Features

**Authentication**
- First run: no officer accounts exist, so the program walks you
  through creating the first Admin account.
- All later runs require logging in with a username/password tied to
  an officer record. Three failed attempts and the program exits.

**Case management**
- Add / view / update status (Open, Under Investigation, Closed) / delete
- Cases with linked evidence cannot be deleted until that evidence is
  removed or reassigned, to avoid orphaned evidence records.

**Evidence management**
- Add evidence linked to an existing case, with type (Physical, Digital,
  Document, Biological, Other) and a chain-of-custody status (In Custody,
  Released, Transferred, Disposed).
- View all evidence for one case, or across the whole system.

**Officer management**
- Add, view, update officer records.
- Deactivating an officer is a *soft delete* (the `active` flag is
  cleared) — history involving that officer (cases, evidence) is never
  orphaned, and deactivated accounts can no longer log in.
- Adding and deactivating officers is restricted to accounts with the
  `Admin` rank.

**Search**
- Keyword search across case titles/descriptions
- Keyword search across evidence descriptions/types
- Pull everything (cases + evidence) tied to one officer's badge number

**Reports & charts**
- Case status breakdown (Open/Under Investigation/Closed counts)
- Officer workload report (cases assigned + evidence collected, per officer)
- Evidence custody-status and by-type breakdown
- ASCII bar chart: cases opened per month for a chosen year
- ASCII bar chart: evidence counts by type

## Build

From the project root:

```bash
gcc -Wall -Wextra -Iinclude src/*.c -o dems
```

## Run

Run it **from the project root** (so the relative `data/` paths resolve):

```bash
./dems
```

On the very first run, you'll be asked to create the initial Admin
account (badge number, name, contact, username, password). Use those
credentials to log in afterward.

## Example Usage

This is real, unedited output from an actual run of the program —
creating the first admin account, logging in, opening a case, logging
a piece of evidence against it, viewing the case with its linked
evidence, and pulling a status report.

```
==============================================
 No officer accounts found.
 Let's create the first Admin account.
==============================================
Badge number: 100
Full name: Admin User
Contact number/email: admin@example.com
Choose a username: admin
Choose a password: admin123

Admin account created. Please log in.

----------- LOGIN (attempt 1 of 3) -----------
Username: admin
Password: admin123

Welcome, Admin User (Admin).

==================================================
     DIGITAL EVIDENCE MANAGEMENT SYSTEM
     Logged in as: Admin User (Admin)
==================================================
 -- Cases --
  1. Add Case
  2. View All Cases
  3. View Case Details (with linked evidence)
  4. Update Case Status
  5. Delete Case
 -- Evidence --
  6. Add Evidence
  7. View Evidence for a Case
  8. View All Evidence
  9. Update Evidence Status
 10. Delete Evidence
 -- Officers --
 11. Add Officer          [Admin only]
 12. View Officers
 13. Update Officer
 14. Deactivate Officer   [Admin only]
 -- Search --
 15. Search Cases by Keyword
 16. Search Evidence by Keyword
 17. Search Everything by Officer Badge
 -- Reports & Charts --
 18. Case Status Report
 19. Officer Workload Report
 20. Evidence Custody Report
 21. Cases-per-Month Chart
 22. Evidence-by-Type Chart
 -- Session --
 23. Logout
 24. Exit
==================================================
Choose an option (1-24): 1
Case title: Case Alpha - Burglary
Description: Break-in reported at downtown warehouse
Use today's date as the date opened? (1=Yes, 0=Enter manually): 1

Case #1 created and assigned to you.

Choose an option (1-24): 6
Case ID this evidence belongs to: 1
Description: Bloody knife found at crime scene
Type: 1.Physical 2.Digital 3.Document 4.Biological 5.Other
Choose type: 1
Use today's date as date collected? (1=Yes, 0=Enter manually): 1
Storage location (e.g. Locker A-12): Locker A-12

Evidence #1 logged and linked to case #1.

Choose an option (1-24): 3
Enter case ID: 1
--------------------------------------------
Case #1 [Open]
Title      : Case Alpha - Burglary
Description: Break-in reported at downtown warehouse
Opened on  : 26-07-2026
Assigned to: Admin User (Badge #100)

Linked evidence:
--------------------------------------------
#1  Evidence #1 [In Custody]
Linked case : #1
Type        : Physical
Description : Bloody knife found at crime scene
Collected on: 26-07-2026
Collected by: Admin User (Badge #100)
Location    : Locker A-12

Choose an option (1-24): 18

============= CASE STATUS REPORT =============
Total cases          : 1
Open                 : 1
Under Investigation  : 0
Closed               : 0
================================================

Choose an option (1-24): 24

Goodbye!
```

Notice how the case automatically shows its linked evidence in option 3
— that's the case/evidence relationship (`caseId`) in action — and how
the status report reflects the one case in the "Open" state without
any extra setup.

## Important disclaimer

This is an educational/demo project, **not** a production-grade or
legally admissible evidence-management system:

- Passwords are stored and compared as **plain text** in
  `data/officers.dat`, with no hashing or salting. Do not reuse a real
  password when testing this, and do not deploy this as-is anywhere
  real credentials or real case data would be at risk.
- There's no encryption at rest, no audit-logging of who changed what
  and when, and no network security — everything lives in local
  binary files.
- A genuine chain-of-custody system for real evidence would need
  cryptographic hashing (e.g., SHA-256) of evidence contents, signed
  timestamps, tamper-evident audit logs, and role-based access control
  well beyond what's implemented here.

## Notes

- Data files use paths relative to the current working directory
  (`data/officers.dat`, etc.), so always launch the compiled binary
  from inside `Digital-Evidence-Management-System-C/`.
- `MAX_OFFICERS` (100), `MAX_CASES` (300), and `MAX_EVIDENCE` (500) can
  be changed in `include/common.h` if you need more capacity.

