#include <stdio.h>
#include "../user/user.h"
#include "../post/post.h"
#include "../comment/comment.h"
#include "CommentVoting.h"
#include <stdlib.h>

void upvoteComment (CommentVoting *vote, User *user){

    if (vote->comment->user==user){
        printf("Anda tidak dapat memberikan vote pada comment Anda sendiri!");
        return;
    }

    if (!HasUserVotedComment(*vote, user)){
        UserVoteAddressComment voted_user=CreateVotedUser(user,1);
        if (voted_user==NULL) {
            return;
        }


        vote->comment->upvotes+=1;
        vote->comment->user->karma+=1;

        if (vote->voters==NULL){
            vote->voters=voted_user;
        }
        else{
            UserVoteAddressComment p=vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next=voted_user;
        }
        printf("Anda berhasil memberikan upvote pada comment %d di Post %s",vote->comment->idx,vote->comment->post->post_id);
    }
    else{
        if (findUserVoteComment(*vote, user)==1){
            printf("Anda sudah memberi upvote pada comment %d di Post %s",vote->comment->idx,vote->comment->post->post_id);
        }
        else{
            vote->comment->downvotes-=1;
            vote->comment->upvotes+=1;
            vote->comment->user->karma+=2;
            UserVoteAddressComment p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=1;
                    break;
                }   
                p=p->next;
            }
            printf("Vote Anda pada comment %d %s berhasil diubah menjadi upvote",vote->comment->idx,vote->comment->post->post_id);
        }
    }

}

void downvoteComment (CommentVoting *vote, User *user){
    
    if (vote->comment->user==user){
        printf("Anda tidak dapat memberikan vote pada comment Anda sendiri!");
        return;
    }

    if (!HasUserVotedComment(*vote, user)){
        UserVoteAddressComment voted_user=CreateVotedUser(user,-1);
        if (voted_user == NULL) {
            return;
        }

        vote->comment->downvotes+=1;
        vote->comment->user->karma-=1;

        if (vote->voters==NULL){
            vote->voters=voted_user;
        }
        else{
            UserVoteAddressComment p=vote->voters;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next=voted_user;
        }
        printf("Anda berhasil memberikan downvote pada comment %d di Post %s",vote->comment->idx,vote->comment->post->post_id);
    }
    else{
        if (findUserVoteComment(*vote, user)==-1){
            printf("Anda sudah memberi downvote pada comment %d di Post %s",vote->comment->idx,vote->comment->post->post_id);
        }
        else{
            vote->comment->downvotes+=1;
            vote->comment->upvotes-=1;
            vote->comment->user->karma-=2;
            UserVoteAddressComment p=vote->voters;
            while (p!=NULL) {
                if (p->user==user){
                    p->value=-1;
                    break;
                }
                p=p->next;
            }
            printf("Vote Anda pada comment %d %s berhasil diubah menjadi downvote",vote->comment->idx,vote->comment->post->post_id);
        }
    }

}

void undovoteComment(CommentVoting *vote, User *user) {
    if (!HasUserVotedComment(*vote, user)) {
        printf("Anda belum memberikan vote pada comment %d di Post %s",vote->comment->idx,vote->comment->post->post_id);
        return;
    }

    UserVoteAddressComment prev=NULL;
    UserVoteAddressComment curr=vote->voters;

    while (curr != NULL && curr->user != user) {
        prev = curr;
        curr = curr->next;
    }

    if(curr==NULL){
        return;
    }

    if (curr->value==1) {
        vote->comment->upvotes-=1;
        vote->comment->user->karma-=1;
    } 
    else if (curr->value==-1) {
        vote->comment->downvotes-=1;
        vote->comment->user->karma+=1;
    }

    if (prev == NULL) {
        vote->voters=curr->next;
    } 
    else {
        prev->next=curr->next;
    }

    free(curr);

    printf("Vote Anda pada comment %d %s berhasil dibatalkan.\n", vote->comment->idx,vote->comment->post->post_id);
}