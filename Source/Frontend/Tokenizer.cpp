#include "..\..\Headers\Frontend\Tokenizer.h"

// node_t* createToken(node_t* node_p, position_t position){

//     node_t* token_p = (node_t*) calloc(sizeof(node_t), 1);

//     if(token_p == NULL){

//         printError("ERROR: can't allocate memory to create new token\n");
//         return NULL;
//     }

//     token_p->node_p        = node_p  ;
//     token_p->position      = position;
//     token_p->next_token_p  = NULL    ;

//     return token_p;
// }

//Таблица имен на этапе парсера

#define TXT       (tok_context_p->txt)
#define TXT_IDX   (tok_context_p->txt_idx)
#define TOK_ARRAY (tok_context_p->tokens_array)
#define TOK_IDX   (tok_context_p->token_idx)
#define POS       (tok_context_p->position)

#define NODE_INIT                           \
                                            \
    TOK_ARRAY[TOK_IDX].left_p   = NULL;     \
    TOK_ARRAY[TOK_IDX].right_p  = NULL;     \
    TOK_ARRAY[TOK_IDX].parent_p = NULL;


tokens_array_t splitOnTokens(const char* const txt){

    assert(txt);

    node_t* tokens_array = (node_t*) calloc(sizeof(node_t), MAX_NUM_OF_TOKENS);

    if(tokens_array == NULL){

        printf(RED_COLOR "ERROR: can't allocate memory for tokens array\n" DEFAULT_COLOR);
    }

    tokenization_context_t tok_context = {

        .txt = txt,
        .txt_idx = 0,
        .tokens_array = tokens_array,
        .token_idx  = 0,
        .position = {.str = 1, .symbol = 1}
    };

    tokenization_context_t* tok_context_p = &tok_context;

    while(true){
        
        skipCommentsAndSpaces(tok_context_p);

        ON_DEBUG_CONSOLE(printf("Tokenization str: %d, idx: %d now txt: <%s>\n", POS.str, POS.symbol, TXT + TXT_IDX);)

        if      (tryToParseLangOp     (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Parse lang operator in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(tryToParseMathOp     (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Parse math operator in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(tryToParseNum        (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Parse number in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(tryToParseVar        (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Parse variable in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(TXT[TXT_IDX] == '\0'){
            ON_DEBUG_CONSOLE(printf("Parse end of file in %d str, %d symbol, end of parsing\n", POS.str, POS.symbol);)
            tokens_array_t tok_array = {.first_token_p = TOK_ARRAY, .num_of_tokens = TOK_IDX};
            return tok_array;

        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected end of file in %d str in %d symbol\n" DEFAULT_COLOR, POS.str, POS.symbol);
            printSyntaxError(TXT, POS);
            free(tokens_array);
            tokens_array_t tok_array = {.first_token_p = NULL, .num_of_tokens = 0};
            return tok_array;
        }

        TOK_IDX++; 
    }    
}

void skipCommentsAndSpaces(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    int txt_idx_prev = TXT_IDX;

    do
    {   
        txt_idx_prev = TXT_IDX;

        skipSpaces (tok_context_p);
        skipComment(tok_context_p);

    } while (txt_idx_prev != TXT_IDX);
}

void skipSpaces(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    while(TXT[TXT_IDX] != '\0' && isspace(TXT[TXT_IDX])){

        if(TXT[TXT_IDX] == '\n'){

            POS.str++;
            POS.symbol = 1;

        }else{

            POS.symbol++;
        }

        TXT_IDX++;
    }
}

void skipComment(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    if(TXT[TXT_IDX] == '/' && TXT[TXT_IDX + 1] == '/'){
        
        TXT_IDX += 2;
        POS.symbol +=2;

        while(TXT[TXT_IDX] != '\n' && TXT[TXT_IDX] != '\0'){

            TXT_IDX++;
            POS.symbol++;
        }
        
        TXT_IDX++;
        POS.str++;
        POS.symbol = 1;
    }

    if(TXT[TXT_IDX] == '/' && TXT[TXT_IDX + 1] == '*'){
        
        TXT_IDX += 2;
        POS.symbol +=2;
        
        while(! ((TXT[TXT_IDX] == '*' && TXT[TXT_IDX + 1] == '/') || TXT[TXT_IDX] == '\0')){

            TXT_IDX++;
            POS.symbol++;

            if(TXT[TXT_IDX] == '\n'){

                POS.str++;
                POS.symbol = 1;
            }
        }

        if(TXT[TXT_IDX] == '\0'){

            printf(RED_COLOR "SYNTAX ERROR: expected */ in %d str %d symbol\n" DEFAULT_COLOR, POS.str, POS.symbol);
            printSyntaxError(TXT, POS);
            return;
        }
    }
}

bool tryToParseLangOp(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    for(int i = 0; i < (int) (sizeof(LANG_OPS) / sizeof(LANG_OPS[0])); i++){

        if(strncmp(TXT + (TXT_IDX), LANG_OPS[i], strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME)) == 0){

                node_value_union_t value = {.lang_op_code = (lang_op_codes) i};
                TOK_ARRAY[TOK_IDX].full_value = {.node_type = LANG_OP_NODE, .value = value};
                TOK_ARRAY[TOK_IDX].position   = POS;    
                NODE_INIT

                TXT_IDX += (int) strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME);
                POS.symbol += (int) strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME);
                
                return true;
        }
    }

    return false;
}

bool tryToParseMathOp(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    for(int i = 0; i < (int) (sizeof(MATH_OPS) / sizeof(MATH_OPS[0])); i++){

        if(strncmp(TXT + TXT_IDX, MATH_OPS[i].txt_form, strnlen(MATH_OPS[i].txt_form, MAX_LEN_OF_OP_NAME)) == 0){

                node_value_union_t value = {.math_op_code = (math_op_codes) i};
                TOK_ARRAY[TOK_IDX].full_value = {.node_type = MATH_OP_NODE, .value = value};
                TOK_ARRAY[TOK_IDX].position   = POS;  
                NODE_INIT

                TXT_IDX += (int) strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME);
                POS.symbol += (int) strnlen(LANG_OPS[i], MAX_LEN_OF_OP_NAME);
                
                return true;
        }
    }

    return false;
}

bool tryToParseVar(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    position_t start_pos = POS;

    char name_of_var[MAX_LEN_OF_VAR_NAME + 1] = "";

    if(! isalpha(TXT[TXT_IDX])){

        return NULL;
    }

    int i = 0;

    while(isalpha(TXT[TXT_IDX]) || isdigit(TXT[TXT_IDX]) || TXT[TXT_IDX] == '_'){

        if(i >= MAX_LEN_OF_VAR_NAME){

            printf(RED_COLOR "SYNTAX ERROR: too long name of var (max %d symbols) in %d idx\n" DEFAULT_COLOR, MAX_LEN_OF_VAR_NAME, TXT_IDX);
            printSyntaxError(TXT, POS);

            return NULL;
        }

        name_of_var[i] = TXT[TXT_IDX];
        
        i++;
        TXT_IDX++;
        POS.symbol++;
    }

    name_of_var[i] = '\0';

    node_value_union_t value = {.var_name = strdup(name_of_var)}; //TODO strdup??
    TOK_ARRAY[TOK_IDX].full_value = {.node_type = VARIABLE_NODE, .value = value};
    TOK_ARRAY[TOK_IDX].position   = start_pos;  
    NODE_INIT

    return true;
}

bool tryToParseNum(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    bool   isAfterDot = 0;
    double num_value  = 0;

    if(sscanf(TXT + TXT_IDX, "%lg", &num_value) == 1){

        node_value_union_t value = {.const_value = num_value}; //TODO strdup??
        TOK_ARRAY[TOK_IDX].full_value = {.node_type = CONST_NODE, .value = value};
        TOK_ARRAY[TOK_IDX].position   = POS; 
        NODE_INIT

        while(isdigit(TXT[TXT_IDX]) || (TXT[TXT_IDX] == '.' && (! isAfterDot))){
            
            if(TXT[TXT_IDX] == '.'){

                isAfterDot = true;
            }

            TXT_IDX++;
            POS.symbol++;
        }

        ON_DEBUG_CONSOLE(printf("Parse num: %lg, end in %d idx\n", num_value, TXT_IDX);)

        return true;
    }

    return false;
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

#undef TXT
#undef TXT_IDX
#undef TOK_ARRAY
#undef TOK_IDX
#undef POS