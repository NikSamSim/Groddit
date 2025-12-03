#ifndef COMMENT_VOTING_H
#define COMMENT_VOTING_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../comment/comment.h"

typedef struct tUserVoteNodeComment *UserVoteAddressComment;

typedef struct tUserVoteNodeComment {
    User *user;
    int value; //1 upvote, -1 downvote
    UserVoteAddressComment next;
} UserVoteNodeComment;

typedef struct
{
    Comment* comment;
    UserVoteAddressComment voters;
} CommentVoting;

//Konstruktor
UserVoteAddressComment CreateVotedUser(User *user, int value);

CommentVoting CreateVoteComment(Comment *comment);

boolean HasUserVotedComment (CommentVoting vote, User *user);

int findUserVoteComment (CommentVoting vote, User *user);

#endif