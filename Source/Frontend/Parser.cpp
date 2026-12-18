#include "..\..\Headers\Frontend\Parser.h"

#define TOKENS      (parsing_context_p->tok_array.first_token_p)
#define TOK_NUM     (parsing_context_p->tok_array.num_of_tokens)
#define IDX         (parsing_context_p->idx)
#define TXT         (parsing_context_p->txt)

#define POS         (TOKENS[IDX].position)
#define TYPE        (TOKENS[IDX].full_value.node_type)
#define LANG_CODE   (TOKENS[IDX].full_value.value.lang_op_code)
#define MATH_CODE   (TOKENS[IDX].full_value.value.math_op_code)
#define START_POS   (TOKENS[start_idx].position)

#define RET_NULL_IF_END                                                             \
    if(IDX == TOK_NUM - 1){                                                         \
            printf(YELLOW_COLOR "End of parsing by end of list\n" DEFAULT_COLOR);   \
            return NULL;                                                            \
    }

#define ASSERT_LANG_TOKEN(check_value, comment)                                     \
    if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == check_value)){ \
                                                                                    \
        printf(RED_COLOR "SYNTAX ERROR: " comment " in %d str %d idx" DEFAULT_COLOR,\
            POS.str, POS.symbol);                                                   \
        printSyntaxError(TXT, POS);                                                 \
        IDX = start_idx;                                                            \
        return NULL;                                                                \
    }                                                           

node_t* getG(tokens_array_t tok_array, const char* const txt){

    assert(txt);

    parsing_context_t parsing_context = {

        .tok_array = tok_array,
        .idx = 0, 
        .txt = txt
    };

    parsing_context_t* parsing_context_p = &parsing_context;

    node_t* val = getCommands(&parsing_context);

    if(IDX != TOK_NUM - 1){

        printf(RED_COLOR "SYNTAX ERROR: expected command in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(txt, POS);

        return NULL;
    }

    return val;
}

node_t* getCommands(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* left_part  = createLangOpNode(OP_CONNECT_CODE, POS, getCommand(parsing_context_p), NULL);
    node_t* first_p = left_part;
    node_t* right_part = getCommand(parsing_context_p);

    while(right_part != NULL){

        left_part->right_p = createLangOpNode(OP_CONNECT_CODE, POS, right_part, NULL);
        left_part = left_part->right_p;
        right_part = getCommand(parsing_context_p);

    }
    
    return first_p;
}

node_t* getCommand(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* val = NULL;
    
    if(     (val = getInit(parsing_context_p)) != NULL){
        
        return checkOnEOL(parsing_context_p, val);

    }else if((val = getVarEqual(parsing_context_p)) != NULL){

        return checkOnEOL(parsing_context_p, val);

    }else if((val = getOutput(parsing_context_p)) != NULL){

        return checkOnEOL(parsing_context_p, val);

    }else if((val = getIf(parsing_context_p)) != NULL){

        return val;
    }

    return NULL;
}

node_t* getInit(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);

    int start_idx = IDX;
    
    if(! (TYPE  == LANG_OP_NODE && LANG_CODE == VAR_INIT_CODE)){

        return NULL;
    }

    IDX++;
    node_t* var = NULL;

    if(IDX != TOK_NUM - 1 && TYPE == VARIABLE_NODE){

        var = &(TOKENS[IDX]);
        IDX++;

    }else{

        printf(RED_COLOR "SYNTAX ERROR: expected name of new var in %d str %d idx\n" DEFAULT_COLOR, POS.str, POS.symbol);
        printSyntaxError(TXT, POS);
        IDX = start_idx;
        return NULL;
    }

    ASSERT_LANG_TOKEN(EQUAL_CODE, "expected = after name of new var")

    // if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == EQUAL_CODE)){

    //     printf(RED_COLOR "SYNTAX ERROR: expected name of new var in %d str %d idx\n" DEFAULT_COLOR, POS.str, POS.symbol);
    //     printSyntaxError(TXT, POS);
    //     IDX = start_idx;
    //     return NULL;
    // }

    IDX++;
    node_t* expr = NULL;

    if(! (expr = getExpression(parsing_context_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value of new variable in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(TXT, POS);
        IDX = start_idx;
        return NULL;
    }

    // printf(YELLOW_COLOR "Detected init on %d str %d idx\n" DEFAULT_COLOR, 
    //     start_token_p->position.str, start_token_p->position.symbol);

    return createLangOpNode(VAR_INIT_CODE, START_POS, var, expr);
}

node_t* getIf(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);

    int start_idx = IDX;

    if(! (TYPE == LANG_OP_NODE && 
          LANG_CODE == IF_CODE)){

        return NULL;
    }

    IDX++;

    ASSERT_LANG_TOKEN(L_P_ROUND_CODE, "expected '('")

    // if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == L_P_ROUND_CODE)){

    //     printf(RED_COLOR "SYNTAX ERROR: expected '(' in %d str %d idx\n" DEFAULT_COLOR, 
    //         POS.str, POS.symbol);
    //     printSyntaxError(TXT, POS);
    //     IDX = start_idx;
    //     return NULL;
    // }

    IDX++;

    node_t* expr = getExpression(parsing_context_p);

    if(expr == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - if(...) in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(TXT, POS);
        IDX = start_idx;
        return NULL;
    }

    ASSERT_LANG_TOKEN(R_P_ROUND_CODE, "expected ')'")

    // if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == L_P_ROUND_CODE)){

    //     printf(RED_COLOR "SYNTAX ERROR: expected '(' in %d str %d idx\n" DEFAULT_COLOR, 
    //         POS.str, POS.symbol);
    //     printSyntaxError(TXT, POS);
    //     IDX = start_idx;
    //     return NULL;
    // }

    IDX++;

    ASSERT_LANG_TOKEN(L_P_CURLY_CODE, "expected '{' - begin of code after if")

    // if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == L_P_CURLY_CODE)){

    //     printf(RED_COLOR "SYNTAX ERROR: expected '{' - begin of code after if in %d str %d idx\n" DEFAULT_COLOR, 
    //         POS.str, POS.symbol);
    //     printSyntaxError(TXT, POS);
    //     IDX = start_idx;
    //     return NULL;
    // }

    IDX++;

    node_t* inside_code = getCommands(parsing_context_p);

    if(inside_code == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected commands inside of if(){...} in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(TXT, POS);
        IDX = start_idx;
        return NULL;
    }  

    ASSERT_LANG_TOKEN(R_P_CURLY_CODE, "expected '}' after code of if")

    // if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == R_P_CURLY_CODE)){

    //     printf(RED_COLOR "SYNTAX ERROR: expected '}' after code of if in %d str %d idx\n" DEFAULT_COLOR, 
    //         POS.str, POS.symbol);
    //     printSyntaxError(TXT, POS);
    //     IDX = start_idx;
    //     return NULL;
    // }

    IDX++;

    printf(YELLOW_COLOR "Detected if on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createLangOpNode(IF_CODE, START_POS, expr, inside_code);
}

node_t* getVarEqual(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);

    int start_idx = IDX;

    if(! (TYPE == VARIABLE_NODE)){

        return NULL;
    }

    node_t* var = &TOKENS[IDX];
    IDX++;

    ASSERT_LANG_TOKEN(EQUAL_CODE, "expected = before new value of var")

    // if(! (IDX != TOK_NUM - 1 && TYPE == LANG_OP_NODE && LANG_CODE == EQUAL_CODE)){

    //     printf(RED_COLOR "SYNTAX ERROR: expected equal: %s before new value of var in %d str %d idx\n" DEFAULT_COLOR, 
    //         LANG_OPS[EQUAL_CODE], POS.str, POS.symbol);

    //     printSyntaxError(TXT, POS);
    //     IDX = start_idx;
    //     return NULL;
    // }

    IDX++;

    node_t* expr = NULL;
    if(! (expr = getExpression(parsing_context_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value of variable in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(TXT, POS);
        IDX = start_idx;
        return NULL;
    }

    printf(YELLOW_COLOR "Detected new val of var on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createLangOpNode(NEW_VAR_VAL, START_POS, var, expr);
}

node_t* getOutput(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);

    int start_idx = IDX;

    if(! (TYPE == LANG_OP_NODE && LANG_CODE == OUTPUT_CODE)){

        return NULL;
    }

    IDX++;

    node_t* expr = NULL;
    if(! (expr = getExpression(parsing_context_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value for output in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(TXT, POS);
        IDX = start_idx;
        return NULL;
    }

    printf(YELLOW_COLOR "Detected output on %d str %d idx\n" DEFAULT_COLOR, 
        START_POS.str, START_POS.symbol);

    return createLangOpNode(OUTPUT_CODE, START_POS, expr, NULL);
}

node_t* getExpression(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* left_part = getMulDiv(parsing_context_p);

    if(left_part == NULL || IDX == TOK_NUM - 1){

        return left_part;
    }

    node_t* right_part = NULL;

    while(TYPE == MATH_OP_NODE && (MATH_CODE == OP_ADD || MATH_CODE == OP_SUB)){

        printf(YELLOW_COLOR "Detect AddSub in %d str %d idx\n" DEFAULT_COLOR, POS.str, POS.symbol);

        IDX++;
        
        if(IDX == TOK_NUM - 1){

            printf(RED_COLOR "SYNTAX ERROR: expected part of math expression after + ot - in %d str %d idx\n" DEFAULT_COLOR, 
                POS.str, POS.symbol);
            printSyntaxError(TXT, POS);
            return NULL;
        }

        right_part = getMulDiv(parsing_context_p);

        if(MATH_CODE == OP_ADD){

            left_part  = createMathOpNode(OP_ADD, POS, left_part, right_part);

        }else{
            
            left_part  = createMathOpNode(OP_SUB, POS, left_part, right_part);
        }

        if(IDX == TOK_NUM - 1){

            return left_part;
        }
    }

    return left_part;
}

node_t* getMulDiv(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* left_part  = getParenthesis(parsing_context_p);

    if(left_part == NULL || IDX == TOK_NUM - 1){

        return left_part;
    }

    node_t* right_part = NULL;

    printf("Try to detect MulDiv in %d str %d symbol\n", POS.str, POS.symbol);

    while(TYPE == MATH_OP_NODE && (MATH_CODE == OP_MUL || MATH_CODE == OP_DIV)){

        printf(YELLOW_COLOR "Detected MulDiv on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);

        IDX++;
        
        if(IDX == TOK_NUM - 1){

            printf(RED_COLOR "SYNTAX ERROR: expected part of math expression after + ot - in %d str %d idx\n" DEFAULT_COLOR, 
                POS.str, POS.symbol);
            printSyntaxError(TXT, POS);
            return NULL;
        }

        right_part = getParenthesis(parsing_context_p);

        if(MATH_CODE == OP_MUL){
            
            left_part = createMathOpNode(OP_MUL, POS, left_part, right_part);

        }else{

            left_part = createMathOpNode(OP_DIV, POS, left_part, right_part);
        }

        if(IDX == TOK_NUM - 1){

            return left_part;
        }
    }

    return left_part;
}

node_t* getParenthesis(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* val  = NULL;

    if(TYPE == LANG_OP_NODE && LANG_CODE == L_P_ROUND_CODE){

        printf(YELLOW_COLOR "Detected ( in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);

        IDX++;

        printf("Try to detect after ( in %d str %d idx\n", POS.str, POS.symbol);

        val = getExpression(parsing_context_p);

        printf("Try to detect ) in %d str %d idx\n", POS.str, POS.symbol);

        if(TYPE == LANG_OP_NODE && LANG_CODE == R_P_ROUND_CODE){

            printf(YELLOW_COLOR "Detected ) on %d str %d idx\n" DEFAULT_COLOR, 
                POS.str, POS.symbol);
            IDX++;

        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected ')' in %d str %d symbol\n" DEFAULT_COLOR, 
                POS.str, POS.symbol);
            printSyntaxError(TXT, POS);

            return NULL;
        }

    }else{

        val = getNumberOrVarOrIn(parsing_context_p);
    }
    
    return val;
}

node_t* getNumberOrVarOrIn(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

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

    printf(RED_COLOR "SYNTAX ERROR: expected number or var in %d str %d idx\n" DEFAULT_COLOR, 
        POS.str, POS.symbol);
    printSyntaxError(TXT, POS);

    return NULL;
}

node_t* getNumber(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    types_of_node node_type = TYPE;

    if(node_type == CONST_NODE){

        printf(YELLOW_COLOR "Detected const on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        node_t* new_node = &(TOKENS[IDX]);
        IDX++;
        return new_node;
    }

    return NULL;
}

node_t* getVar(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    types_of_node node_type = TYPE;

    if(node_type == VARIABLE_NODE){

        printf(YELLOW_COLOR "Detected var on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        node_t* new_node = &(TOKENS[IDX]);
        IDX++;
        return new_node;
    }

    return NULL;
}

node_t* getInput(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    if((TYPE== LANG_OP_NODE) && (LANG_CODE = INPUT_CODE)){

        printf(YELLOW_COLOR "Detected input on %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        node_t* new_node = &(TOKENS[IDX]);
        IDX++;
        return new_node;
    }

    return NULL;
}

node_t* checkOnEOL(parsing_context_t* const parsing_context_p, node_t* val){

    assert(parsing_context_p);

    if(! (TYPE == LANG_OP_NODE && LANG_CODE == EOL_CODE)){

        printf(RED_COLOR "SYNTAX ERROR: expected end of command %s in %d str %d symbol\n" DEFAULT_COLOR, 
            LANG_OPS[EOL_CODE], POS.str, POS.symbol);

        printSyntaxError(TXT, POS);

        return NULL;
    }

    IDX++;

    return val;
}

#undef TOKENS
#undef TOK_NUM
#undef IDX

#undef POS
#undef TYPE
#undef LANG_CODE
#undef MATH_CODE
#undef START_POS
