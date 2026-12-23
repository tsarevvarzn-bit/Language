#include "..\..\Headers\Frontend\Parser.h"

#define TOKENS      (parsing_context_p->tok_array.first_token_p)
#define TOK_NUM     (parsing_context_p->tok_array.num_of_tokens)
#define IDX         (parsing_context_p->idx)
#define TXT         (parsing_context_p->txt)
#define VARS        (parsing_context_p->var_names)
#define OUT_FILE    (parsing_context_p->out_file)

#define POS         (TOKENS[IDX].position)
#define TYPE        (TOKENS[IDX].full_value.node_type)
#define OP_CODE     (TOKENS[IDX].full_value.value.operator_code)
#define START_POS   (TOKENS[start_idx].position)


#define RET_NULL_IF_END                                                             \
    if(IDX == TOK_NUM){                                                             \
            printf(YELLOW_COLOR "End of parsing by end of list\n" DEFAULT_COLOR);   \
            return NULL;                                                            \
    }

#define ASSERT_SYNTAX(check_value, comment)                                         \
    if(! (check_value)){                                                            \
                                                                                    \
        printf(RED_COLOR "SYNTAX ERROR: " comment " in %d str %d idx" DEFAULT_COLOR,\
            POS.str, POS.symbol);                                                   \
        printSyntaxError(TXT, POS);                                                 \
        IDX = start_idx;                                                            \
        return NULL;                                                                \
    }                                                           

#define ASSERT_SYNTAX_AND_SKIP(check_value, comment)                                            \
    ASSERT_SYNTAX(check_value, comment)                                                     \
    IDX++;


#define ASSERT_LANG_TOKEN(check_value, comment)                                                 \
    ASSERT_SYNTAX(IDX != TOK_NUM && TYPE == OPERATOR_NODE && OP_CODE == check_value, comment)  

#define ASSERT_LANG_TOKEN_AND_SKIP(check_value, comment)                                        \
    ASSERT_LANG_TOKEN(check_value, comment)                                                     \
    IDX++;


node_t* getInit(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;
    
    if(! (TYPE  == OPERATOR_NODE && OP_CODE == VAR_INIT_CODE)){

        return NULL;
    }
    IDX++;

    ASSERT_SYNTAX(IDX != TOK_NUM && TYPE == VARIABLE_NODE, "expected name of new var")
    node_t* var = &(TOKENS[IDX]);
    IDX++;


    ASSERT_LANG_TOKEN(EQUAL_CODE, "expected = after name of new var")
    IDX++;


    node_t* expr = getExpression(parsing_context_p);
    ASSERT_SYNTAX(expr != NULL, "expected expression - the value of new variable")

    addVarInTable(OUT_FILE, VARS, var);

    printf(YELLOW_COLOR "Detected init on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createOpNode(VAR_INIT_CODE, START_POS, var, expr);
}

node_t* getIf(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    if(! (TYPE == OPERATOR_NODE && OP_CODE == IF_CODE))
        return NULL;
    IDX++;

    ASSERT_LANG_TOKEN_AND_SKIP(L_P_ROUND_CODE, "expected '(' after if")

    node_t* expr = getExpression(parsing_context_p);
    ASSERT_SYNTAX(expr, "expected expression - if(...)")

    ASSERT_LANG_TOKEN_AND_SKIP(R_P_ROUND_CODE, "expected ')' after value of if")

    ASSERT_LANG_TOKEN_AND_SKIP(L_P_CURLY_CODE, "expected '{' - begin of code after if")

    node_t* inside_code = getCommands(parsing_context_p);
    ASSERT_SYNTAX(inside_code, "expected commands inside of if(){...}")
 
    ASSERT_LANG_TOKEN_AND_SKIP(R_P_CURLY_CODE, "expected '}' after code of if")

    printf(YELLOW_COLOR "Detected if on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createOpNode(IF_CODE, START_POS, expr, inside_code);
}

node_t* getVarEqual(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    if(! (TYPE == VARIABLE_NODE || TYPE == VAR_IDX_NODE))
        return NULL;
    

    ASSERT_SYNTAX(TYPE == VARIABLE_NODE, "error of parsing, variable with idx before parsing")

    ASSERT_SYNTAX(varToIdx(TOKENS + IDX, VARS), "expected initialization of var before usage")

    node_t* var = &TOKENS[IDX];
    
    IDX++;


    ASSERT_LANG_TOKEN_AND_SKIP(EQUAL_CODE, "expected = before new value of var")

    node_t* expr = getExpression(parsing_context_p);
    ASSERT_SYNTAX(expr, "expected expression - the new value of variable")

    printf(YELLOW_COLOR "Detected new val of var on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createOpNode(EQUAL_CODE, START_POS, var, expr);
}

node_t* getOutput(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    if(! (TYPE == OPERATOR_NODE && OP_CODE == OUTPUT_CODE))
        return NULL;
    
    IDX++;

    node_t* expr = getExpression(parsing_context_p);
    ASSERT_SYNTAX(expr, "expected expression - the value for output")

    printf(YELLOW_COLOR "Detected output on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createOpNode(OUTPUT_CODE, START_POS, expr, NULL);
}

node_t* getRet(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    if(! (TYPE == OPERATOR_NODE && OP_CODE == FUNC_RET_CODE))
        return NULL;

    IDX++;

    node_t* expr = getExpression(parsing_context_p);
    ASSERT_SYNTAX(expr, "expected expression - the value for return")

    printf(YELLOW_COLOR "Detected return on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createOpNode(FUNC_RET_CODE, START_POS, expr, NULL);
}

node_t* getExpression(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    node_t* left_part = getMulDiv(parsing_context_p);

    if(left_part == NULL || IDX == TOK_NUM)
        return left_part;

    node_t* right_part = NULL;

    operator_codes operation_op_code = OP_CODE;

    while(TYPE == OPERATOR_NODE && (operation_op_code == ADD_CODE || operation_op_code == SUB_CODE) && IDX != TOK_NUM){

        IDX++;
        
        ASSERT_SYNTAX(IDX != TOK_NUM, "expected part of math expression after + or -")

        right_part = getMulDiv(parsing_context_p);

        left_part  = createOpNode(operation_op_code, POS, left_part, right_part);

        operation_op_code = OP_CODE;
    }

    return left_part;
}

node_t* getMulDiv(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    node_t* left_part  = getParenthesis(parsing_context_p);

    if(left_part == NULL || IDX == TOK_NUM)
        return left_part;

    node_t* right_part = NULL;

    printf("Try to detect MulDiv in %d str %d symbol\n", POS.str, POS.symbol);

    operator_codes operation_op_code = OP_CODE;

    while(TYPE == OPERATOR_NODE && (operation_op_code == MUL_CODE || operation_op_code == DIV_CODE) && IDX != TOK_NUM){

        IDX++;
        
        ASSERT_SYNTAX(IDX != TOK_NUM, "expected part of math expression after * or /")

        right_part = getParenthesis(parsing_context_p);

        left_part  = createOpNode(operation_op_code, POS, left_part, right_part);

        operation_op_code = OP_CODE;
    }

    return left_part;
}

node_t* getParenthesis(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* val  = NULL;

    int start_idx = IDX;

    if(TYPE == OPERATOR_NODE && OP_CODE == L_P_ROUND_CODE){
        
        IDX++;

        val = getExpression(parsing_context_p);

        ASSERT_LANG_TOKEN_AND_SKIP(R_P_CURLY_CODE, "expected ')' in expression")

    }else{

        val = getNumVarInCAll(parsing_context_p);
    }
    
    return val;
}

node_t* getNumVarInCAll(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    node_t* val = NULL;

    if((val = getNumber(parsing_context_p)) != NULL){

        return val;
    }

    if((val = getVar(parsing_context_p)) != NULL){

        return val;
    }

    if((val = getInput(parsing_context_p)) != NULL){

        return val;
    }

    if((val = getCall(parsing_context_p)) != NULL){

        return val;
    }

    ASSERT_SYNTAX(0, "expected number, var, in or call")
}

node_t* getNumber(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    types_of_node node_type = TYPE;

    if(node_type == CONST_NODE){

        printf(YELLOW_COLOR "Detected const on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        node_t* new_node_p = &(TOKENS[IDX]);
        IDX++;
        return new_node_p;
    }

    return NULL;
}

node_t* getVar(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    ASSERT_SYNTAX(TYPE != VAR_IDX_NODE, "error of parsing, variable with idx before parsing")

    if(TYPE == VARIABLE_NODE){

        ASSERT_SYNTAX(varToIdx(TOKENS + IDX, VARS), "expected initialization before usage")
        printf(YELLOW_COLOR "Detected var on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        
        node_t* new_node_p = &(TOKENS[IDX]);
        IDX++;
        return new_node_p;
    }

    return NULL;
}

node_t* getInput(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    if((TYPE == OPERATOR_NODE) && (OP_CODE == INPUT_CODE)){

        printf(YELLOW_COLOR "Detected input on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        node_t* new_node_p = &(TOKENS[IDX]);
        IDX++;
        return new_node_p;
    }

    return NULL;
}

node_t* getCall(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    if((TYPE == OPERATOR_NODE) && (OP_CODE == FUNC_CALL_CODE)){

        IDX++;

        ASSERT_SYNTAX(TYPE == VARIABLE_NODE, "expected name of function after call")
        node_t* func_name = TOKENS + IDX;
        IDX++;

        ASSERT_LANG_TOKEN(L_P_ROUND_CODE, "expected '(' after name of function for call")
        IDX++;
        
        node_t* param_p = getExpression(parsing_context_p);
        ASSERT_SYNTAX(param_p, "expected expression - the value of param for call")

        ASSERT_LANG_TOKEN(R_P_ROUND_CODE, "expected ')' after name of function for call")
        IDX++;

        return createOpNode(FUNC_CALL_CODE, START_POS, func_name, param_p);
    }

    return NULL;
}

node_t* checkOnEOL(parsing_context_t* const parsing_context_p, node_t* val){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    ASSERT_SYNTAX_AND_SKIP(TYPE == OPERATOR_NODE && OP_CODE == EOL_CODE, "expected ;")

    return val;
}

bool varToIdx(node_t * const node_p, const char* const vars_array){

    assert(node_p);
    assert(vars_array);
    assert(node_p->full_value.node_type == VARIABLE_NODE);

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(strncmp(node_p->full_value.value.name, vars_array + i * MAX_LEN_OF_VAR_NAME, MAX_LEN_OF_VAR_NAME) == 0){

            node_p->full_value.node_type = VAR_IDX_NODE;
            node_p->full_value.value.idx_in_table_of_names = i;
            return true;
        }
    }

    return false;
}

bool addVarInTable(FILE* const out_file, char* const vars_array, node_t* node_p){

    assert(vars_array);
    assert(node_p);
    assert(node_p->full_value.node_type == VARIABLE_NODE);

    const char* const name = node_p->full_value.value.name;

    for(int i = 0; i < MAX_NUM_OF_VARS; i++){

        if(vars_array[i * MAX_LEN_OF_VAR_NAME] == '\0'){

            fprintf(out_file, "%d | %s\n", i, name);
            strncpy(vars_array + i * MAX_LEN_OF_VAR_NAME, name, MAX_LEN_OF_VAR_NAME);

            node_p->full_value.node_type = VAR_IDX_NODE;
            node_p->full_value.value.idx_in_table_of_names = i;
            
            return true;
        }
    }

    printf(RED_COLOR "ERROR: too many vars in code, max num of vars: %d" DEFAULT_COLOR, MAX_NUM_OF_VARS);
    return false;
}


#undef TOKENS
#undef TOK_NUM
#undef IDX

#undef POS
#undef TYPE
#undef OP_CODE
#undef MATH_CODE
#undef START_POS
