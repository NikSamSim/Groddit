/* File: perintah.h */

#ifndef COMMAND_H
#define COMMAND_H

#include "../load/load.h"
#include "../save/save.h"
#include "../../main.h"
#include "../comment_handler/comment_handler.h"
#include "../post_handler/post_handler.h"
#include "../profile_handler/profile_handler.h"
#include "../user_handler/user_handler.h"
#include "../social_handler/social_handler.h"
#include "../subgroddit_handler/subgroddit_handler.h"
#include "../help_handler/help_handler.h"
#include "../../adt/voting/voting_handler.h"

typedef enum {
    REGISTER,
    LOGIN,
    LOGOUT,
    QUIT,
    PROFILE,
    POST,
    VIEW_POST,
    DELETE_POST,
    CREATE_SUBGRODDIT,
    VIEW_SUBGRODDIT,
    COMMENT,
    DELETE_COMMENT,
    UPVOTE_POST,
    DOWNVOTE_POST,
    UNDOVOTE_POST,
    UPVOTE_COMMENT,
    DOWNVOTE_COMMENT,
    UNDOVOTE_COMMENT,
    FOLLOW,
    UNFOLLOW,
    FOLLOWERS,
    FOLLOWING,
    SAVE,
    LOAD,
    INVALID,
    HELP
} command_state;

command_state FindState(Word perintah);

void InputCommand(ListSubgroddit *LS, ListManager *PM, ListKomentar *LK, User **currentUser, ListUser *LU, SocialGraph *SG, ListVote *LV);

#endif