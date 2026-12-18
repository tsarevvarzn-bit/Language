#ifndef NODE_TYPE
#define NODE_TYPE

#include "..\Operations.h"

enum types_of_node{

    CONST_NODE      = 0,
    MATH_OP_NODE    = 1,
    VARIABLE_NODE   = 2,
    LANG_OP_NODE    = 3
};

enum branch_codes{

    BRANCH_LEFT  = 0,
    BRANCH_RIGHT = 1
};

union node_value_union_t{

    double            const_value   ;
    math_op_codes     math_op_code  ;
    const char*       var_name      ;
    lang_op_codes     lang_op_code  ;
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

struct tokens_array_t{
    
    node_t* first_token_p;
    int     num_of_tokens;
};

// struct node_t{
    
//     node_t*    node_p      ;
//     position_t position    ;
// };

#endif
