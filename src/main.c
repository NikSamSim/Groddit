#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "core/load/load.h"
#include "core/save/save.h"
#include "core/command/command.h"
#include "adt/list_berkait/linked_list_user.h"
#include "adt/list_berkait/linked_list_subgroddit.h"
#include "adt/post_comment/post_comment_manager.h"
#include "adt/comment_tree/list_komentar.h"
#include "adt/graph/graph_social.h"
#include "adt/voting/voting.h"

int main() {
    ListUser daftarUser = ListUserCreate();
    ListSubgroddit daftarSubgroddit = ListSubgrodditCreate();
    ListKomentar daftarKomentar;
    CreateListKomentar(&daftarKomentar);
    ListManager commentManager = ListManagerCreate();
    SocialGraph socialGraph;
    CreateSocialGraph(&socialGraph);
    ListVote daftarVote;
    CreateListVote(&daftarVote);
    
    User *currentUser = NULL;

    printf("Selamat datang di Groddit!\n");
    printOpening();
    printf("Silakan LOAD data terlebih dahulu atau mulai perintah.\n");

    while(1) {
        printf(">> ");
        InputCommand(&daftarSubgroddit, &commentManager, &daftarKomentar, &currentUser, &daftarUser, &socialGraph, &daftarVote);
    }

    return 0;
}