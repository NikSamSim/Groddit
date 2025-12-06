#include "voting_handler.h"
#include "../../adt/mesin_kata/mesinkata.h"
#include "../../adt/user/user.h"
#include <stdio.h>
#include <stdlib.h>


void IntToString(int n, char *buf) {
    sprintf(buf, "%d", n);
}

void UpdateUserKarma(ListUser *LU, char *username, int amount) {
    NodeUser *P = LU->front; 
    while (P != NULL) {
        if (isStrEqual(P->info.username, username)) {
            P->info.karma += amount;
            return;
        }
        P = P->next;
    }
}

AddressKomentar findNodeKomentar(ListKomentar LK, int id) {
    AddressKomentar P = LK; 
    while (P != NULL) {
        if (P->info.comment_id == id) return P;
        P = P->next;
    }
    return NULL;
}

NodePost* findNodePostPtr(ListSubgroddit *LS, char *id) {
    NodeSubgroddit *currSub = LS->front;
    
    while (currSub != NULL) {
        ListPost *currentPostList = &currSub->info.posts;
        NodePost *P = currentPostList->front;
        
        while (P != NULL) {
            if (isStrEqual(P->info.post_id, id)) {
                return P;
            }
            P = P->next;
        }
        currSub = currSub->next;
    }
    return NULL;
}


void ProcessVotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, VoteType type, User *currUser) {
    ADVWORD();
    char *post_id = WordToString(currentWord);
    
    NodePost *P = findNodePostPtr(LS, post_id);
    
    if (P == NULL) {
        printf("Post tidak ditemukan!\n");
        free(post_id); return;
    }

    if (isStrEqual(P->info.author_id, currUser->user_id)) { 
        printf("Anda tidak bisa vote post sendiri!\n");
        free(post_id); return;
    }

    AddressVote history = SearchVote(*LV, currUser->user_id, post_id, VOTE_POST);
    
    if (history == NULL){
        AddVote(LV, currUser->user_id, post_id, VOTE_POST, type);
        
        if (type == VOTE_UP) {
            P->info.upvotes++;
            UpdateUserKarma(LU, P->info.author_id, 1);
        } 
        else {
            P->info.downvotes++;
            UpdateUserKarma(LU, P->info.author_id, -1);
        }
        printf("Berhasil vote post!\n");
        
    } 
    else if (history->vote_type == type) {
        printf("Anda sudah melakukan vote ini sebelumnya!\n");
        
    } 
    else {
        history->vote_type = type;
        
        if (type == VOTE_UP) {
            P->info.downvotes--;
            P->info.upvotes++;
            UpdateUserKarma(LU, P->info.author_id, 2); 
        } 
        else {
            P->info.upvotes--;
            P->info.downvotes++;
            UpdateUserKarma(LU, P->info.author_id, -2);
        }
        printf("Vote berhasil diubah!\n");
    }
    free(post_id);
}

void HandleUpvotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser) {
    ProcessVotePost(LS, LV, LU, VOTE_UP, currUser);
}
void HandleDownvotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser) {
    ProcessVotePost(LS, LV, LU, VOTE_DOWN, currUser);
}

void HandleUndoVotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD();
    char *post_id = WordToString(currentWord);
    
    NodePost *P = findNodePostPtr(LS, post_id);
    if (P == NULL) { printf("Post tidak ditemukan.\n"); free(post_id); return; }

    AddressVote history = SearchVote(*LV, currUser->user_id, post_id, VOTE_POST);
    if (history == NULL) {
        printf("Anda belum pernah vote post ini.\n");
    } 
    else {
        if (history->vote_type == VOTE_UP) {
            P->info.upvotes--;
            UpdateUserKarma(LU, P->info.author_id, -1);
        } 
        else {
            P->info.downvotes--;
            UpdateUserKarma(LU, P->info.author_id, 1);
        }

        RemoveVote(LV, currUser->user_id, post_id, VOTE_POST);
        printf("Vote post dibatalkan.\n");
    }
    free(post_id);
}


void ProcessVoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, VoteType type, User *currUser) {
    ADVWORD(); char *post_id = WordToString(currentWord);
    ADVWORD(); int comment_id = WordToInt(currentWord);

    if (findNodePostPtr(LS, post_id) == NULL) {
        printf("Post tidak ditemukan.\n"); free(post_id); return;
    }

    AddressKomentar C = findNodeKomentar(*LK, comment_id);
    if (C == NULL) {
        printf("Komentar tidak ditemukan.\n"); free(post_id); return;
    }

    char comment_id_str[20];
    IntToString(comment_id, comment_id_str);

    if (isStrEqual(C->info.author_id, currUser->user_id)) {
        printf("Tidak bisa vote komentar sendiri.\n"); free(post_id); return;
    }

    AddressVote history = SearchVote(*LV, currUser->user_id, comment_id_str, VOTE_COMMENT);
    
    if (history == NULL) {
        AddVote(LV, currUser->user_id, comment_id_str, VOTE_COMMENT, type);
        if (type == VOTE_UP) {
            C->info.upvotes++;
            UpdateUserKarma(LU, C->info.author_id, 1);
        } 
        else {
            C->info.downvotes++;
            UpdateUserKarma(LU, C->info.author_id, -1);
        }
        printf("Berhasil vote komentar!\n");
    } 
    else if (history->vote_type == type) {
        printf("Sudah vote sebelumnya.\n");
    } 
    else {
        history->vote_type = type;
        if (type == VOTE_UP) {
            C->info.downvotes--; C->info.upvotes++;
            UpdateUserKarma(LU, C->info.author_id, 2);
        } 
        else {
            C->info.upvotes--; C->info.downvotes++;
            UpdateUserKarma(LU, C->info.author_id, -2);
        }
        printf("Vote komentar diubah!\n");
    }
    free(post_id);
}

void HandleUpvoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser) {
    ProcessVoteComment(LS, LK, LV, LU, VOTE_UP, currUser);
}
void HandleDownvoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser) {
    ProcessVoteComment(LS, LK, LV, LU, VOTE_DOWN, currUser);
}

void HandleUndoVoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser) {
    ADVWORD(); char *post_id = WordToString(currentWord);
    ADVWORD(); int comment_id = WordToInt(currentWord);
    
    if (findNodePostPtr(LS, post_id) == NULL) {
        printf("Post tidak ditemukan.\n"); free(post_id); return;
    }

    AddressKomentar C = findNodeKomentar(*LK, comment_id);
    if (C == NULL) { printf("Komentar tidak ditemukan.\n"); free(post_id); return; }

    char comment_id_str[20];
    IntToString(comment_id, comment_id_str);

    AddressVote history = SearchVote(*LV, currUser->user_id, comment_id_str, VOTE_COMMENT);
    if (history != NULL) {
        if (history->vote_type == VOTE_UP) {
            C->info.upvotes--;
            UpdateUserKarma(LU, C->info.author_id, -1);
        } 
        else {
            C->info.downvotes--;
            UpdateUserKarma(LU, C->info.author_id, 1);
        }
        RemoveVote(LV, currUser->user_id, comment_id_str, VOTE_COMMENT);
        printf("Undo vote berhasil.\n");
    } 
    else {
        printf("Belum pernah vote.\n");
    }
    free(post_id);
}