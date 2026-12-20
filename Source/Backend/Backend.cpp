#include "..\..\Headers\Backend\Backend.h"

#define RET_IF_ERROR(func)  \
if(func == RET_ERROR){      \
                            \
    return RET_ERROR;       \
}

#define OUT_FILE    (back_context.out_file)
#define VARS        (back_context.vars_table)
#define TYPE        (root_p->full_value.node_type)
#define OP_CODE     (root_p->full_value.value.operator_code)

    
// return_codes printCommandsTreeInAsmFile(node_t* root_p, const char* const name_of_asm_file, const char* const vars_array){

//     assert(root_p);
//     assert(name_of_asm_file);

//     backend_context_t back_context = {

//         .out_file = fopen(name_of_asm_file, "w"),
//         .vars_table = createVarsTable(vars_array)
//     };

//     if(back_context.out_file == NULL){

//         printf(RED_COLOR "ERROR: can't open file for asm out with name: <%s>\n" DEFAULT_COLOR, name_of_asm_file);
//         return RET_ERROR;
//     }

//     printf("Start recoursing\n");

//     printCommandsInFile(back_context, root_p);

//     printf("End recoursing\n");
    
//     fclose(back_context.out_file);

//     printf(GREEN_COLOR "Correct printing asm code in %s file\n" DEFAULT_COLOR, name_of_asm_file);

//     return RET_CORRECT;
// }

return_codes printCommandsInFile(const backend_context_t back_context, const node_t* const root_p){
    
    if(root_p == NULL)
        return RET_CORRECT;

    if(TYPE != OPERATOR_NODE){

        printf(RED_COLOR "ERROR: not lang operation on input of printCommandsInFile()\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
    }

    switch(OP_CODE){

        case OP_CONNECT_CODE:

            RET_IF_ERROR(printCommandsInFile(back_context, root_p->left_p))
            return       printCommandsInFile(back_context, root_p->right_p);
        
        case VAR_INIT_CODE: return printVarInitCode (back_context, root_p);

        case IF_CODE:       return printIf          (back_context, root_p);
        
        case OUTPUT_CODE:   return printOutput      (back_context, root_p);

        case EQUAL_CODE:    return printNewVarVal   (back_context, root_p);

        default:
            printf(RED_COLOR "ERROR: incorrect lang operation code on input of printCommandsInFile(): %d", 
                root_p->full_value.value.operator_code);
            return RET_ERROR;
    }
}

return_codes printVarInitCode(const backend_context_t back_context, const node_t* const root_p){
    
    assert(OP_CODE == VAR_INIT_CODE);

    if(root_p->left_p == NULL || root_p->left_p->full_value.node_type != VARIABLE_NODE){

        printf(RED_COLOR "ERROR: incorrect left kid of var init node, expected variable node\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    if(root_p->right_p == NULL){

        printf(RED_COLOR "ERROR: there is no right kid of var init node, expected expression\n" DEFAULT_COLOR);
    }

    RET_IF_ERROR(calculateExprInStack(back_context, root_p->right_p))

    fprintf(OUT_FILE, 
        "PUSH [%d]\n"
        "// Инициализируем переменную %s\n",
    root_p->full_value.value.name);

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(VARS[i].name != ""){

            strncpy(VARS[i].name, root_p->left_p->full_value.value.name, MAX_LEN_OF_VAR_NAME);
            VARS[i].idx = BEGIN_OF_FREE_RAM + i;

            calculateExprInStack(OUT_FILE, root_p->right_p, VARS);

            fprintf(OUT_FILE, 
                "PUSH [%d]\n"
                "// Инициализируем переменную %s\n",
            VARS[i].name);

            break;
        }
    }
}

return_codes printIf(const backend_context_t back_context, const node_t* const root_p){

    assert(OUT_FILE);
    assert(root_p);
    assert(VARS);
    assert(root_p->full_value.value.lang_op_code == IF_CODE);

    static int num_of_if = 0;

    if(root_p->left_p == NULL){

        printf(RED_COLOR "ERROR: there is no left kid of if\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    calculateExprInStack(OUT_FILE, root_p->left_p, VARS);

    fprintf(OUT_FILE,
        "// If, проверяем является ли выражение нулем:\n"
        "PUSH 0\n"
        "JNE :endif_%d\n\n",
    num_of_if);

    num_of_if++;

    if(printCommandsInFile(OUT_FILE, root_p, VARS) == RET_ERROR){

        return RET_ERROR;
    }
    
    fprintf(OUT_FILE,
        "\n:endif_%d\n",
    num_of_if);

    return RET_CORRECT;
}

return_codes printOutput(const backend_context_t back_context, const node_t* const root_p){

    assert(OUT_FILE);
    assert(root_p);
    assert(VARS);
    assert(root_p->full_value.value.lang_op_code == OUTPUT_CODE);


    if(root_p->left_p == NULL){

        printf(RED_COLOR "ERROR: there is no left kid of output\n" DEFAULT_COLOR);
        printValueOfNode(stdout, root_p->full_value);
        return RET_ERROR;
    }

    calculateExprInStack(OUT_FILE, root_p->left_p, VARS);

    fprintf(OUT_FILE,
        "OUT\n"
    );

    return RET_CORRECT;
}

return_codes printNewVarVal(const backend_context_t back_context, const node_t* const root_p){

    assert(OUT_FILE);
    assert(root_p);
    assert(VARS);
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

        if(strncmp(VARS[i].name, root_p->left_p->full_value.value.name , MAX_LEN_OF_VAR_NAME) == 0){

            calculateExprInStack(OUT_FILE, root_p, VARS);

            fprintf(OUT_FILE,
                "PUSH [%d]\n",
                "// Присваиваем новое значение переменной %s\n",
            VARS[i].idx, VARS[i].name);

            return RET_CORRECT;
        }
    }

    return RET_ERROR;
}

return_codes calculateExprInStack(const backend_context_t back_context, const node_t* const root_p){

    assert(OUT_FILE);
    assert(node_p);
    assert(VARS);

    return_codes ret_code = RET_CORRECT;

    switch (node_p->full_value.node_type){

        case CONST_NODE:

            fprintf(OUT_FILE,
                "PUSH %lg\n",
            node_p->full_value.value.const_value);

            break;

        case MATH_OP_NODE:

            if(calculateExprInStack(OUT_FILE, node_p->left_p , VARS) == RET_ERROR)
                return RET_ERROR;
            
            if(calculateExprInStack(OUT_FILE, node_p->right_p, VARS) == RET_ERROR)
                return RET_ERROR;

            fprintf(OUT_FILE,
                "%s\n",
            OPERATORS[node_p->full_value.value.math_op_code]);

            break;
        
        case VARIABLE_NODE:
            
            putVarInStack(OUT_FILE, node_p, VARS);
            break;
        
        case OP_NODE:
                
            printf(RED_COLOR "ERROR: calculateExprInStack() get lang op node\n" DEFAULT_COLOR);
            return RET_ERROR;
        
        default:

            printf(RED_COLOR "ERROR: calculateExprInStack() get node with incorrect type: %d\n" DEFAULT_COLOR,
                node_p->full_value.node_type);
            return RET_ERROR;
    }

    return RET_CORRECT;
}

return_codes putVarValueInStack(const backend_context_t back_context, const node_t* const root_p){

    assert(OUT_FILE);
    assert(node_p);
    assert(VARS);

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(strncmp(VARS[i].name, node_p->left_p->full_value.value.name, MAX_LEN_OF_VAR_NAME) == 0){

            fprintf(OUT_FILE,
                "POP [%d]\n",
                "// Загружаем значение переменной %s\n",
            VARS[i].idx, VARS[i].name);

            return RET_CORRECT;
        }
    }
}

var_info_t* createVarsTable(const char* const vars){

    assert(vars);

    var_info_t* vars_info = (var_info_t*) calloc(MAX_NUM_OF_VARS, sizeof(var_info_t));

    if(vars_info == NULL){

        printf(RED_COLOR "ERROR: can't allocate memory for vars table for backend\n" DEFAULT_COLOR);
    }

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        strncpy(vars_info[i].name, vars + i * MAX_LEN_OF_VAR_NAME, MAX_LEN_OF_VAR_NAME);

        vars_info[i].memory_idx = BEGIN_OF_FREE_RAM + i;
    }

    return vars_info;
}