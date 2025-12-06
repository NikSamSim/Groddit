#include "subgroddit_handler.h"


void CreateSubgrodditCommand(ListSubgroddit* LS, char* name){
    if (name[0] == '\0' || name[1] == '\0'){
        printf("Nama subgroddit minimal harus mengandung 'r/'!\n");
        return;
    }

    if (name[0] != 'r' || name[1] != '/'){
        printf("Nama subgroddit harus diawali 'r/'!\n");
        return;
    }

    if (IsSubgrodditExist(name, *LS)){
        printf("Subgroddit %s sudah ada!\nGunakan nama lain untuk Subgroddit baru.\n", name);
        return;
    }

    char subgrodditID[MAX_SUBGRODDIT_ID];
    GenerateNextSubgrodditID(*LS, subgrodditID);
    Subgroddit newSg = CreateSubgroddit(subgrodditID, name);
    ListSubgrodditPushBack(LS, newSg);

    printf("Subgroddit %s berhasil dibuat!\n", name);
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
}


void ViewSubgrodditCommand(ListSubgroddit LS, ListUser LU, char* name, char* mode, char* order){
    Subgroddit* sg = SearchSubgrodditName(name, LS);
    if (sg == NULL){
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n", name);
        return;
    }

    ListPost posts = sg->posts;
    if (isStrEqual(order, "INCR")){
        if (isStrEqual(mode, "HOT")){

        }
        else if (isStrEqual(mode, "NEW")){

        }
        else{
            printf("Mode %s tidak dikenali!\nGunakan HOT atau NEW sebagai mode yang valid.\n", mode);
            return;
        }
    }
    else if (isStrEqual(order, "DECR")){
        if (isStrEqual(mode, "HOT")){

        }
        else if (isStrEqual(mode, "NEW")){

        }
        else{
            printf("Mode %s tidak dikenali!\nGunakan HOT atau NEW sebagai mode yang valid.\n", mode);
            return;
        }
    }
    else{
        printf("Order %s tidak dikenali!\nGunakan INCR atau DECR sebagai order yang valid.\n", order);
        return;
    }
    printf("═════════════════════════════════════════\n");
    if (isStrEqual(order, "DECR")) printf("Subgroddit: %s (sorted by %s ↓)\n", name, mode);
    else printf("Subgroddit: %s (sorted by %s ↑)\n", name, mode);
    printf("═════════════════════════════════════════\n");


    ListPost sortedPosts = SortListPost(posts, mode, order);
    NodePost* post = sortedPosts.front;
    for (int i = 1; i <= sortedPosts.length; i++){
        char* authorName = FindUsernameById(LU, post->info.author_id);
        if (isStrEqual(mode, "HOT")){
            printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", i, post->info.post_id, post->info.title, post->info.upvotes, post->info.downvotes, authorName);
        }
        else{
            char postTime[16];
            WaktuToString(post->info.created_at, postTime);
            printf("%d. [%s] %s (%s) - oleh %s\n", i, post->info.post_id, post->info.title, postTime, authorName);
        }
        post = post->next;
    }

    printf("═════════════════════════════════════════\n\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
    ListPostFree(&sortedPosts);
}

void HandleCreateSubgrodditCommand(ListSubgroddit* LS){
    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan nama subgroddit. Contoh: CREATE_SUBGRODDIT r/algorithms\n");
        return;
    }
    char *subgrodditName = WordToString(currentWord);

    CreateSubgrodditCommand(LS, subgrodditName);
}

void HandleViewSubgrodditCommand(ListSubgroddit* LS, ListUser* LU){
    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan nama subgroddit. Contoh: VIEW_SUBGRODDIT r/algorithms HOT DECR\n");
        return;
    }
    char *name = WordToString(currentWord);

    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan mode pengurutan. Contoh: VIEW_SUBGRODDIT r/algorithms HOT DECR\n");
        return;
    }
    char *mode = WordToString(currentWord);

    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan order pengurutan. Contoh: VIEW_SUBGRODDIT r/algorithms HOT DECR\n");
        return;
    }
    char *order = WordToString(currentWord);

    ViewSubgrodditCommand(*LS, *LU, name, mode, order);
}


//Fungsi Helper

Subgroddit* SearchSubgrodditName(char* name, ListSubgroddit LS){
    NodeSubgroddit* p = LS.front;
    while (p != NULL){
        if (isStrEqual(p->info.name, name)){
            return &p->info;
        }
        p = p->next;
    }
    return NULL;
}

void GenerateNextSubgrodditID(ListSubgroddit LS, char* buffer){
    int idNum = ListSubgrodditLength(LS) + 1;
    sprintf(buffer, "S%03d", idNum);
}

char* FindUsernameById(ListUser LU, char* targetid){
    NodeUser* p = LU.front;
    while (p != NULL){
        if (isStrEqual(p->info.user_id, targetid)){
            return p->info.username;
        }
        p = p->next;
    }
    return "Username Not Found";
}

ListPost SortListPost(ListPost posts, char* mode, char* order){
    //Membuat ListPost yang telah di sort menggunakan bubble sort
    ListPost newPosts = ListPostCreate();
    NodePost* p = posts.front;
    
    while (p != NULL){
        Post tmp;
        CreatePost(&tmp, p->info.post_id, p->info.subgroddit_id, p->info.author_id, p->info.title, p->info.content, p->info.created_at, p->info.upvotes, p->info.downvotes);
        ListPostPushBack(&newPosts, tmp);
        p = p->next;
    }

    if (ListPostIsEmpty(newPosts)) return posts;

    boolean swapped;
    NodePost* ptr;
    NodePost* lptr = NULL;

    boolean isIncr = false;
    if (isStrEqual(order, "INCR")) isIncr = true;

    if (isStrEqual(mode, "HOT")){
        do {
            swapped = 0;
            ptr = newPosts.front;
            
            while (ptr->next != lptr) {
                boolean swap = false;
                if (isIncr){
                    swap = ptr->info.upvotes < ptr->next->info.upvotes;
                }
                else{
                    swap = ptr->info.upvotes > ptr->next->info.upvotes;
                }

                if (swap) {
                    Post temp = ptr->info;
                    ptr->info = ptr->next->info;
                    ptr->next->info = temp;
                    swapped = true;
                }
                ptr = ptr->next;
            }
            lptr = ptr;
        } while (swapped);
    }
    else{
        do {
            swapped = 0;
            ptr = newPosts.front;
            
            while (ptr->next != lptr) {
                boolean swap = false;

                Waktu timeCur = ptr->info.created_at;
                Waktu timeNext = ptr->next->info.created_at;
                if (isIncr){
                    if (CompareWaktu(timeCur, timeNext) == -1) swap = true;
                }
                else{
                    if (CompareWaktu(timeCur, timeNext) == 1) swap = true;
                }
                if (swap) {
                    Post temp = ptr->info;
                    ptr->info = ptr->next->info;
                    ptr->next->info = temp;
                    swapped = true;
                }
                ptr = ptr->next;
            }
            lptr = ptr;
        } while (swapped);
    }

    NodePost* ptest = newPosts.front;
    while (ptest != NULL){
        ptest = ptest->next;
    }
    return newPosts;
}

boolean IsSubgrodditExist(char* name, ListSubgroddit LS){
    return (SearchSubgrodditName(name, LS) != NULL);
}