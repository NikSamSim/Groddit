#ifndef LOAD_H
#define LOAD_H

#include "../../adt/boolean.h"
#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/post_comment/post_comment_manager.h"
#include "../../adt/comment_tree/list_komentar.h"
#include "../../adt/comment_tree/comment_tree.h"
#include "../../adt/graph/graph_social.h"
#include "../../adt/comment/comment.h"
#include "../../adt/voting/voting.h"

void Load(char *folderName, ListUser *users, ListSubgroddit *subgroddits, ListKomentar *komentar, ListManager *manager, SocialGraph *social, ListVote *votes);

#endif