#include "..\Headers\Parser.h"

#define RET_NULL_IF_END                                                             \
    if(*token_p_p == NULL){                                                         \
            printf(YELLOW_COLOR "End of parsing by end of list\n" DEFAULT_COLOR);   \
            return NULL;                                                            \
    }

node_t* getG(const char* const str, const token_t* token_p){

    assert(str);
    assert(token_p);

    node_t* left_p  = getCommand(str, &token_p);
    node_t* right_p = NULL;

    // if(left_p == NULL){

    //     deleteTree(left_p);
    //     return NULL;
    // }

    // while(token_p != NULL){

    //     right_p = getCommand(str, &token_p);

    //     left_p  = createLangOpNode(OP_CONNECT_CODE, left_p, right_p);

    //     if(right_p == NULL){

    //         deleteTree(left_p);
    //         return NULL;
    //     }
    // }

    assert(left_p);
    return left_p;
}

node_t* getCommands(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* left_p  = getCommand(str, token_p_p);
    node_t* right_p = NULL;

    do{

        right_p = getCommand(str, token_p_p);

        left_p = createLangOpNode(OP_CONNECT_CODE, left_p, right_p);

    }while(right_p != NULL);

    return left_p;

}

node_t* getCommand(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    node_t* val = getInit(str, token_p_p);
    
    if(val != NULL){
        
        node_full_value_t full_value = (*token_p_p)->node_p->full_value;
        if(full_value.node_type == LANG_OP_NODE && full_value.value.lang_op_code == EOL_CODE){

            (*token_p_p) = (*token_p_p)->next_token_p;
            
        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected end of line <%s> in %d idx\n" DEFAULT_COLOR, LANG_OPS[EOL_CODE], (*token_p_p)->token_idx);
            printSyntaxError(str, (*token_p_p)->token_idx);

            return NULL;
        }

    }else{

        val = getIf(str, token_p_p);
    }

    if(val == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected end of line <%s> in %d idx\n" DEFAULT_COLOR, LANG_OPS[EOL_CODE], (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
    }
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

        printf(RED_COLOR "SYNTAX ERROR: expected name of new var in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    if(! ((*token_p_p) != NULL &&
          (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
          (*token_p_p)->node_p->full_value.value.lang_op_code == EQUAL_CODE)){

        printf(RED_COLOR "SYNTAX ERROR: expected name of new var in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* expr = NULL;
    if(! (expr = getExpression(str, token_p_p))){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - the value of new variable in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    return createLangOpNode(OP_CONNECT_CODE, var, expr);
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

        printf(RED_COLOR "SYNTAX ERROR: expected '(' in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* expr = getExpression(str, token_p_p);

    if(expr == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected expression - if(...) in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == L_P_ROUND_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '(' in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == L_P_CURLY_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '{' - begin of code after if in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    node_t* inside_code = getCommands(str, token_p_p);

    if(inside_code == NULL){

        printf(RED_COLOR "SYNTAX ERROR: expected commands inside of if(){...} in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    if(! (*token_p_p) != NULL                                                &&
         (*token_p_p)->node_p->full_value.node_type          == LANG_OP_NODE && 
         (*token_p_p)->node_p->full_value.value.lang_op_code == R_P_CURLY_CODE){

        printf(RED_COLOR "SYNTAX ERROR: expected '}' after code of if in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        printSyntaxError(str, (*token_p_p)->token_idx);
        *token_p_p = start_token_p;
        return NULL;
    }

    (*token_p_p) = (*token_p_p)->next_token_p;

    return createLangOpNode(IF_CODE, expr, inside_code);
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

        printf(YELLOW_COLOR "Detect AddSub in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);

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

    printf("Try to detect MulDiv in %d idx\n", (*token_p_p)->token_idx);

    while(node_type == MATH_OP_NODE && (value.math_op_code == OP_MUL || value.math_op_code == OP_DIV)){

        printf(YELLOW_COLOR "Detected muldiv on idx: %d\n" DEFAULT_COLOR, (*token_p_p)->token_idx);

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

        printf(YELLOW_COLOR "Detected ( in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);

        (*token_p_p) = (*token_p_p)->next_token_p;

        printf("Try to detect after ( in %d idx\n", (*token_p_p)->token_idx);

        val = getExpression(str, token_p_p);

        printf("Try to detect ) in %d idx\n", (*token_p_p)->token_idx);

        node_type = (*token_p_p)->node_p->full_value.node_type;
        value     = (*token_p_p)->node_p->full_value.value    ;

        if(node_type == LANG_OP_NODE && value.lang_op_code == R_P_ROUND_CODE){

            printf(YELLOW_COLOR "Detected ) on idx: %d\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
            (*token_p_p) = (*token_p_p)->next_token_p;

        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected ')' in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
            printSyntaxError(str, (*token_p_p)->token_idx);

            deleteTree(val);
            return NULL;
        }

    }else{

        val = getNumberOrVar(str, token_p_p);
    }
    
    return val;
}

node_t* getNumberOrVar(const char* const str, const token_t* * token_p_p){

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

    printf(RED_COLOR "SYNTAX ERROR: expected number or var in %d idx\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
    printSyntaxError(str, (*token_p_p)->token_idx);

    return NULL;
}

node_t* getNumber(const char* const str, const token_t* * token_p_p){

    assert(str);
    assert(token_p_p);
    RET_NULL_IF_END

    types_of_node node_type = (*token_p_p)->node_p->full_value.node_type;

    if(node_type == CONST_NODE){

        printf(YELLOW_COLOR "Detected const on idx: %d\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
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

        printf(YELLOW_COLOR "Detected var on idx: %d\n" DEFAULT_COLOR, (*token_p_p)->token_idx);
        node_t* new_node = (*token_p_p)->node_p;
        (*token_p_p) = (*token_p_p)->next_token_p;
        return new_node;
    }

    return NULL;
}

void printSyntaxError(const char* const str, const int idx){

    assert(str);

    printf("\n%s\n", str);

    for(int i = 0; i < idx; i++){

        putchar('_');
    }

    printf(RED_COLOR "^\n\n" DEFAULT_COLOR);
}