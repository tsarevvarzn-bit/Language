#include "..\Headers\Parser.h"

#define RET_NULL_IF_END                                                             \
    if(*token_p_p == NULL){                                                         \
            printf(YELLOW_COLOR "End of parsing by end of list\n" DEFAULT_COLOR);   \
            return NULL;                                                            \
    }

node_t* getG(const char* const str, const token_t* token_p){

    assert(str);
    assert(token_p);

    node_t* val = getCommands(str, &token_p);

    if(token_p != NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected command in %d str %d idx\n" DEFAULT_COLOR, token_p->position.str, token_p->position.symbol);
        printSyntaxError(str, token_p->position);

        return NULL;
    }

    return val;
}

node_t* getCommands(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* left_part  = createLangOpNode(OP_CONNECT_CODE, getCommand(str, token_p_p), NULL);
    node_t* first_p = left_part;
    node_t* right_part = getCommand(str, token_p_p);

    while(right_part != NULL){

        left_part->right_p = createLangOpNode(OP_CONNECT_CODE, right_part, NULL);
        left_part = left_part->right_p;
        right_part = getCommand(str, token_p_p);

    }
    
    return first_p;
}

node_t* getCommand(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* val = NULL;
    
    if((val = getInit(str, token_p_p)) != NULL){
        
        return checkOnEOL(str, token_p_p, val);

    }else if((val = getVarEqual(str, token_p_p)) != NULL){

        return checkOnEOL(str, token_p_p, val);

    }else if((val = getOutput(str, token_p_p)) != NULL){

        return checkOnEOL(str, token_p_p, val);

    }else if((val = getIf(str, token_p_p)) != NULL){

        return val;
    }

    return NULL;
}

node_t* getInit(const char* const str, const token_t * * token_p_p){

    assert(str);
    assert(token_p_p);
    assert(*token_p_p);

    const token_t* start_token_p = *token_p_p;

    if(! ((*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
          (*token_p_p)->node_p->full_value.value.lang_op_code == VAR_INIT_CODE)){

        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* var = NULL;

    if((*token_p_p) != NULL && (*token_p_p)->node_p->full_value.node_type == VARIABLE_NODE){

        var = (*token_p_p)->node_p;
        (*token_p_p) = (*token_p_p)->next_token_p;

    }else{

        printf(RED_COLOR "SYNTAX ERROR: expected name of new var in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    if(! ((*token_p_p) != NULL &&
          (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
          (*token_p_p)->node_p->full_value.value.lang_op_code == EQUAL_CODE)){

        printf(RED_COLOR "SYNTAX ERROR: expected name of new var in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* expr = NULL;
    if(! (expr = getExpression(str, token_p_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value of new variable in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    printf(YELLOW_COLOR "Detected init on %d str %d idx\n" DEFAULT_COLOR, 
        start_token_p->position.str, start_token_p->position.symbol);

    return createLangOpNode(VAR_INIT_CODE, var, expr);
}

node_t* getIf(const char* const str, const token_t * * token_p_p){

    assert(str);
    assert(token_p_p);
    assert(*token_p_p);

    const token_t* start_token_p = *token_p_p;

    if(! ((*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
          (*token_p_p)->node_p->full_value.value.lang_op_code == IF_CODE)){

        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;


    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == L_P_ROUND_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '(' in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* expr = getExpression(str, token_p_p);

    if(expr == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - if(...) in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == L_P_ROUND_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '(' in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == L_P_CURLY_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '{' - begin of code after if in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* inside_code = getCommands(str, token_p_p);

    if(inside_code == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected commands inside of if(){...} in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == R_P_CURLY_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '}' after code of if in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    printf(YELLOW_COLOR "Detected if on %d str %d idx\n" DEFAULT_COLOR, 
        start_token_p->position.str, start_token_p->position.symbol);

    return createLangOpNode(IF_CODE, expr, inside_code);
}

node_t* getVarEqual(const char* const str, const token_t * * token_p_p){

    assert(str);
    assert(token_p_p);
    assert(*token_p_p);

    const token_t* start_token_p = *token_p_p;
    
    node_t* var = NULL;

    if(! ((*token_p_p)->node_p->full_value.node_type == VARIABLE_NODE)){

        return NULL;
    }

    var = (*token_p_p)->node_p;
    (*token_p_p) = (*token_p_p)->next_token_p;

    if(! ((*token_p_p) != NULL &&
          (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
          (*token_p_p)->node_p->full_value.value.lang_op_code == EQUAL_CODE)){

        printf(RED_COLOR "SYNTAX ERROR: expected equal: %s before new value of var in %d str %d idx\n" DEFAULT_COLOR, 
            LANG_OPS[EQUAL_CODE], (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* expr = NULL;
    if(! (expr = getExpression(str, token_p_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value of variable in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    printf(YELLOW_COLOR "Detected new val of var on %d str %d idx\n" DEFAULT_COLOR, 
        start_token_p->position.str, start_token_p->position.symbol);

    return createLangOpNode(NEW_VAR_VAL, var, expr);
}

node_t* getOutput(const char* const str, const token_t * * token_p_p){

    assert(str);
    assert(token_p_p);
    assert(*token_p_p);

    const token_t* start_token_p = *token_p_p;

    if(! ((*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
          (*token_p_p)->node_p->full_value.value.lang_op_code == OUTPUT_CODE)){

        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* expr = NULL;
    if(! (expr = getExpression(str, token_p_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value for output in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        printSyntaxError(str, (*token_p_p)->position);
        *token_p_p = start_token_p;
        return NULL;
    }

    printf(YELLOW_COLOR "Detected output on %d str %d idx\n" DEFAULT_COLOR, 
        start_token_p->position.str, start_token_p->position.symbol);

    return createLangOpNode(OUTPUT_CODE, expr, NULL);
}

node_t* getExpression(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* left_part = getMulDiv(str, token_p_p);

    if(left_part == NULL || (*token_p_p) == NULL){

        return left_part;
    }

    node_t* right_part = NULL;

    types_of_node node_type = (*token_p_p)->node_p->full_value.node_type;
    node_value_t  value     = (*token_p_p)->node_p->full_value.value    ;

    while(node_type == MATH_OP_NODE && (value.math_op_code == OP_ADD || value.math_op_code == OP_SUB)){

        printf(YELLOW_COLOR "Detect AddSub in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        (*token_p_p) = (*token_p_p)->next_token_p;
        RET_NULL_IF_END

        right_part = getMulDiv(str, token_p_p);

        if(value.math_op_code == OP_ADD){

            left_part  = createMathOpNode(OP_ADD, left_part, right_part);

        }else{
            
            left_part  = createMathOpNode(OP_SUB, left_part, right_part);
        }

        if(*token_p_p == NULL){

            return left_part;
        }
        
        node_type = (*token_p_p)->node_p->full_value.node_type;
        value     = (*token_p_p)->node_p->full_value.value    ;
    }

    return left_part;
}

node_t* getMulDiv(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* left_part  = getParenthesis(str, token_p_p);

    if(left_part == NULL || (*token_p_p) == NULL){

        return left_part;
    }

    node_t* right_part = NULL;

    types_of_node node_type = (*token_p_p)->node_p->full_value.node_type;
    node_value_t  value     = (*token_p_p)->node_p->full_value.value    ;

    printf("Try to detect MulDiv in %d str %d symbol\n", (*token_p_p)->position.str, (*token_p_p)->position.symbol);

    while(node_type == MATH_OP_NODE && (value.math_op_code == OP_MUL || value.math_op_code == OP_DIV)){

        printf(YELLOW_COLOR "Detected MulDiv on %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        (*token_p_p) = (*token_p_p)->next_token_p;
        RET_NULL_IF_END

        right_part = getParenthesis(str, token_p_p);

        if(value.math_op_code == OP_MUL){
            
            left_part = createMathOpNode(OP_MUL, left_part, right_part);

        }else{

            left_part = createMathOpNode(OP_DIV, left_part, right_part);
        }

        if(*token_p_p == NULL){

            return left_part;
        }

        node_type = (*token_p_p)->node_p->full_value.node_type;
        value     = (*token_p_p)->node_p->full_value.value    ;
    }

    return left_part;
}

node_t* getParenthesis(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* val  = NULL;

    types_of_node node_type = (*token_p_p)->node_p->full_value.node_type;
    node_value_t  value     = (*token_p_p)->node_p->full_value.value    ;

    if(node_type == LANG_OP_NODE && value.lang_op_code == L_P_ROUND_CODE){

        printf(YELLOW_COLOR "Detected ( in %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        (*token_p_p) = (*token_p_p)->next_token_p;

        printf("Try to detect after ( in %d str %d idx\n", (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        val = getExpression(str, token_p_p);

        printf("Try to detect ) in %d str %d idx\n", (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        node_type = (*token_p_p)->node_p->full_value.node_type;
        value     = (*token_p_p)->node_p->full_value.value    ;

        if(node_type == LANG_OP_NODE && value.lang_op_code == R_P_ROUND_CODE){

            printf(YELLOW_COLOR "Detected ) on %d str %d idx\n" DEFAULT_COLOR, 
                (*token_p_p)->position.str, (*token_p_p)->position.symbol);
            (*token_p_p) = (*token_p_p)->next_token_p;

        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected ')' in %d str %d symbol\n" DEFAULT_COLOR, 
                (*token_p_p)->position.str, (*token_p_p)->position.symbol);
            printSyntaxError(str, (*token_p_p)->position);

            return NULL;
        }

    }else{

        val = getNumberOrVarOrIn(str, token_p_p);
    }
    
    return val;
}

node_t* getNumberOrVarOrIn(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* val = NULL;

    if((val = getNumber(str, token_p_p)) != NULL){

        return val;
    }

    if((val = getVar(str, token_p_p)) != NULL){

        return val;
    }

    if((val = getInput(str, token_p_p)) != NULL){

        return val;
    }

    printf(RED_COLOR "SYNTAX ERROR: expected number or var in %d str %d idx\n" DEFAULT_COLOR, 
        (*token_p_p)->position.str, (*token_p_p)->position.symbol);
    printSyntaxError(str, (*token_p_p)->position);

    return NULL;
}

node_t* getNumber(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    types_of_node node_type = (*token_p_p)->node_p->full_value.node_type;

    if(node_type == CONST_NODE){

        printf(YELLOW_COLOR "Detected const on %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        node_t* new_node = (*token_p_p)->node_p;
        (*token_p_p) = (*token_p_p)->next_token_p;
        return new_node;
    }

    return NULL;
}

node_t* getVar(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    types_of_node node_type = (*token_p_p)->node_p->full_value.node_type;

    if(node_type == VARIABLE_NODE){

        printf(YELLOW_COLOR "Detected var on %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        node_t* new_node = (*token_p_p)->node_p;
        (*token_p_p) = (*token_p_p)->next_token_p;
        return new_node;
    }

    return NULL;
}

node_t* getInput(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_full_value_t full_value = (*token_p_p)->node_p->full_value;

    if((full_value.node_type == LANG_OP_NODE) && (full_value.value.lang_op_code = INPUT_CODE)){

        printf(YELLOW_COLOR "Detected input on %d str %d idx\n" DEFAULT_COLOR, 
            (*token_p_p)->position.str, (*token_p_p)->position.symbol);
        node_t* new_node = (*token_p_p)->node_p;
        (*token_p_p) = (*token_p_p)->next_token_p;
        return new_node;
    }

    return NULL;
}


node_t* checkOnEOL(const char* const str, const token_t* * token_p_p, node_t* val){

    assert(str);
    assert(token_p_p);

    
    node_full_value_t full_value = (*token_p_p)->node_p->full_value;

    if(! (full_value.node_type == LANG_OP_NODE && full_value.value.lang_op_code == EOL_CODE)){

        printf(RED_COLOR "SYNTAX ERROR: expected end of command %s in %d str %d symbol\n" DEFAULT_COLOR, 
            LANG_OPS[EOL_CODE], (*token_p_p)->position.str, (*token_p_p)->position.symbol);

        printSyntaxError(str, (*token_p_p)->position);

        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    return val;
}

void printSyntaxError(const char* const str, position_t position){

    assert(str);
    
    int idx = 0;
    int num_of_str = 1;

    // printf("%d\n%s", position.str, str);

    while(str[idx] != '\0' && num_of_str < position.str){

        if(str[idx] == '\n'){

            num_of_str++;
            idx ++;

            // printf("<%s>, %d, %d\n", str + idx, idx, num_of_str);

        }else{

            idx++;
        }
    }

    putchar('\n');

    // printf("%d, %s\n", idx, str + idx);

    while(str[idx] != '\r' && str[idx] != '\0'){

        printf("%c",(str[idx]));
        idx++;
    }

    putchar('\n');

    for(int i = 0; i < position.symbol - 1; i++){

        putchar('_');
    }

    printf(RED_COLOR "^\n\n" DEFAULT_COLOR);
}