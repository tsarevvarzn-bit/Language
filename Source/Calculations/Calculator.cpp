#include "..\Headers\Calculator.h"


void insertValues(node_t* root_p, calc_context_t calc_context){

    assert(root_p);

    double var_value = NAN;

    if(root_p->full_value.node_type == VARIABLE_NODE){

        if(! isnan(var_value = getVarValue(calc_context, root_p->full_value.value.var_code))){

            assert(root_p->left_p  == NULL);
            assert(root_p->right_p == NULL);

            root_p->full_value.node_type         = CONST_NODE;
            root_p->full_value.value.const_value = var_value;
        }

    }else if(root_p->full_value.node_type == OPERATION_NODE){

        assert(root_p->left_p);

        insertValues(root_p->left_p, calc_context);

        if(root_p->right_p != NULL){

            insertValues(root_p->right_p, calc_context);
        }
    }
}

node_t* copyAndInsertValues(const node_t* const root_p, calc_context_t calc_context){

    assert(root_p);

    node_t* tree_copy_root_p = createCopy(root_p);

    if(tree_copy_root_p == NULL){

        printf(RED_COLOR "ERROR: can't copy tree to make simple copy of this tree\n" DEFAULT_COLOR);
        ON_LOG(printInLog("<h1>ERROR: can't copy tree to make simple copy of this tree</h1>\n");)
        return NULL;
    }

    char buffer[STR_FOR_LOG_SIZE] = "";

    sprintf(buffer,
        "<h1>Start incert values in tree: x = %lg, y = %lg, tree in input:</h1>\n"
    , calc_context.x_value, calc_context.y_value);

    ON_LOG(printInLog(buffer);)
    ON_LOG(visualizeTree(root_p);)

    insertValues(tree_copy_root_p, calc_context);

    ON_LOG(printInLog("<h1>End incert values in tree, tree on output:</h1>");)
    ON_LOG(visualizeTree(root_p);)

    return tree_copy_root_p;
}