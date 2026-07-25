/* ============================================================
   evidence.h
   Manage evidence items linked to cases (chain-of-custody
   status tracking).
   ============================================================ */

#ifndef EVIDENCE_H
#define EVIDENCE_H

#include "common.h"

void addEvidence(void);
void viewEvidenceForCase(void);
void viewAllEvidence(void);
void updateEvidenceStatus(void);
void deleteEvidence(void);

int  findEvidenceIndexById(int evidenceId);
void printEvidence(const Evidence *e, int index);

#endif /* EVIDENCE_H */
