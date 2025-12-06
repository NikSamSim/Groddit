#ifndef POST_VOTING_H
#define POST_VOTING_H
#include <stdio.h>
#include "../post/post.h"
#include "../user/user.h"
#include "../boolean.h"
#include "../list_berkait/linked_list_user.h"
#include "../list_berkait/linked_list_post.h"
#include "../mesin_kata/mesinkata.h"

typedef struct tUserVoteNodePost *UserVoteAddressPost;

typedef struct tUserVoteNodePost {
    User *user;
    int value; //1 upvote, -1 downvote
    UserVoteAddressPost next;
} UserVoteNodePost;

typedef struct {
    char author_id[MAX_USER_ID];
    char id_post[POST_ID_MAX_LEN];
    UserVoteAddressPost voters; 
} PostVoting;

// Konstruktor
UserVoteAddressPost CreateVotedUserPost(User *user, int value);
PostVoting CreateVotePost(char *author_id, char *id_post);

//Operator
boolean HasUserVotedPost(PostVoting vote, User *user);
int findUserVotePost(PostVoting vote, User *user);

void upvotePost(PostVoting *vote, User *user, ListUser L, ListPost P);

void downvotePost(PostVoting *vote, User *user, ListUser L, ListPost P);

void undovotePost(PostVoting *vote, User *user, ListUser L, ListPost P);

void HandleUpvotePostCommand(ListPost *LP, ListUser *LU, User *currUser);

void HandleDownvotePostCommand(ListPost *LP, ListUser *LU, User *currUser);

void HandleUndovotePostCommand(ListPost *LP, ListUser *LU, User *currUser);

#endif
