#include <stdio.h>
#include "CommentVoting.h"

//Konstruktor
UserVoteAddressComment CreateVotedUser (User *user, int value){
    UserVoteAddressComment node = malloc(sizeof(UserVoteNodeComment));
    if (node != NULL) {
        node->user = user;
        node->value = value;
        node->next = NULL;
    }
    return node;
}


CommentVoting CreateVoteComment (Comment *comment){
    CommentVoting new_vote;

    new_vote.comment=comment;
    new_vote.voters=NULL;

    return new_vote;
}

boolean HasUserVotedComment (CommentVoting vote, User *user){
    UserVoteAddressComment p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return true;
        }
        p=p->next;
    }
    return false;
}

int findUserVoteComment (CommentVoting vote, User *user){
    UserVoteAddressComment p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return p->value;
        }
        p=p->next;
    }
    return 0;
}
