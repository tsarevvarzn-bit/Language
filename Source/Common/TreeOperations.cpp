#include "..\..\Headers\Common\TreeOperations.h"



node_t* createNode(node_full_value_t full_value,  position_t pos, node_t* left_p, node_t* right_p){

    node_t* new_node_p = (node_t*) calloc(sizeof(node_t), 1);

    if(new_node_p == NULL){

        printf(RED_COLOR "ERROR: no way to allocate memory for new root\n" DEFAULT_COLOR);
        return NULL;
    }

    new_node_p->parent_p   = NULL      ;
    new_node_p->left_p     = left_p    ;
    new_node_p->right_p    = right_p   ;
    new_node_p->full_value = full_value;
    new_node_p->position   = pos       ;

    if(left_p != NULL){

        left_p->parent_p  = new_node_p;
    }

    if(right_p != NULL){

        right_p->parent_p = new_node_p;
    }

    return new_node_p;
}

node_t* createConstNode(double value,  position_t pos, node_t* left_p, node_t* right_p){

    node_full_value_t full_node_value = {.node_type = CONST_NODE, .value = { .const_value = value}};

    return createNode(full_node_value, pos, left_p, right_p);
}

node_t* createVarNode(const char* const value,  position_t pos, node_t* left_p, node_t* right_p){

    node_full_value_t full_node_value = {.node_type = VARIABLE_NODE, .value = { .var_name  = strdup(value)}};

    return createNode(full_node_value, pos, left_p, right_p);
}

node_t* createMathOpNode(math_op_codes value,  position_t pos, node_t* left_p, node_t* right_p){

    node_full_value_t full_node_value = {.node_type = MATH_OP_NODE, .value = { .math_op_code = value}};

    return createNode(full_node_value, pos, left_p, right_p);
}

node_t* createLangOpNode(lang_op_codes value,  position_t pos, node_t* left_p, node_t* right_p){

    node_full_value_t full_node_value = {.node_type = LANG_OP_NODE, .value = { .lang_op_code = value}};

    return createNode(full_node_value, pos, left_p, right_p);
}

node_t* createSheet(node_t* const parent_p, branch_codes branch_code, node_full_value_t full_value,  position_t pos){

    assert(parent_p);

    node_t** new_node_p_p = getBranchPointer(parent_p, branch_code);

    (*new_node_p_p) = createNode(full_value, pos, NULL, NULL);

    (*new_node_p_p)->parent_p = parent_p;

    return *new_node_p_p;
}

return_codes deleteNode(node_t* const node_p){

    assert(node_p);

    if(node_p->left_p != NULL || node_p->right_p != NULL){

        printf(RED_COLOR "ERROR: node for delete: %p have branches: left: %p, right: %p, delete them first!\n" DEFAULT_COLOR,
        node_p, node_p->left_p, node_p->right_p);

        return RET_ERROR;
    }

    free(node_p);

    return RET_CORRECT;
}

return_codes deleteSheet(node_t* const parent_p, branch_codes branch_code){

    assert(parent_p);

    node_t** new_node_p_p = getBranchPointer(parent_p, branch_code);

    if(deleteNode(*new_node_p_p) == RET_ERROR){

        return RET_ERROR;
    }

    (*new_node_p_p) = NULL;

    return RET_CORRECT;
}

void deleteTree(node_t* const root_p){

    assert(root_p);

    if(root_p->left_p != NULL){

        deleteTree(root_p->left_p );
        root_p->left_p = NULL;
    }

    if(root_p->right_p != NULL){

        deleteTree(root_p->right_p);
        root_p->right_p = NULL;
    }

    deleteNode(root_p);
}

void deleteSubTree(node_t* const parent_p, branch_codes branch_code){

    node_t** root_of_subtree_p_p = getBranchPointer(parent_p, branch_code);

    if(*root_of_subtree_p_p == NULL){

        return;
    }

    deleteTree((*root_of_subtree_p_p));

    (*root_of_subtree_p_p) = NULL;
}

node_t** getBranchPointer(node_t* const parent_p, const branch_codes branch_code){

    assert(parent_p);

    switch(branch_code){

        case BRANCH_LEFT:

            return &(parent_p->left_p);
            break;

        case BRANCH_RIGHT:

            return &(parent_p->right_p);
            break;

        default:

            printf(RED_COLOR "ERROR: incorrect enum value in getBrunchPointer function: %d\n" DEFAULT_COLOR, branch_code);
            return NULL;
    }
}

node_t* createCopy(const node_t* const root_p){

    if(root_p == NULL){

        return NULL;
    }

    return createNode(root_p->full_value, root_p->position, (root_p->left_p), createCopy(root_p->right_p));
}

void replaceRootWithSubtree(node_t* const root_p, const branch_codes branch_code){

    assert(root_p);

    node_t* subtree_p = *getBranchPointer(root_p, branch_code);

    assert(subtree_p);

    root_p->full_value = subtree_p->full_value;
    root_p->left_p     = subtree_p->left_p    ;
    root_p->right_p    = subtree_p->right_p   ;

    if(subtree_p->left_p != NULL){

        subtree_p->left_p->parent_p = root_p;

    }

    if(subtree_p->right_p != NULL){

        subtree_p->right_p->parent_p = root_p;

    }

    subtree_p->left_p  = NULL;
    subtree_p->right_p = NULL;

    deleteNode(subtree_p);
}
