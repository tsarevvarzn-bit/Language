#include "..\..\Headers\Tree\Simplifier.h"

#define IS_LEFT(x)  ((root_p->left_p->full_value.node_type  == CONST_NODE) && (isZero(root_p->left_p->full_value.value.const_value  - x)))
#define IS_RIGHT(x) ((root_p->right_p->full_value.node_type == CONST_NODE) && (isZero(root_p->right_p->full_value.value.const_value - x)))

// void insertValues(node_t* root_p, calc_context_t calc_context){

//     assert(root_p);

//     double var_value = NAN;

//     if(root_p->full_value.node_type == VARIABLE_NODE){

//         if(! isnan(var_value = getVarValue(calc_context, root_p->full_value.value.var_code))){

//             assert(root_p->left_p  == NULL);
//             assert(root_p->right_p == NULL);

//             root_p->full_value.node_type         = CONST_NODE;
//             root_p->full_value.value.const_value = var_value;
//         }

//     }else if(root_p->full_value.node_type == OPERATION_NODE){

//         assert(root_p->left_p);

//         insertValues(root_p->left_p, calc_context);

//         if(root_p->right_p != NULL){

//             insertValues(root_p->right_p, calc_context);
//         }
//     }
// }

node_t* simplifyTree(node_t* const root_p){

    assert(root_p);

    ON_LOG(printInLog("<h1>Start simplify tree, tree in input:</h1>");)
    ON_LOG(visualizeTree(tree_copy_p);)

    do{

        simplifyConstSubtrees(root_p);

    }while(deleteNeutralNodes(root_p));

    ON_LOG(printInLog("<h1>End simplify of tree, tree on output:</h1>");)
    ON_LOG(visualizeTree(root_p);)

    return root_p;
}

bool simplifyConstSubtrees(node_t* orig_func_root_p){

    if(orig_func_root_p == NULL){

        return false;
    }

    ON_DEBUG_CONSOLE(
    printf("Begin of simplifier ");
    printValueOfNode(stdout, orig_func_root_p->full_value);
    printf("\n");
    )

    double value_of_tree = NAN;

    if(! isnan(value_of_tree = calculateConstSubtree(orig_func_root_p))){

        return simplifyConstSubtree(orig_func_root_p, value_of_tree);

    }else{

        ON_DEBUG_CONSOLE(
        printf("End of simplifier by recurs ");
        printValueOfNode(stdout, orig_func_root_p->full_value);
        printf("\n");
        )

        bool is_left_simplified  = simplifyConstSubtrees(orig_func_root_p->left_p);
        bool is_right_simplified = simplifyConstSubtrees(orig_func_root_p->right_p);

        return is_left_simplified || is_right_simplified;
    }
}

bool simplifyConstSubtree(node_t* orig_func_root_p, const double value_of_tree){

    assert(orig_func_root_p);

    if(orig_func_root_p->left_p != NULL || orig_func_root_p->right_p != NULL){

        deleteSubTree(orig_func_root_p, BRANCH_LEFT );
        deleteSubTree(orig_func_root_p, BRANCH_RIGHT);

        orig_func_root_p->full_value.node_type         = CONST_NODE;
        orig_func_root_p->full_value.value.const_value = value_of_tree;

        ON_DEBUG_CONSOLE(
        printf("End of simplifier by simplification");
        printValueOfNode(stdout, orig_func_root_p->full_value);
        printf("\n");
        )

        return true;
    }

    return false;
}

double calculateConstSubtree(const node_t* const func_root_p){

    assert(func_root_p);

    double value_of_tree = NAN;
    double value_of_left_subtree  = NAN;
    double value_of_right_subtree = NAN;

    if(func_root_p->full_value.node_type == CONST_NODE){

        value_of_tree = func_root_p->full_value.value.const_value;

    }else if(func_root_p->full_value.node_type == OPERATION_NODE){

        if(OPERATIONS[func_root_p->full_value.value.operation_code].num_of_args == 1){

            value_of_left_subtree = calculateConstSubtree(func_root_p->left_p);

            if(!isnan(value_of_left_subtree)){

                value_of_tree = (OPERATIONS[func_root_p->full_value.value.operation_code].calc_func_p)(value_of_left_subtree, NAN);
            }

        }else{

            value_of_left_subtree  = calculateConstSubtree(func_root_p->left_p );
            value_of_right_subtree = calculateConstSubtree(func_root_p->right_p);

            if(!isnan(value_of_left_subtree) && !isnan(value_of_right_subtree)){

                value_of_tree = (OPERATIONS[func_root_p->full_value.value.operation_code].calc_func_p)(value_of_left_subtree, value_of_right_subtree);

            }
        }
    }

    return value_of_tree;
}

bool deleteNeutralNodes(node_t* root_p){

    assert(root_p);

    ON_DEBUG_CONSOLE(

    printf("Try to optimised");
    printValueOfNode(stdout, root_p->full_value);
    printf("\n");

    )

    bool isDeleteNodesInLeftSubtree  = false;
    bool isDeleteNodesInRightSubtree = false;

    if(root_p->left_p != NULL){

        isDeleteNodesInLeftSubtree  = deleteNeutralNodes(root_p->left_p);
    }

    if(root_p->right_p != NULL){

        isDeleteNodesInRightSubtree = deleteNeutralNodes(root_p->right_p);
    }

    return tryDeleteNeutralNode(root_p) || isDeleteNodesInLeftSubtree || isDeleteNodesInRightSubtree;
}

bool tryDeleteNeutralNode(node_t* root_p){

    if(root_p->full_value.node_type == OPERATION_NODE){

        switch(root_p->full_value.value.operation_code){

            case OP_ADD:       return optimizeAddSub(root_p);
            case OP_SUB:       return optimizeAddSub(root_p);
            case OP_MUL:       return optimizeMul(root_p);
            case OP_DIV:       return optimizeDiv(root_p);

            // case SIN:       return false;
            // case COS:       return false;
            // case TG :       return false;
            // case CTG:       return false;

            // case ARC_SIN:   return false;
            // case ARC_COS:   return false;
            // case ARC_TG :   return false;
            // case ARC_CTG:   return false;

            // case SINH :     return false;
            // case COSH :     return false;
            // case TANH :     return false;
            // case CTANH:     return false;

            // case POW   :    return optimizePow(root_p);
            // case LN    :    return false;
            // case LOGTHM:    return false;
            // case EXP   :    return false;

            default:

                printf(RED_COLOR "ERROR: incorrect operation code for differentiation\n" DEFAULT_COLOR);
                return false;
        }
    }

    return false;
}

bool optimizeAddSub(node_t* root_p){

    assert(root_p);
    assert(root_p->left_p);
    assert(root_p->right_p);

    if(IS_LEFT(0) && root_p->full_value.value.operation_code != OP_SUB){

        deleteSheet(root_p, BRANCH_LEFT);

        replaceRootWithSubtree(root_p, BRANCH_RIGHT);

        return true;
    }

    if(IS_RIGHT(0)){

        deleteSheet(root_p, BRANCH_RIGHT);

        replaceRootWithSubtree(root_p, BRANCH_LEFT);

        return true;
    }

    return false;
}

bool optimizeMul(node_t* root_p){

    assert(root_p);
    assert(root_p->left_p);
    assert(root_p->right_p);

    if(IS_LEFT(0) || IS_RIGHT(0)){

        deleteSubTree(root_p, BRANCH_LEFT );
        deleteSubTree(root_p, BRANCH_RIGHT);

        root_p->full_value.node_type         = CONST_NODE;
        root_p->full_value.value.const_value = 0         ;

        return true;
    }

    if(IS_LEFT(1)){

        deleteSheet(root_p, BRANCH_LEFT);

        replaceRootWithSubtree(root_p, BRANCH_RIGHT);

        return true;
    }

    if(IS_RIGHT(1)){

        deleteSheet(root_p, BRANCH_RIGHT);

        replaceRootWithSubtree(root_p, BRANCH_LEFT);

        return true;
    }

    return false;
}

bool optimizeDiv(node_t* root_p){

    assert(root_p);
    assert(root_p->left_p);
    assert(root_p->right_p);

    if(IS_LEFT(0)){

        deleteSubTree(root_p, BRANCH_LEFT );
        deleteSubTree(root_p, BRANCH_RIGHT);

        root_p->full_value.node_type         = CONST_NODE;
        root_p->full_value.value.const_value = 0         ;

        return true;
    }

    if(IS_RIGHT(1)){

        deleteSheet(root_p, BRANCH_RIGHT);

        replaceRootWithSubtree(root_p, BRANCH_LEFT);

        return true;
    }

    return false;
}

bool optimizePow(node_t* root_p){

    assert(root_p);
    assert(root_p->left_p);
    assert(root_p->right_p);

    if(IS_LEFT(0)){

        deleteSubTree(root_p, BRANCH_LEFT );
        deleteSubTree(root_p, BRANCH_RIGHT);

        root_p->full_value.node_type         = CONST_NODE;
        root_p->full_value.value.const_value = 0         ;

        return true;
    }

    if(IS_RIGHT(1) || IS_LEFT(1)){

        deleteSheet(root_p, BRANCH_RIGHT);

        replaceRootWithSubtree(root_p, BRANCH_LEFT);

        return true;
    }

    if(IS_RIGHT(0)){

        deleteSubTree(root_p, BRANCH_LEFT );
        deleteSubTree(root_p, BRANCH_RIGHT);

        root_p->full_value.node_type         = CONST_NODE;
        root_p->full_value.value.const_value = 0         ;

        return true;
    }

    return false;
}

bool isZero(double x){

    return (abs(x) < EPSILON) ? 1 : 0;
}

#undef IS_LEFT
#undef IS_RIGHT
