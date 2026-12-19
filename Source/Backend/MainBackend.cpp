#include "..\..\Headers\Backend\MainBackend.h"

#define RET_IF_ERROR(func)  \
if(func == RET_ERROR){      \
                            \
    return RET_ERROR;       \
}
    
return_codes printCommandsTreeInAsmFile(node_t* root_p, const char* const name_of_asm_file){

    assert(root_p);
    assert(name_of_asm_file);

    FILE* out_file = fopen(name_of_asm_file, "w");

    if(out_file == NULL){

        printf(RED_COLOR "ERROR: can't open file for asm out with name: <%s>\n" DEFAULT_COLOR, name_of_asm_file);
        return RET_ERROR;
    }

    printf("Start printing of asm code\n");

    var_t* vars = (var_t*) calloc(sizeof(var_t), MAX_NUM_OF_VARS);

    printf("Start recoursing\n");

    printCommandsInFile(out_file, root_p, vars);

    printf("End recoursing\n");
    
    fclose(out_file);

    printf(GREEN_COLOR "Correct printing asm code in %s file\n" DEFAULT_COLOR, name_of_asm_file);

    return RET_CORRECT;
}

return_codes printCommandsInFile(FILE* out_file, node_t* root_p, var_t* const vars_p){

    assert(out_file);
    
    if(root_p == NULL)
        return RET_CORRECT;

    if(root_p->full_value.node_type != LANG_OP_NODE){

        printf(RED_COLOR "ERROR: not lang operation on input of printCommandsInFile()\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
    }

    switch(root_p->full_value.value.lang_op_code){

        case OP_CONNECT_CODE:

            RET_IF_ERROR(printCommandsInFile(out_file, root_p->left_p , vars_p))
            return       printCommandsInFile(out_file, root_p->right_p, vars_p);
        
        case VAR_INIT_CODE: return printVarInitCode(out_file, root_p, vars_p);

        case IF_CODE:       return printIf(out_file, root_p, vars_p);
        
        case OUTPUT_CODE:   return printOutput(out_file, root_p, vars_p);

        case NEW_VAR_VAL:   return printNewVarVal(out_file, root_p, vars_p);

        default:
            printf(RED_COLOR "ERROR: incorrect lang operation code on input of printCommandsInFile(): %d", 
                root_p->full_value.value.lang_op_code);
            return RET_ERROR;
    }
}

return_codes printVarInitCode(FILE* out_file, node_t* root_p, var_t* const vars_p){
    
    assert(out_file);
    assert(root_p);
    assert(vars_p);
    assert(root_p->full_value.value.lang_op_code == VAR_INIT_CODE);

    if(root_p->left_p == NULL || root_p->left_p->full_value.node_type != VARIABLE_NODE){

        printf(RED_COLOR "ERROR: incorrect left kid of var init node, expected variable node\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    if(root_p->right_p == NULL){

        printf(RED_COLOR "ERROR: there is no right kid of var init node, expected expression\n" DEFAULT_COLOR);
    }

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(vars_p[i].name != ""){

            strncpy(vars_p[i].name, root_p->left_p->full_value.value.var_name, MAX_LEN_OF_VAR_NAME);
            vars_p[i].idx = BEGIN_OF_FREE_RAM + i;

            calculateExprInStack(out_file, root_p->right_p, vars_p);

            fprintf(out_file, 
                "PUSH [%d]\n"
                "// Инициализируем переменную %s\n",
            vars_p[i].name);

            break;
        }
    }
}

return_codes printIf(FILE* out_file, node_t* root_p, var_t* const vars_p){

    assert(out_file);
    assert(root_p);
    assert(vars_p);
    assert(root_p->full_value.value.lang_op_code == IF_CODE);

    static int num_of_if = 0;

    if(root_p->left_p == NULL){

        printf(RED_COLOR "ERROR: there is no left kid of if\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    calculateExprInStack(out_file, root_p->left_p, vars_p);

    fprintf(out_file,
        "// If, проверяем является ли выражение нулем:\n"
        "PUSH 0\n"
        "JNE :endif_%d\n\n",
    num_of_if);

    num_of_if++;

    if(printCommandsInFile(out_file, root_p, vars_p) == RET_ERROR){

        return RET_ERROR;
    }
    
    fprintf(out_file,
        "\n:endif_%d\n",
    num_of_if);

    return RET_CORRECT;
}

return_codes printOutput(FILE* out_file, node_t* root_p, var_t* const vars_p){

    assert(out_file);
    assert(root_p);
    assert(vars_p);
    assert(root_p->full_value.value.lang_op_code == OUTPUT_CODE);


    if(root_p->left_p == NULL){

        printf(RED_COLOR "ERROR: there is no left kid of output\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    calculateExprInStack(out_file, root_p->left_p, vars_p);

    fprintf(out_file,
        "OUT\n"
    );

    return RET_CORRECT;
}

return_codes printNewVarVal(FILE* out_file, node_t* root_p, var_t* const vars_p){

    assert(out_file);
    assert(root_p);
    assert(vars_p);
    assert(root_p->full_value.value.lang_op_code == NEW_VAR_VAL);

    if(root_p->left_p == NULL || root_p->left_p->full_value.node_type != VARIABLE_NODE){

        printf(RED_COLOR "ERROR: incorrect left kid of new var val node, expected variable node\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    if(root_p->right_p == NULL){

        printf(RED_COLOR "ERROR: there is no right kid of new var val node, expected expression\n" DEFAULT_COLOR);
    }

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(strncmp(vars_p[i].name, root_p->left_p->full_value.value.var_name , MAX_LEN_OF_VAR_NAME) == 0){

            calculateExprInStack(out_file, root_p, vars_p);

            fprintf(out_file,
                "PUSH [%d]\n",
                "// Присваиваем новое значение переменной %s\n",
            vars_p[i].idx, vars_p[i].name);

            return RET_CORRECT;
        }
    }

    return RET_ERROR;
}

return_codes calculateExprInStack(FILE* out_file, node_t* node_p, var_t* const vars_p){

    assert(out_file);
    assert(node_p);
    assert(vars_p);

    return_codes ret_code = RET_CORRECT;

    switch (node_p->full_value.node_type){

        case CONST_NODE:

            fprintf(out_file,
                "PUSH %lg\n",
            node_p->full_value.value.const_value);

            break;

        case MATH_OP_NODE:

            if(calculateExprInStack(out_file, node_p->left_p , vars_p) == RET_ERROR)
                return RET_ERROR;
            
            if(calculateExprInStack(out_file, node_p->right_p, vars_p) == RET_ERROR)
                return RET_ERROR;

            fprintf(out_file,
                "%s\n",
            LANG_OPS[node_p->full_value.value.math_op_code]);

            break;
        
        case VARIABLE_NODE:
            
            putVarInStack(out_file, node_p, vars_p);
            break;
        
        case LANG_OP_NODE:
                
            printf(RED_COLOR "ERROR: calculateExprInStack() get lang op node\n" DEFAULT_COLOR);
            return RET_ERROR;
        
        default:

            printf(RED_COLOR "ERROR: calculateExprInStack() get node with incorrect type: %d\n" DEFAULT_COLOR,
                node_p->full_value.node_type);
            return RET_ERROR;
    }

    return RET_CORRECT;
}

return_codes putVarInStack(FILE* out_file, node_t* node_p, var_t* const vars_p){

    assert(out_file);
    assert(node_p);
    assert(vars_p);

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(strncmp(vars_p[i].name, node_p->left_p->full_value.value.var_name, MAX_LEN_OF_VAR_NAME) == 0){

            fprintf(out_file,
                "POP [%d]\n",
                "// Загружаем значение переменной %s\n",
            vars_p[i].idx, vars_p[i].name);

            return RET_CORRECT;
        }
    }
}