#include "..\..\Headers\Common\TreeWriter.h"

return_codes printTreeInFile(node_t* root_p, const char* const name_of_out_file){

    assert(name_of_out_file);

    FILE* out_file_p = fopen(name_of_out_file, "w");

    if(out_file_p == NULL){

        printf(RED_COLOR "ERROR: can't open a file with name: <%s>\n" DEFAULT_COLOR, name_of_out_file);
        return RET_ERROR;
    }  


    printSubtreeInFile(root_p, out_file_p);

    fprintf(out_file_p, "\n");


    fclose(out_file_p);

    return RET_CORRECT;
}

void printSubtreeInFile(const node_t* const root_p, FILE* const out_file_p){

    assert(out_file_p);

    if(root_p == NULL){

        return;

    }else{

        fprintf(out_file_p, "(");

        printValueOfNode(out_file_p, root_p->full_value);

        printSubtreeInFile(root_p->left_p, out_file_p);

        printSubtreeInFile(root_p->right_p, out_file_p);

        fprintf(out_file_p, ")");

    }
}

void printOperator(FILE* const out_file_p, const node_full_value_t node_full_value){

    assert(out_file_p);
    assert(node_full_value.node_type == OPERATOR_NODE);

    for(int i = 0; i < (int) (sizeof(OPERATORS) / sizeof(OPERATORS[0])); i++){

        if(OPERATORS[i].code == node_full_value.value.operator_code){
            
            fprintf(out_file_p, "%s", OPERATORS[i].ast_form);
            return;
        }
    }

    printf(RED_COLOR "ERROR: printOperator() can't find operator with %d code\n" DEFAULT_COLOR,
        node_full_value.value.operator_code);
}

void printVar(FILE* const out_file_p, const node_full_value_t node_full_value){

    assert(out_file_p);
    assert(node_full_value.node_type == VARIABLE_NODE);

    fprintf(out_file_p, "%s", node_full_value.value.name);
}

void printNodeType(FILE* const out_file_p, const node_full_value_t node_full_value){

    assert(out_file_p);

    switch(node_full_value.node_type){

        case CONST_NODE:

            fprintf(out_file_p, "CONST");
            break;

        case OPERATOR_NODE:

            fprintf(out_file_p, "OPERATOR");
            break;

        case VARIABLE_NODE:

            fprintf(out_file_p, "VARIABLE");
            break;

        case VAR_IDX_NODE:

            fprintf(out_file_p, "VARIABLE IDX");
            break;

        case FUNCTION_NODE:

            fprintf(out_file_p, "FUNCTION");
            break;

        default:

            printf(RED_COLOR "ERROR: incorrect value of node: incorrect operation\n" DEFAULT_COLOR);
    }
}

void printNamesTable(const char* const names_array, FILE* const out_file){

    assert(names_array);
    assert(out_file);

    fprintf(out_file, "Table of var names:\n");

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(names_array[i * MAX_LEN_OF_VAR_NAME] == '\0'){

            return;
            
        }else{

            fprintf(out_file, "%d | %s\n", i, names_array + i * MAX_LEN_OF_VAR_NAME);
        }
    }
}