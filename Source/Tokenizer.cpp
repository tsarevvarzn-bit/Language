#include "..\Headers\Tokenizer.h"

token_t* createToken(node_t* node_p, int idx){

    token_t* token_p = (token_t*) calloc(sizeof(token_t), 1);

    if(token_p == NULL){

        printError("ERROR: can't allocate memory to create new token\n");
        return NULL;
    }

    token_p->node_p       = node_p;
    token_p->token_idx    = idx   ;
    token_p->next_token_p = NULL  ;

    return token_p;
}

token_t* splitOnTokens(const char* const txt){

    int idx = 0;

    token_t* zero_token_p = createToken(NULL, -1);
    token_t* last_token_p = zero_token_p;

    while(true){
        
        skipCommentsAndSpaces(txt, &idx);

        ON_DEBUG_CONSOLE(printf("Tokenization idx: %d, now str: <%s>\n", idx, txt + idx);)

        if(      (last_token_p->next_token_p = tryToParseParentheses(txt, &idx)) != NULL){
            ON_DEBUG_CONSOLE(printf("Parse parentheses in %d idx\n", idx);)
            
        }else if((last_token_p->next_token_p = tryToParseLangOp     (txt, &idx)) != NULL){
            ON_DEBUG_CONSOLE(printf("Parse lang operator in %d idx\n", idx);)

        }else if((last_token_p->next_token_p = tryToParseMathOp     (txt, &idx)) != NULL){
            ON_DEBUG_CONSOLE(printf("Parse math operator in %d idx\n", idx);)

        }else if((last_token_p->next_token_p = tryToParseNum        (txt, &idx)) != NULL){
            ON_DEBUG_CONSOLE(printf("Parse number in %d idx\n", idx);)

        }else if((last_token_p->next_token_p = tryToParseVar        (txt, &idx)) != NULL){
            ON_DEBUG_CONSOLE(printf("Parse variable in %d idx\n", idx);)

        }else if(txt[idx] == '\0'){
            ON_DEBUG_CONSOLE(printf("Parse end of file in %d idx, end of parsing\n", idx);)
            assert(zero_token_p->next_token_p);
            return zero_token_p->next_token_p; //TODO Фришить нулевой токен

        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected end of file in %d idx\n" DEFAULT_COLOR, idx);
            printSyntaxError(txt, idx);
            //TODO фришить список
            return NULL;
        }

        last_token_p = last_token_p->next_token_p;  
    }    
}

void skipCommentsAndSpaces(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    int idx_prev = (*idx_p);

    do
    {   
        idx_prev = (*idx_p);

        skipSpaces(txt, idx_p);
        skipComment(txt, idx_p);

    } while (idx_prev != (*idx_p));
}

void skipSpaces(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    while(txt[*idx_p] != '\0' && isspace(txt[*idx_p])){

        (*idx_p)++;
    }
}

void skipComment(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    if(txt[*idx_p] == '/' && txt[(*idx_p) + 1] == '/'){
        
        (*idx_p) += 2;

        while(txt[*idx_p] != '\n' && txt[*idx_p] != '\0'){

            (*idx_p)++;
        }
    }

    if(txt[*idx_p] == '/' && txt[(*idx_p) + 1] == '*'){
        
        (*idx_p) += 2;
        
        while(! ((txt[*idx_p] == '*' && txt[(*idx_p) + 1] == '/') || txt[*idx_p] == '\0')){

            (*idx_p)++;
        }

        if(txt[*idx_p] == '\0'){

            printf(RED_COLOR "SYNTAX ERROR: expected */ in %d idx\n" DEFAULT_COLOR, *idx_p);
            printSyntaxError(txt, *idx_p);
            return;
        }
    }
}

token_t* tryToParseParentheses(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    if(txt[*idx_p] == '('){

        (*idx_p)++;
        node_t* new_node_p = createLangOpNode(L_P_ROUND_CODE, NULL, NULL);
        return createToken(new_node_p, *idx_p);
    }
    
    if(txt[*idx_p] == ')'){

        (*idx_p)++;
        node_t* new_node_p = createLangOpNode(R_P_ROUND_CODE, NULL, NULL);
        return createToken(new_node_p, *idx_p);
    }

    return NULL;
}

token_t* tryToParseLangOp(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    token_t* new_token_p = NULL;
    node_t*  new_node_p  = NULL;

    for(int i = 0; i < (int) (sizeof(LANG_OPS) / sizeof(LANG_OPS[0])); i++){

        // printf("Comare <%s> with %s in %llu symbols", txt + (*idx_p), LANG_OPS[i], 
        // strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME));

        if(strncmp(txt + (*idx_p), LANG_OPS[i], strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME)) == 0){

                new_node_p  = createLangOpNode((lang_op_codes)i, NULL, NULL);
                new_token_p = createToken(new_node_p, *idx_p);
                (*idx_p) += (int) strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME);
                break;
        }
    }

    return new_token_p;
}

token_t* tryToParseMathOp(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    token_t* new_token_p = NULL;
    node_t*  new_node_p  = NULL;

    for(int i = 0; i < (int) (sizeof(MATH_OPS) / sizeof(MATH_OPS[0])); i++){

        if(strncmp(txt + (*idx_p), MATH_OPS[i].txt_form, strnlen(MATH_OPS[i].txt_form, MAX_LEN_OF_OP_NAME)) == 0){

                new_node_p  = createMathOpNode((math_op_codes) i, NULL, NULL);
                new_token_p = createToken(new_node_p, *idx_p);
                (*idx_p) += (int) strnlen(MATH_OPS[i].txt_form, MAX_LEN_OF_OP_NAME);
        }
    }

    return new_token_p;
}

token_t* tryToParseVar(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    int start_idx = *idx_p;

    char name_of_var[MAX_LEN_OF_VAR_NAME + 1] = "";

    if(! isalpha(txt[*idx_p])){

        return NULL;
    }

    int i = 0;

    while(isalpha(txt[*idx_p]) || isdigit(txt[*idx_p]) || txt[*idx_p] == '_'){

        if(i >= MAX_LEN_OF_VAR_NAME){

            printf(RED_COLOR "SYNTAX ERROR: too long name of var (max %d symbols) in %d idx\n" DEFAULT_COLOR, MAX_LEN_OF_VAR_NAME, *idx_p);
            printSyntaxError(txt, *idx_p);
            return NULL;
        }

        name_of_var[i] = txt[*idx_p];
        
        i++;
        (*idx_p)++;
    }

    name_of_var[i] = '\0';

    node_t* new_node_p = createVarNode(name_of_var, NULL, NULL);

    return createToken(new_node_p, start_idx);
}

token_t* tryToParseNum(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    bool   isAfterDot = 0;
    double num_value  = 0;

    if(sscanf(txt + (*idx_p), "%lg", &num_value) == 1){

        node_t*  new_node    = createConstNode(num_value, NULL, NULL);
        token_t* new_token_p = createToken    (new_node, *idx_p);

        while(isdigit(txt[*idx_p]) || (txt[*idx_p] == '.' && (! isAfterDot))){
            
            if(txt[*idx_p] == '.'){

                isAfterDot = true;
            }

            (*idx_p)++;
        }

        ON_DEBUG_CONSOLE(printf("Parse num: %lg, end in %d idx\n", num_value, *idx_p);)

        return new_token_p;
    }

    return NULL;
}

// token_t* tryToParseEndOfFile  (const char* const txt, int* const idx_p){

//     token_t* new_token_p = NULL;

//     if(txt[*idx_p] == '$'){

//         node_t* new_node_p = createLangOpNode(DOLLAR, NULL, NULL);
//         new_token_p = createToken(new_node_p, *idx_p);
//     }
    
//     return new_token_p;
// }