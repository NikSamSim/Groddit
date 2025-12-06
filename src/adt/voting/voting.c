#include "voting.h"
#include <stdio.h>

void CreateListVote(ListVote *L) {
    L->First = NULL;
}

AddressVote SearchVote(ListVote L, char *user_id, char *target_id, TargetType type) {
    AddressVote P = L.First;
    while (P != NULL) {
        if (isStrEqual(P->user_id,user_id) == 0 && isStrEqual(P->target_id,target_id) == 0 &&
            P->target_type == type) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void AddVote(ListVote *L, char *user_id, char *target_id, TargetType type, VoteType vote) {
    AddressVote P = (AddressVote)malloc(sizeof(VoteNode));
    if (P != NULL) {
        StrCpy(P->user_id, user_id, MAX_ID_LEN);
        StrCpy(P->target_id, target_id, MAX_ID_LEN);
        P->target_type = type;
        P->vote_type = vote;
        
        P->next = L->First;
        L->First = P;
    }
}

void RemoveVote(ListVote *L, char *user_id, char *target_id, TargetType type) {
    AddressVote P = L->First;
    AddressVote Prec = NULL;

    while (P != NULL) {
        if (isStrEqual(P->user_id,user_id) == 0 && isStrEqual(P->target_id,target_id) == 0 &&
            P->target_type == type) {
            
            if (Prec == NULL) {
                L->First = P->next;
            }
            else {
                Prec->next = P->next;
            }
            free(P);
            return;
        }
        Prec = P;
        P = P->next;
    }
}