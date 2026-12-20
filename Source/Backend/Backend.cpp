#include "..\..\Headers\Backend\Backend.h"

#define RET_IF_ERROR(func)  \
if(func == RET_ERROR){      \
                            \
    return RET_ERROR;       \
}

#define ASSERT(expr, comment)                               \
if(! (expr)){                                               \
    printf(RED_COLOR "ERROR: " comment "\n" DEFAULT_COLOR);  \
    return RET_ERROR;                                       \
}

#define OUT_FILE        (back_context_p->out_file)
#define NUM_OF_FUNCS    (back_context_p->num_of_funcs)
#define FUNC_IDX        (back_context_p->current_func)

#define FUNC_NAME       (back_context_p->funcs[FUNC_IDX].func_name)
#define VARS            (back_context_p->funcs[FUNC_IDX].var_names)
#define NUM_OF_VARS     (back_context_p->funcs[FUNC_IDX].num_of_vars)

#define TYPE            (root_p->full_value.node_type)
#define OP_CODE         (root_p->full_value.value.operator_code)

return_codes printTreeInAsmFile(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(root_p);

    fprintf(OUT_FILE,
    "PUSH 0\n"
    "POP BX\n"
    "CALL :func_main\n"
    "HLT\n\n"
    );

    return printFuncDefsInFile(back_context_p, root_p);

}

return_codes printFuncDefsInFile(backend_context_t* const back_context_p, const node_t* const root_p){
    
    if(root_p == NULL)
        return RET_CORRECT;

    ASSERT(TYPE == OPERATOR_NODE, "expected operator node while printing funcs in file")


    if(OP_CODE ==  OP_CONNECT_CODE){

        RET_IF_ERROR(printFuncDefsInFile(back_context_p, root_p->left_p ))
        return       printFuncDefsInFile(back_context_p, root_p->right_p);

    }else if(OP_CODE == FUNC_DEF_CODE){ 

        printf("Start compiling func %d\n", FUNC_IDX);
        return_codes ret_code = printFuncDefCode (back_context_p, root_p);
        FUNC_IDX++;
        return ret_code;

    }else{
        
        printf(RED_COLOR "ERROR: incorrect operation code on input of printFuncDefsInFile(): %d", 
            root_p->full_value.value.operator_code);
        return RET_ERROR;
    }
}

return_codes printFuncDefCode(backend_context_t* const back_context_p, const node_t* const root_p){
    
    assert(OP_CODE == FUNC_DEF_CODE);

    ASSERT(root_p->left_p != NULL, "left kid of func def is null - incorrect tree")
    ASSERT(root_p->left_p->full_value.node_type == FUNCTION_NODE, "left kid of func def is not a name of func - incorrect tree")
    ASSERT(root_p->right_p != NULL, "there is no right kid of var init node, expected expression")

    fprintf(OUT_FILE, 
        ":func_%s\n",
    root_p->left_p->full_value.value.name);

    ASSERT(root_p->right_p->right_p != NULL, "there is no right kid of right kid of func def - code of func")
    
    return printCommandsInFile(back_context_p, (root_p->right_p)->right_p);
}

return_codes printCommandsInFile(backend_context_t* const back_context_p, const node_t* const root_p){
    
    if(root_p == NULL)
        return RET_CORRECT;

    if(TYPE != OPERATOR_NODE){

        printf(RED_COLOR "ERROR: not lang operation on input of printCommandsInFile()\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
    }

    printf("Start compiling ");
    printValueOfNode(stdout, root_p->full_value);
    printf(" command\n");

    switch(OP_CODE){

        case OP_CONNECT_CODE:

            RET_IF_ERROR(printCommandsInFile(back_context_p, root_p->left_p))
            return       printCommandsInFile(back_context_p, root_p->right_p);
        
        case VAR_INIT_CODE:     return printVarInitCode (back_context_p, root_p);

        case IF_CODE:           return printIf          (back_context_p, root_p);
        
        case OUTPUT_CODE:       return printOutput      (back_context_p, root_p);

        case EQUAL_CODE:        return printNewVarVal   (back_context_p, root_p);

        case FUNC_CALL_CODE:    return printCall        (back_context_p, root_p);

        case FUNC_RET_CODE:     return printRet         (back_context_p, root_p);

        default:
            printf(RED_COLOR "ERROR: incorrect lang operation code on input of printCommandsInFile(): %d" DEFAULT_COLOR, 
                root_p->full_value.value.operator_code);
                
            return RET_ERROR;
    }
}

return_codes printVarInitCode(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(root_p);
    assert(OP_CODE == VAR_INIT_CODE);

    ASSERT(root_p->left_p != NULL, "there is no left kid of init - expected var")
    ASSERT(root_p->left_p->full_value.node_type == VAR_IDX_NODE, "incorrect type of left kid of var init - expected var idx")
    ASSERT(root_p->right_p != NULL, "there is no right kid of var init node, expected expression")


    RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->right_p))

    fprintf(OUT_FILE, 
        "\tPOP [BX + %d] // Инициализация переменной %s\n",
    root_p->left_p->full_value.value.idx_in_table_of_names, getNameOfVar(back_context_p, root_p->left_p));

    return RET_CORRECT;
}

return_codes printIf(backend_context_t* const back_context_p, const node_t* const root_p){

    // printf("Start if compiling function\n");

    assert(root_p);
    assert(OP_CODE == IF_CODE);

    static int num_of_if = 0;

    int num_of_this_if = num_of_if;

    ASSERT(root_p->left_p  != NULL, "there is no left kid of if - expected expression")
    ASSERT(root_p->right_p != NULL, "there is no right kid of if - expected code")

    calculateExprInStack(back_context_p, root_p->left_p);

    fprintf(OUT_FILE,
        "\n\tPUSH 0\n"
        "\tJE :endif_%d //Проверяем, является ли выражение нулем\n\n",
    num_of_this_if);
    
    num_of_if++;
    
    RET_IF_ERROR(printCommandsInFile(back_context_p, root_p->right_p))
    
    fprintf(OUT_FILE,
        "\n\t:endif_%d\n",
    num_of_this_if);

    

    return RET_CORRECT;
}

return_codes printOutput(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(root_p);
    assert(OP_CODE == OUTPUT_CODE);

    ASSERT(root_p->left_p, "there is no left kid of output - expected expression")

    RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->left_p))

    fprintf(OUT_FILE,
        "\tOUT\n"
    );

    return RET_CORRECT;
}

return_codes printNewVarVal(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(root_p);
    assert(OP_CODE == EQUAL_CODE);

    ASSERT(root_p->left_p, "there is no left kid of new var val - expected variable code")
    ASSERT(root_p->left_p->full_value.node_type == VAR_IDX_NODE, "incorrect type of left kid of new var val - expected variable code")
    ASSERT(root_p->right_p, "there is no right kid of new var val - expected expression")

    RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->right_p))

    fprintf(OUT_FILE,
        "\tPUSH [BX + %d] //Присваиваем новое значение переменной %s\n",
    root_p->left_p->full_value.value.idx_in_table_of_names, getNameOfVar(back_context_p, root_p->left_p));

    return RET_ERROR;
}

return_codes printCall(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(root_p);
    assert(OP_CODE == FUNC_CALL_CODE);

    ASSERT(root_p->left_p , "there is no left kid of call - expected function name")
    ASSERT(root_p->right_p, "there is no right kid of call - expected param")

    RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->right_p))

    fprintf(OUT_FILE,
        "\tPUSH BX\n"
        "\tPUSH %d // Размер стекового фрейма этой функции\n"
        "\tADD\n"
        "\tPOP BX\n\n"
        "\tPOP [BX + 0] //Положили параметр в стековый фрейм функции\n"
        "\tCALL :func_%s\n\n"
        "\tPUSH BX\n"
        "\tPUSH %d // Размер стекового фрейма этой функции\n"
        "\tSUB\n"
        "\tPOP BX\n\n",
    NUM_OF_VARS, root_p->left_p->full_value.value.name, NUM_OF_VARS);

    return RET_CORRECT;
}

return_codes printRet(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(root_p);
    assert(OP_CODE == FUNC_RET_CODE);

    ASSERT(root_p->left_p, "there is no left kid of ret - expected expression")

    RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->left_p))

    fprintf(OUT_FILE,
        "\tRET\n"
    );

    return RET_CORRECT;
}

return_codes calculateExprInStack(backend_context_t* const back_context_p, const node_t* const root_p){

    ASSERT(root_p, "expected root_p != NULL for calculateExprInStack()");

    switch (TYPE){

        case CONST_NODE:

            fprintf(OUT_FILE,
                "\tPUSH %lg\n",
            root_p->full_value.value.const_value);

            return RET_CORRECT;

        case OPERATOR_NODE:

            if(OPERATORS[OP_CODE].is_math){

                RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->left_p))
            
                RET_IF_ERROR(calculateExprInStack(back_context_p, root_p->right_p))

                fprintf(OUT_FILE,
                    "\t%s\n",
                OPERATORS[root_p->full_value.value.operator_code].ast_form);

            }else if (OP_CODE == FUNC_CALL_CODE){

                printCall(back_context_p, root_p);

            }else if (OP_CODE == INPUT_CODE){

                fprintf(OUT_FILE,
                "\tIN\n"
                );
                return RET_CORRECT;

            }else{

                printf(RED_COLOR "ERROR: calculateExprInStack() get node with incorrect op_code: %d\n" DEFAULT_COLOR,
                    OP_CODE);
                
                // printValueOfNode(stdout, root_p->full_value);
                // printValueOfNode(stdout, root_p->left_p->full_value);
                // printValueOfNode(stdout, root_p->right_p->full_value);
                    
                return RET_ERROR;
            }

            return RET_CORRECT;
        
        case VAR_IDX_NODE:
            
            fprintf(OUT_FILE,
                "\tPUSH [BX + %d] //Переменная %s\n",
            root_p->full_value.value.idx_in_table_of_names, getNameOfVar(back_context_p, root_p));
            return RET_CORRECT;
        

        default:

            printf(RED_COLOR "ERROR: calculateExprInStack() get node with incorrect type: %d\n" DEFAULT_COLOR,
                root_p->full_value.node_type);
            return RET_ERROR;
    }
}

char* getNameOfVar(backend_context_t* const back_context_p, const node_t* const root_p){

    assert(back_context_p);
    assert(root_p);
    assert(root_p->full_value.node_type == VAR_IDX_NODE);

    return VARS + (root_p->full_value.value.idx_in_table_of_names) * MAX_LEN_OF_VAR_NAME;
}

#undef OUT_FILE    
#undef NUM_OF_FUNCS
#undef FUNC_IDX    

#undef FUNC_NAME   
#undef VARS        
#undef NUM_OF_VARS 

#undef TYPE        
#undef OP_CODE     