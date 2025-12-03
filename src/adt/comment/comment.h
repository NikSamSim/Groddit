#ifndef COMMENT_H
#define COMMENT_H
#include <stdio.h>
#include "../boolean.h"
#include "../waktu/waktu.h"
#include "../mesin_kata/mesinkata.h"
#include "../post/post.h"
#include "../user/user.h"

#define POST_ID_MAX_LEN 16
#define COMMENT_AUTHOR_ID_MAX_LEN 16
#define COMMENT_CONTENT_MAX_LEN 1025

typedef struct {
    int comment_id;
    char post_id[POST_ID_MAX_LEN];
    char author_id[COMMENT_AUTHOR_ID_MAX_LEN];
    int parent_comment_id;
    int idx;
    char content[COMMENT_CONTENT_MAX_LEN];
    int upvotes;
    int downvotes;
    Waktu created_at;
    User* user;
    Post* post;
} Comment;

void CommentCreate (Comment *c,int comment_id, char *post_id, char *author_id, int parent_comment_id, int idx, char *content, int upvotes, int downvotes, Waktu created_at, User *user, Post *post); 

#endif