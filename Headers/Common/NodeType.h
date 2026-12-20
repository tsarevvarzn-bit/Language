#ifndef NODE_TYPE
#define NODE_TYPE

#include "Operations.h"

enum types_of_node{

    CONST_NODE      = 0,
    OPERATOR_NODE   = 1,
    VARIABLE_NODE   = 2,
    VAR_IDX_NODE    = 3,
    FUNCTION_NODE   = 4,
};

enum branch_codes{

    BRANCH_LEFT  = 0,
    BRANCH_RIGHT = 1
};

union node_value_union_t{

    double            const_value           ;
    operator_codes    operator_code         ;
    char              name[MAX_LEN_OF_VAR_NAME]                  ;
    int               idx_in_table_of_names ;
};

struct node_full_value_t{

    types_of_node       node_type;
    node_value_union_t  value    ;
};

struct position_t{

    int str   ;
    int symbol;
};

struct node_t{

    node_t*           parent_p  ;
    node_t*           left_p    ;
    node_t*           right_p   ;
    node_full_value_t full_value;
    position_t        position  ;
};

struct ast_t{

    node_t*           root_p;
    const char* const vars_name;
};

#endif
