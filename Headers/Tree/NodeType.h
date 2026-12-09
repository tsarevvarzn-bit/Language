#ifndef TREE_COMMON_H
#define TREE_COMMON_H

#include "..\Operations.h"

enum types_of_node{

    CONST_NODE      = 0,
    OPERATION_NODE  = 1,
    VARIABLE_NODE   = 2
};

enum branch_codes{

    BRANCH_LEFT  = 0,
    BRANCH_RIGHT = 1
};

union node_value_t{

    double            const_value   ;
    operation_codes   operation_code;
    char*             var_name      ;
};

struct node_full_value_t{

    types_of_node node_type;
    node_value_t  value    ;
};

struct node_t{

    node_t*           parent_p  ;
    node_t*           left_p    ;
    node_t*           right_p   ;
    node_full_value_t full_value;
};

struct token_t{

    node_t* node_p     ;
    int     idx_in_code;
}

#endif
