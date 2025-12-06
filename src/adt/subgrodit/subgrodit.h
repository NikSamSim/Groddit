#ifndef SUBGRODIT_H
#define SUBGRODIT_H
#include <stdio.h>
#include "../mesin_kata/mesinkata.h"
#include "../list_berkait/linked_list_post.h"
#include "../user/user.h"

#define MAX_SUBGRODDIT_ID 16
#define MAX_SUBGRODDIT_NAME_LEN 256

typedef struct Subgroddit{
    char subgroddit_id[MAX_SUBGRODDIT_ID];
    char name[MAX_SUBGRODDIT_NAME_LEN];
    ListPost posts;
} Subgroddit;

Subgroddit CreateSubgroddit(const char* subgroddit_id, const char* name);

#endif