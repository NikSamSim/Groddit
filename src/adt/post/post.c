#include <stdio.h>
#include "post.h"

void CreatePost(Post *p,
                char *post_id,
                char *subgroddit_id,
                char *author_id,
                char *title,
                char *content,
                Waktu created_at,
                int upvotes,
                int downvotes,
                User* user)
{
    StrCpy(p->post_id, post_id, POST_ID_MAX_LEN);
    StrCpy(p->subgroddit_id, subgroddit_id, POST_SUBGRODDIT_ID_MAX_LEN);
    StrCpy(p->author_id, author_id, POST_AUTHOR_ID_MAX_LEN);
    StrCpy(p->title, title, POST_TITLE_MAX_LEN);
    StrCpy(p->content, content, POST_CONTENT_MAX_LEN);
    
    p->created_at = created_at;
    p->upvotes = upvotes;
    p->downvotes = downvotes;
    p->user=user;
}