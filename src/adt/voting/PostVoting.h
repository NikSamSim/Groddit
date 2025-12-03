#ifndef POST_VOTING_H
#define POST_VOTING_H
#include <stdio.h>
#include <string.h>
#include "../post/post.h"
#include "../user/user.h"
#include "../boolean.h"

typedef struct tUserVoteNodePost *UserVoteAddressPost;

typedef struct tUserVoteNodePost {
    User *user;
    int value; //1 upvote, -1 downvote
    UserVoteAddressPost next;
} UserVoteNodePost;

typedef struct
{
    Post *post;
    UserVoteAddressPost voters; 
} PostVoting;

//Konstruktor
UserVoteAddressPost CreateVotedUser(User *user, int value);

PostVoting CreateVotePost(Post *post);

//Selektor
const char* GetPostIdPost(const PostVoting *vote);


//Operator
boolean HasUserVotedPost (PostVoting vote, User *user);

int findUserVotePost (PostVoting vote, User *user);

#endif