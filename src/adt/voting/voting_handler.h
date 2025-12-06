#ifndef VOTE_HANDLER_H
#define VOTE_HANDLER_H

#include "../../adt/list_berkait/linked_list_post.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/comment_tree/list_komentar.h"
#include "../../adt/voting/voting.h"
#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/user/user.h"

void HandleUpvotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser);
void HandleDownvotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser);
void HandleUndoVotePost(ListSubgroddit *LS, ListVote *LV, ListUser *LU, User *currUser);

void HandleUpvoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser);
void HandleDownvoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser);
void HandleUndoVoteComment(ListSubgroddit *LS, ListKomentar *LK, ListVote *LV, ListUser *LU, User *currUser);

#endif