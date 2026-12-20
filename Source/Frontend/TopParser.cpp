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

#define ASSERT_LANG_TOKEN(check_value, comment)                                                 \
    ASSERT_SYNTAX(IDX != TOK_NUM && TYPE == OPERATOR_NODE && OP_CODE == check_value, comment)  



return_codes parseTokensAndPrintAST(tokens_array_t tok_array, const char* const txt, const char* const out_file_name){

    assert(txt);

    parsing_context_t parsing_context = {

        .tok_array = tok_array,
        .idx = 0, 
        .txt = txt,
        .out_file = fopen(out_file_name, "w")
    };

    parsing_context_t* parsing_context_p = &parsing_context;

    node_t* root_p = getFunctions(parsing_context_p);

    if(IDX != TOK_NUM){

        printf(RED_COLOR "PARSING ERROR: can't parsing, expected right function in %d str %d idx\n" DEFAULT_COLOR, 
            POS.str, POS.symbol);
        printSyntaxError(txt, POS);

        return RET_ERROR;
    }

    visualizeTree(root_p);

    printSubtreeInFile(root_p, OUT_FILE);

    fclose(OUT_FILE);

    return RET_CORRECT;
}

node_t* getFunctions(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* left_part  = createOpNode(OP_CONNECT_CODE, POS, getFunction(parsing_context_p), NULL);

    if(left_part->left_p == NULL)
        return left_part;

    node_t* first_p = left_part;
    node_t* right_part = getFunction(parsing_context_p);

    while(right_part != NULL){

        left_part->right_p = createOpNode(OP_CONNECT_CODE, POS, right_part, NULL);
        left_part = left_part->right_p;
        right_part = getFunction(parsing_context_p);

    }
    
    return first_p;
}

node_t* getFunction(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    int start_idx = IDX;

    ASSERT_LANG_TOKEN(FUNC_DEF_CODE, "expected definition of function")

    VARS = (char*) calloc(MAX_NUM_OF_VARS, sizeof(char) * MAX_LEN_OF_VAR_NAME);

    ASSERT_SYNTAX(VARS != NULL, "can't allocate enough memory for var names table")
    IDX++;

    ASSERT_SYNTAX(TOKENS[IDX].full_value.node_type == VARIABLE_NODE, "expected name of function after func def command")
    fprintf(OUT_FILE, "%s\n", TOKENS[IDX].full_value.value.name);
    node_t* func_name = TOKENS + IDX;
    IDX++;


    ASSERT_LANG_TOKEN(L_P_ROUND_CODE, "expected '(' after name of function")
    IDX++;
    
    ASSERT_LANG_TOKEN(VAR_INIT_CODE, "expected signal - var init after name of function")
    IDX++;

    ASSERT_SYNTAX(TYPE == VARIABLE_NODE, "expected param of function")
    addVarInTable(OUT_FILE, VARS, TOKENS + IDX);
    node_t* func_right_root_p = createOpNode(OP_CONNECT_CODE, POS, TOKENS + IDX, NULL);
    IDX++;

    ASSERT_LANG_TOKEN(R_P_ROUND_CODE, "expected ')' after name of function")
    IDX++;


    ASSERT_LANG_TOKEN(L_P_CURLY_CODE, "expected '{' after name of function")
    IDX++;

    func_right_root_p->right_p = getCommands(parsing_context_p);
    node_t* func_root_p = createOpNode(FUNC_DEF_CODE, POS, func_name, func_right_root_p);

    ASSERT_SYNTAX(func_root_p != NULL, "expected code of function")

    ASSERT_LANG_TOKEN(R_P_CURLY_CODE, "expected '}' after name of function")
    IDX++;

    return func_root_p;
}

node_t* getCommands(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* left_part  = createOpNode(OP_CONNECT_CODE, POS, getCommand(parsing_context_p), NULL);

    if(left_part->left_p == NULL)
        return left_part;

    node_t* first_p = left_part;
    node_t* right_part = getCommand(parsing_context_p);

    while(right_part != NULL){

        left_part->right_p = createOpNode(OP_CONNECT_CODE, POS, right_part, NULL);
        left_part = left_part->right_p;
        right_part = getCommand(parsing_context_p);

    }
    
    return first_p;
}

// func_connect(main(param(a)(param(b)))())(func_connect(calc_descr(param(a)())())(func_connect(calc_lin_eq()())()))

node_t* getCommand(parsing_context_t* const parsing_context_p){

    assert(parsing_context_p);
    RET_NULL_IF_END

    node_t* val = NULL;

    printf("%d %d", POS.str, POS.symbol);

    printValueOfNode(stdout, TOKENS[IDX].full_value);
    
    if(     (val = getInit(parsing_context_p)) != NULL){
        
        return checkOnEOL(parsing_context_p, val);

    }else if((val = getVarEqual(parsing_context_p)) != NULL){

        return checkOnEOL(parsing_context_p, val);

    }else if((val = getOutput(parsing_context_p)) != NULL){

        return checkOnEOL(parsing_context_p, val);

    }else if((val = getIf(parsing_context_p)) != NULL){

        return val;

    }else if((val = getRet(parsing_context_p)) != NULL){

        return checkOnEOL(parsing_context_p, val);
    }

    printf("Can't get command\n");
    return NULL;
}

#undef TOKENS
#undef TOK_NUM
#undef IDX

#undef POS
#undef TYPE
#undef OP_CODE
#undef MATH_CODE
#undef START_POS