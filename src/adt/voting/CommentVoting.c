#include <stdio.h>
#include <stdlib.h>
#include "CommentVoting.h"

// ==================
//  Storage Voting
// ==================

typedef struct CommentVotingNode *CommentVotingNodeAddress;

typedef struct CommentVotingNode {
    CommentVoting vote;
    CommentVotingNodeAddress next;
} CommentVotingNode;

static CommentVotingNodeAddress commentVotingHead = NULL;

static CommentVoting *GetOrCreateCommentVoting(int id_comment, char *author_id) {
    CommentVotingNodeAddress p = commentVotingHead;

    while (p != NULL) {
        if (p->vote.id_comment == id_comment) {
            return &(p->vote);
        }
        p = p->next;
    }

    CommentVotingNodeAddress newNode = (CommentVotingNodeAddress) malloc(sizeof(CommentVotingNode));
    if (newNode == NULL) {
        return NULL;
    }

    newNode->vote = CreateVoteComment(author_id, id_comment);
    newNode->next = commentVotingHead;
    commentVotingHead = newNode;

    return &(newNode->vote);
}

// ==================
//  ADT dasar
// ==================

// Konstruktor
UserVoteAddressComment CreateVotedUserComment(User *user, int value) {
    UserVoteAddressComment node = (UserVoteAddressComment) malloc(sizeof(UserVoteNodeComment));
    if (node != NULL) {
        node->user = user;
        node->value = value;
        node->next = NULL;
    }
    return node;
}

CommentVoting CreateVoteComment(char *author_id, int id_comment) {
    CommentVoting new_vote;

    StrCpy(new_vote.author_id, author_id, MAX_USER_ID);
    new_vote.id_comment = id_comment;
    new_vote.voters = NULL;

    return new_vote;
}

boolean HasUserVotedComment(CommentVoting vote, User *user) {
    UserVoteAddressComment p = vote.voters;
    while (p != NULL) {
        if (p->user == user) {
            return true;
        }
        p = p->next;
    }
    return false;
}

int findUserVoteComment(CommentVoting vote, User *user) {
    UserVoteAddressComment p = vote.voters;
    while (p != NULL) {
        if (p->user == user) {
            return p->value;
        }
        p = p->next;
    }
    return 0;
}

void upvoteComment(CommentVoting *vote, User *user, ListUser L, ListKomentar C) {

    if (isStrEqual(vote->author_id, user->user_id)) {
        printf("Anda tidak dapat memberikan vote pada comment Anda sendiri!");
        return;
    }

    if (!HasUserVotedComment(*vote, user)) {
        UserVoteAddressComment voted_user = CreateVotedUserComment(user, 1);
        if (voted_user == NULL) {
            return;
        }

        User newData = ListUserGet(L, ListUserFind(L, vote->author_id));
        newData.karma += 1;
        ListUserSet(L, ListUserFind(L, vote->author_id), newData);

        Comment new_comment = GetCommentFromList(C, vote->id_comment);
        new_comment.upvotes += 1;
        SetListKomentar(C, GetIdxComment(C, vote->id_comment), new_comment);

        if (vote->voters == NULL) {
            vote->voters = voted_user;
        } 
        else {
            UserVoteAddressComment p = vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = voted_user;
        }
        printf("Anda berhasil memberikan upvote pada comment %d di Post %s",
               vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
    } 
    else {
        if (findUserVoteComment(*vote, user) == 1) {
            printf("Anda sudah memberi upvote pada comment %d di Post %s",
                   vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
        } 
        else {
            User newData = ListUserGet(L, ListUserFind(L, vote->author_id));
            newData.karma += 2;
            ListUserSet(L, ListUserFind(L, vote->author_id), newData);

            Comment new_comment = GetCommentFromList(C, vote->id_comment);
            new_comment.upvotes += 1;
            new_comment.downvotes -= 1;
            SetListKomentar(C, GetIdxComment(C, vote->id_comment), new_comment);

            UserVoteAddressComment p = vote->voters;
            while (p != NULL) {
                if (p->user == user) {
                    p->value = 1;
                    break;
                }
                p = p->next;
            }
            printf("Vote Anda pada comment %d %s berhasil diubah menjadi upvote",
                   vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
        }
    }
}

void downvoteComment(CommentVoting *vote, User *user, ListUser L, ListKomentar C) {

    if (isStrEqual(vote->author_id, user->user_id)) {
        printf("Anda tidak dapat memberikan vote pada comment Anda sendiri!");
        return;
    }

    if (!HasUserVotedComment(*vote, user)) {
        UserVoteAddressComment voted_user = CreateVotedUserComment(user, -1);
        if (voted_user == NULL) {
            return;
        }

        User newData = ListUserGet(L, ListUserFind(L, vote->author_id));
        newData.karma -= 1;
        ListUserSet(L, ListUserFind(L, vote->author_id), newData);

        Comment new_comment = GetCommentFromList(C, vote->id_comment);
        new_comment.downvotes += 1;
        SetListKomentar(C, GetIdxComment(C, vote->id_comment), new_comment);

        if (vote->voters == NULL) {
            vote->voters = voted_user;
        }
        else {
            UserVoteAddressComment p = vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = voted_user;
        }
        printf("Anda berhasil memberikan downvote pada comment %d di Post %s",
               vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
    } 
    else {
        if (findUserVoteComment(*vote, user) == -1) {
            printf("Anda sudah memberi downvote pada comment %d di Post %s",
                   vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
        }
        else {
            User newData = ListUserGet(L, ListUserFind(L, vote->author_id));
            newData.karma -= 2;
            ListUserSet(L, ListUserFind(L, vote->author_id), newData);

            Comment new_comment = GetCommentFromList(C, vote->id_comment);
            new_comment.downvotes += 1;
            new_comment.upvotes -= 1;
            SetListKomentar(C, GetIdxComment(C, vote->id_comment), new_comment);

            UserVoteAddressComment p = vote->voters;
            while (p != NULL) {
                if (p->user == user) {
                    p->value = -1;
                    break;
                }
                p = p->next;
            }
            printf("Vote Anda pada comment %d %s berhasil diubah menjadi downvote",
                   vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
        }
    }
}

void undovoteComment(CommentVoting *vote, User *user, ListUser L, ListKomentar C) {
    if (!HasUserVotedComment(*vote, user)) {
        printf("Anda belum memberikan vote pada comment %d di Post %s",
               vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
        return;
    }

    UserVoteAddressComment prev = NULL;
    UserVoteAddressComment curr = vote->voters;

    while (curr != NULL && curr->user != user) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        return;
    }

    if (curr->value == 1) {
        User newData = ListUserGet(L, ListUserFind(L, vote->author_id));
        newData.karma -= 1;
        ListUserSet(L, ListUserFind(L, vote->author_id), newData);

        Comment new_comment = GetCommentFromList(C, vote->id_comment);
        new_comment.upvotes -= 1;
        SetListKomentar(C, GetIdxComment(C, vote->id_comment), new_comment);
    } 
    else if (curr->value == -1) {
        User newData = ListUserGet(L, ListUserFind(L, vote->author_id));
        newData.karma += 1;
        ListUserSet(L, ListUserFind(L, vote->author_id), newData);

        Comment new_comment = GetCommentFromList(C, vote->id_comment);
        new_comment.downvotes -= 1;
        SetListKomentar(C, GetIdxComment(C, vote->id_comment), new_comment);
    }

    if (prev == NULL) {
        vote->voters = curr->next;
    } 
    else {
        prev->next = curr->next;
    }

    free(curr);

    printf("Vote Anda pada comment %d %s berhasil dibatalkan.\n",
           vote->id_comment, GetCommentFromList(C, vote->id_comment).post_id);
}

// ======================
//  HANDLE COMMAND
// ======================
// Format input (satu baris, sesuai spesifikasi):
//   UPVOTE_COMMENT   <POST_ID> <COMMENT_ID>;
//   DOWNVOTE_COMMENT <POST_ID> <COMMENT_ID>;
//   UNDO_VOTE_COMMENT <POST_ID> <COMMENT_ID>;
// currentWord saat masuk ke fungsi ini masih berisi nama command.

static void readPostIdAndCommentId(char **postIdOut, int *commentIdOut) {
    // Baca POST_ID
    ADVWORD();
    if (EndWord) {
        *postIdOut = NULL;
        *commentIdOut = -1;
        return;
    }
    *postIdOut = WordToString(currentWord);

    // Baca COMMENT_ID
    ADVWORD();
    if (EndWord) {
        free(*postIdOut);
        *postIdOut = NULL;
        *commentIdOut = -1;
        return;
    }
    *commentIdOut = WordToInt(currentWord);
}

void HandleUpvoteCommentCommand(ListKomentar *LK, ListUser *LU, User *currUser) {
    char *postId;
    int commentId;

    readPostIdAndCommentId(&postId, &commentId);
    if (postId == NULL) {
        printf("Masukan UPVOTE_COMMENT tidak lengkap.\n");
        return;
    }

    if (currUser == NULL) {
        printf("Anda harus LOGIN terlebih dahulu untuk melakukan voting komentar.\n");
        free(postId);
        return;
    }

    Comment target = GetCommentFromList(*LK, commentId);
    if (target.comment_id == 0 || !isStrEqual(target.post_id, postId)) {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", commentId, postId);
        free(postId);
        return;
    }

    CommentVoting *cv = GetOrCreateCommentVoting(commentId, target.author_id);
    if (cv != NULL) {
        upvoteComment(cv, currUser, *LU, *LK);
        printf("\n");
    }

    free(postId);
}

void HandleDownvoteCommentCommand(ListKomentar *LK, ListUser *LU, User *currUser) {
    char *postId;
    int commentId;

    readPostIdAndCommentId(&postId, &commentId);
    if (postId == NULL) {
        printf("Masukan DOWNVOTE_COMMENT tidak lengkap.\n");
        return;
    }

    if (currUser == NULL) {
        printf("Anda harus LOGIN terlebih dahulu untuk melakukan voting komentar.\n");
        free(postId);
        return;
    }

    Comment target = GetCommentFromList(*LK, commentId);
    if (target.comment_id == 0 || !isStrEqual(target.post_id, postId)) {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", commentId, postId);
        free(postId);
        return;
    }

    CommentVoting *cv = GetOrCreateCommentVoting(commentId, target.author_id);
    if (cv != NULL) {
        downvoteComment(cv, currUser, *LU, *LK);
        printf("\n");
    }

    free(postId);
}

void HandleUndovoteCommentCommand(ListKomentar *LK, ListUser *LU, User *currUser) {
    char *postId;
    int commentId;

    readPostIdAndCommentId(&postId, &commentId);
    if (postId == NULL) {
        printf("Masukan UNDO_VOTE_COMMENT tidak lengkap.\n");
        return;
    }

    if (currUser == NULL) {
        printf("Anda harus LOGIN terlebih dahulu untuk melakukan voting komentar.\n");
        free(postId);
        return;
    }

    Comment target = GetCommentFromList(*LK, commentId);
    if (target.comment_id == 0 || !isStrEqual(target.post_id, postId)) {
        printf("Komentar #%d tidak ditemukan pada post [%s]!\n", commentId, postId);
        free(postId);
        return;
    }

    CommentVoting *cv = GetOrCreateCommentVoting(commentId, target.author_id);
    if (cv != NULL) {
        undovoteComment(cv, currUser, *LU, *LK);
        printf("\n");
    }

    free(postId);
}
