#include "../../adt/subgrodit/subgrodit.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/list_berkait/linked_list_user.h"

void CreateSubgrodditCommand(ListSubgroddit* LS, char* name);

void ViewSubgrodditCommand(ListSubgroddit LS, ListUser LU, char* name, char* mode, char* order);

void HandleCreateSubgrodditCommand(ListSubgroddit* LS);

void HandleViewSubgrodditCommand(ListSubgroddit* LS, ListUser* LU);

Subgroddit* SearchSubgrodditName(char* name, ListSubgroddit LS);

void GenerateNextSubgrodditID(ListSubgroddit LS, char* buffer);

char* FindUsernameById(ListUser LU, char* id);

ListPost SortListPost(ListPost posts, char* mode, char* order);

boolean IsSubgrodditExist(char* name, ListSubgroddit LS);
