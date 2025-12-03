#include <stdio.h>
#include "PostVoting.h"
#include <stdlib.h>

//Konstruktor
UserVoteAddressPost CreateVotedUser (User *user, int value){
    UserVoteAddressPost node = malloc(sizeof(UserVoteNodePost));
    if (node != NULL) {
        node->user = user;
        node->value = value;
        node->next = NULL;
    }
    return node;
}

PostVoting CreateVotePost (Post *post){
    PostVoting new_vote;

    new_vote.post=post;
    new_vote.voters=NULL;

    return new_vote;
}


//Selektor
const char* GetPostIdPost (const PostVoting *vote){
    return vote->post->post_id;
}


boolean HasUserVotedPost (PostVoting vote, User *user){
    UserVoteAddressPost p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return true;
        }
        p=p->next;
    }
    return false;
}

int findUserVotePost (PostVoting vote, User *user){
    UserVoteAddressPost p;
    p=vote.voters;
    while (p!=NULL){
        if (p->user==user){
            return p->value;
        }
        p=p->next;
    }
    return 0;
}
