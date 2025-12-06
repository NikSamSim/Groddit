#include <stdio.h>
#include "load.h"
#include "../../adt/post/post.h"

static void ConcatPath(char *buffer, char *folder, char *filename) {
    int i = 0, j = 0;
    while (folder[i] != '\0') {
        buffer[i] = folder[i];
        i++;
    }

    if (i > 0 && buffer[i-1] != '/') {
        buffer[i] = '/';
        i++;
    }

    while (filename[j] != '\0') {
        buffer[i] = filename[j];
        i++;
        j++;
    }
    buffer[i] = '\0';
}

static void LoadUsers(char *path, ListUser *l) {
    START_FILE(path);

    if (EOP) {
        printf("File user.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;
        char *uid = WordToString(currentWord);

        ADVWORD_CSV();
        char *uname = WordToString(currentWord);

        ADVWORD_CSV();
        char *pwd = WordToString(currentWord);

        ADVWORD_CSV();
        int karma = WordToInt(currentWord);

        ADVWORD_CSV();
        char *timeStr = WordToString(currentWord);
        Waktu t = ParseWaktuFromString(timeStr);

        User u = CreateUser(uid, uname, pwd, karma, t);
        ListUserPushBack(l, u);

        free(uid);
        free(uname);
        free(pwd);
        free(timeStr);
    }
    printf("Berhasil memuat pengguna dari %s\n", path);
}

static void LoadSubgroddits(char *path, ListSubgroddit *l) {
    START_FILE(path);
    if (EOP) return;

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;
        char *sid = WordToString(currentWord);

        ADVWORD_CSV();
        char *sname = WordToString(currentWord);

        Subgroddit s = CreateSubgroddit(sid, sname);
        s.posts = ListPostCreate();
        ListSubgrodditPushBack(l, s);

        free(sid);
        free(sname);
    }
    printf("Berhasil memuat subgroddit dari %s\n", path);
}

static void LoadPosts(char *path, ListSubgroddit *subgroddits, ListManager *PM) {
    START_FILE(path);
    if (EOP) return;

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    while (!EOP) {

        // 1. ID
        ADVWORD_CSV();
        if (EndWord) break;
        char *pid = WordToString(currentWord);

        // 2. Subgroddit Ref
        ADVWORD_CSV();
        char *sid = WordToString(currentWord);

        // 3. Author Ref
        ADVWORD_CSV();
        char *aid = WordToString(currentWord);

        // 4. Title
        ADVWORD_CSV();
        char *title = WordToString(currentWord);

        // 5. Content
        ADVWORD_CSV();
        char *content = WordToString(currentWord);

        // 6. Created At
        ADVWORD_CSV();
        char *timeStr = WordToString(currentWord);
        Waktu t = ParseWaktuFromString(timeStr);

        // 7. Upvotes
        ADVWORD_CSV();
        int up = WordToInt(currentWord);

        // 8. Downvotes
        ADVWORD_CSV();
        int down = WordToInt(currentWord);
        
        Post p;
        CreatePost(&p, pid, sid, aid, title, content, t, up, down);
        
        CommentTree newTree;
        CreateCommentTree(&newTree);
        ListManagerInsert(PM, p.post_id, newTree);

        NodeSubgroddit *targetNode = ListSubgrodditFindNode(*subgroddits, sid);
        
        if (targetNode != NULL) {
            ListPostPushBack(&targetNode->info.posts, p);
        }

        free(pid);
        free(sid);  
        free(aid); 
        free(title);
        free(content);
        free(timeStr);
    }
    printf("Berhasil memuat post dari %s\n", path);
}

static void LoadComments(char *path, ListManager *PM, ListKomentar *LK) {
    START_FILE(path);

    if (EOP) {
        printf("File comment.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    int commentsLoaded = 0;
    while (!EOP) {
        ADVWORD_CSV(); 
        if (EndWord) break;
        int cid = WordToInt(currentWord);
        
        ADVWORD_CSV(); 
        char *pid = WordToString(currentWord);
        
        ADVWORD_CSV(); 
        char *aid = WordToString(currentWord);
        
        ADVWORD_CSV(); 
        int parent_id = WordToInt(currentWord);
        if (parent_id < 0) parent_id = -1;

        ADVWORD_CSV(); 
        char *content = WordToString(currentWord);
        
        ADVWORD_CSV(); 
        int up = WordToInt(currentWord);
        
        ADVWORD_CSV(); 
        int down = WordToInt(currentWord);
        
        Comment c;
        CommentCreate(&c, cid, pid, aid, parent_id, content, up, down, Now());
        
        InsertLastKomentar(LK, c); 
        
        CommentTree *targetTreePtr = ListManagerGetTreePointer(PM, c.post_id);
        
        if (targetTreePtr != NULL) {
            if (c.parent_comment_id == -1) {
                AddTopLevelComment(targetTreePtr, c);
            } else {
                AddReplyToComment(*targetTreePtr, c.parent_comment_id, c);
            }
        } else {
            printf("Post ID %s tidak ditemukan untuk komentar ID %d.\n", c.post_id, c.comment_id);
        }
        
        commentsLoaded++;
        
        // Bersihkan memori string sementara
        free(pid); 
        free(aid); 
        free(content);
    }
    printf("Berhasil memuat %d komentar dari %s\n", commentsLoaded, path);
}

static void LoadSocial(char *path, SocialGraph *G, ListUser *users) {
    START_FILE(path);

    if (EOP) {
        printf("File social.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    int count = 0;

    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;

        char *follower = WordToString(currentWord);

        ADVWORD_CSV();
        char *following = WordToString(currentWord);
        User *uFollower = ListUserGetPointer(users, follower);
        User *uFollowing = ListUserGetPointer(users, following);

        if (uFollower == NULL || uFollowing == NULL) {
            printf("Warning: Relasi follow (%s -> %s) dilewati karena user tidak ditemukan.\n",
                   follower, following);
        } else {
            PtrSocialNode nFollow = FindUserNode(*G, follower);
            if (nFollow == NULL) AddUserNode(G, uFollower);

            PtrSocialNode nFollowing = FindUserNode(*G, following);
            if (nFollowing == NULL) AddUserNode(G, uFollowing);

            FollowUserNode(G, follower, following);
            count++;
        }

        free(follower);
        free(following);
    }

    printf("Berhasil memuat %d hubungan sosial dari %s\n", count, path);
}

static void LoadVoting(char *path, ListVote *LV) {
    START_FILE(path);

    if (EOP) {
        printf("File voting.csv tidak ditemukan atau kosong di %s.\n", path);
        return;
    }

    // Lewati Header
    while (currentChar != '\n' && !EOP) ADV_FILE();
    ADV_FILE();

    int votesLoaded = 0;
    while (!EOP) {
        ADVWORD_CSV();
        if (EndWord) break;

        // 1. User ID
        char *user_id = WordToString(currentWord);

        // 2. Target Type (POST / COMMENT)
        ADVWORD_CSV();
        char *type_str = WordToString(currentWord);
        TargetType t_type;
        // Manual compare atau pakai strcmp
        if (type_str[0] == 'P') t_type = VOTE_POST;
        else t_type = VOTE_COMMENT;

        // 3. Target ID
        ADVWORD_CSV();
        char *target_id = WordToString(currentWord);

        // 4. Vote Type (UPVOTE / DOWNVOTE)
        ADVWORD_CSV();
        char *vote_str = WordToString(currentWord);
        VoteType v_type;
        if (vote_str[0] == 'U') v_type = VOTE_UP;
        else v_type = VOTE_DOWN;

        // --- MASUKKAN KE VOTE MANAGER ---
        AddVote(LV, user_id, target_id, t_type, v_type);

        free(user_id);
        free(type_str);
        free(target_id);
        free(vote_str);
        votesLoaded++;
    }
    printf("Berhasil memuat %d riwayat voting dari %s\n", votesLoaded, path);
}

void Load(char *folderName, ListUser *users, ListSubgroddit *subgroddits, ListKomentar *komentar, ListManager *manager,SocialGraph *social, ListVote *votes) {
    char path[512];

    ConcatPath(path, folderName, "user.csv");
    LoadUsers(path, users);

    ConcatPath(path, folderName, "subgroddit.csv");
    LoadSubgroddits(path, subgroddits);

    ConcatPath(path, folderName, "post.csv");
    LoadPosts(path, subgroddits, manager);

    ConcatPath(path, folderName, "comment.csv");
    LoadComments(path, manager, komentar);
    
    ConcatPath(path, folderName, "social.csv");
    LoadSocial(path, social, users);

    ConcatPath(path, folderName, "voting.csv");
    LoadVoting(path, votes);

    printf("Proses Load selesai!\n");
}