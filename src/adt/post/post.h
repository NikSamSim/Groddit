#ifndef POST_H
#define POST_H

#include <stdio.h>
#include "../boolean.h"
#include "../user/user.h"
#include "../waktu/waktu.h"
#include "../mesin_kata/mesinkata.h"
#include "../user/user.h"

#define POST_ID_MAX_LEN 16
#define POST_AUTHOR_ID_MAX_LEN 16
#define POST_SUBGRODDIT_ID_MAX_LEN 16
#define POST_TITLE_MAX_LEN 256
#define POST_CONTENT_MAX_LEN 1025

typedef struct {
    char post_id[POST_ID_MAX_LEN];
    char subgroddit_id[POST_SUBGRODDIT_ID_MAX_LEN];
    char author_id[POST_AUTHOR_ID_MAX_LEN];
    char title[POST_TITLE_MAX_LEN];
    char content[POST_CONTENT_MAX_LEN];
    Waktu created_at;
    int upvotes;
    int downvotes;
    User* user;
} Post;

/**
 * Membuat dan menginisialisasi sebuah instance Post.
 * I.S. : p sembarang, semua parameter (kecuali p) terdefinisi.
 * F.S. : p terinisialisasi dengan nilai dari parameter.
 * Semua data string disalin ke dalam struct.
 */
void CreatePost(Post *p,
                char *post_id,
                char *subgroddit_id,
                char *author_id,
                char *title,
                char *content,
                Waktu created_at,
                int upvotes,
                int downvotes,
                User* user);

#endif