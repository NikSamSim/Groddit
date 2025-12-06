#include "command.h"

command_state FindState(Word command) {
    if (isWordStrEqual(command, "REGISTER")) return REGISTER;
    if (isWordStrEqual(command, "LOGIN")) return LOGIN;
    if (isWordStrEqual(command, "LOGOUT")) return LOGOUT;
    if (isWordStrEqual(command, "QUIT")) return QUIT;
    if (isWordStrEqual(command, "POST")) return POST;
    if (isWordStrEqual(command, "PROFILE")) return PROFILE;
    if (isWordStrEqual(command, "VIEW_POST")) return VIEW_POST;
    if (isWordStrEqual(command, "DELETE_POST")) return DELETE_POST;
    if (isWordStrEqual(command, "CREATE_SUBGRODDIT")) return CREATE_SUBGRODDIT;
    if (isWordStrEqual(command, "VIEW_SUBGRODDIT")) return VIEW_SUBGRODDIT;
    if (isWordStrEqual(command, "COMMENT")) return COMMENT;
    if (isWordStrEqual(command, "DELETE_COMMENT")) return DELETE_COMMENT;
    if (isWordStrEqual(command, "UPVOTE_POST")) return UPVOTE_POST;
    if (isWordStrEqual(command, "DOWNVOTE_POST")) return DOWNVOTE_POST;
    if (isWordStrEqual(command, "UNDOVOTE_POST")) return UNDOVOTE_POST;
    if (isWordStrEqual(command, "UPVOTE_COMMENT")) return UPVOTE_COMMENT;
    if (isWordStrEqual(command, "DOWNVOTE_COMMENT")) return DOWNVOTE_COMMENT;
    if (isWordStrEqual(command, "UNDOVOTE_COMMENT")) return UNDOVOTE_COMMENT;
    if (isWordStrEqual(command, "FOLLOW")) return FOLLOW;
    if (isWordStrEqual(command, "UNFOLLOW")) return UNFOLLOW;
    if (isWordStrEqual(command, "FOLLOWERS")) return FOLLOWERS;
    if (isWordStrEqual(command, "FOLLOWING")) return FOLLOWING;
    if (isWordStrEqual(command, "SAVE")) return SAVE;
    if (isWordStrEqual(command, "LOAD")) return LOAD;
    if (isWordStrEqual(command, "HELP")) return HELP;
    return INVALID;
}

static User *GetUserPointerByIndex(ListUser *LU, int idx) {
    NodeUser *p = LU->front;
    int i = 0;
    while (p != NULL && i < idx) {
        p = p->next;
        i++;
    }
    if (p == NULL) return NULL;
    return &(p->info);
}

void InputCommand(ListSubgroddit *LS, ListManager *PM, ListKomentar *LK, User **currUser, ListUser *LU, SocialGraph *SG, ListVote *LV) {
    STARTWORD();
    command_state now_command = FindState(currentWord);

    switch (now_command) {
        case VIEW_POST:
            HandleViewPost(*LS, *PM, *LK);
            break;
        case COMMENT:
            CommentCommand(LS, LK, PM, *currUser);
            break;
        case DELETE_COMMENT:
            DeleteCommentCommand(LS, LK, PM, *currUser);
            break;
        case REGISTER:
            RegisterUser(LU);
            break;
        case LOGIN:
            Login(LU);
            if (IsUserLoggedIn()) {
                int idx = GetLoggedInUserIndex();
                *currUser = GetUserPointerByIndex(LU, idx);
            }
            break;
        case LOGOUT:
            Logout();
            *currUser = NULL;
            break;
        case POST:
            HandlePost(LS, PM, *currUser);
            break;
        case DELETE_POST:
            HandleDeletePost(LS, PM, *currUser);
            break;
        case QUIT:
            printf("Bye bye!\n");
            exit(0);
            break;
        case PROFILE:
            HandleProfileCommand(LU, LS, LK, SG, *currUser);
            break;
        case SAVE:
            {
                printf("Masukkan nama folder penyimpanan: ");
                STARTWORD();
                char *folderName = WordToString(currentWord);
                Save(folderName, *LU, *LS, *LK, *SG);
                free(folderName);
            }
            break;

        case LOAD:
            {
                if (*currUser != NULL || IsUserLoggedIn()) {
                    printf("Anda harus keluar (LOGOUT) terlebih dahulu untuk melakukan LOAD.\n");
                } else {
                    printf("Masukkan nama folder yang hendak dimuat: ");
                    STARTWORD();
                    char *folderName = WordToString(currentWord);
                    Load(folderName, LU, LS, LK, PM, SG, LV);
                    free(folderName);
                }
            }
            break;
        case CREATE_SUBGRODDIT:
            HandleCreateSubgrodditCommand(LS);
            break;
        case VIEW_SUBGRODDIT:
            HandleViewSubgrodditCommand(LS, LU);
            break;
        case UPVOTE_POST:
            HandleUpvotePost(LS, LV, LU, *currUser);
            break;

        case DOWNVOTE_POST:
            HandleDownvotePost(LS, LV, LU, *currUser);
            break;

        case UNDOVOTE_POST:
            HandleUndoVotePost(LS, LV, LU, *currUser);
            break;
            break;
        case UPVOTE_COMMENT:
            HandleUpvoteComment(LS, LK, LV, LU, currUser);
            break;
        case DOWNVOTE_COMMENT:
            HandleDownvoteComment(LS, LK, LV, LU, currUser);
            break;
        case UNDOVOTE_COMMENT:
            HandleUndoVoteComment(LS, LK, LV, LU, currUser);
            break;
        case FOLLOW:
            HandleFollowCommand(LU, SG);
            break;
        case UNFOLLOW:
            HandleUnfollowCommand(LU, SG);
            break;
        case FOLLOWERS:
            HandleFollowersCommand(LU, SG);
            break;
        case FOLLOWING:
            HandleFollowingCommand(LU, SG);
            break;
        case HELP:
            HandleHelpCommand(*currUser);
            break;
        case INVALID:
            {
                printf("Command tidak valid sama sekali!\n");
                break;
            }
    }

}
