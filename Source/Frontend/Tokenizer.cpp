#include "..\..\Headers\Frontend\Tokenizer.h"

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

    while(TOK_IDX < MAX_NUM_OF_TOKENS){
        
        skipCommentsAndSpaces(tok_context_p);

        ON_DEBUG_CONSOLE(printf("Tokenization str: %d, idx: %d now txt: \n<%s>\n", POS.str, POS.symbol, TXT + TXT_IDX);)

        if      (tryToParseOperator   (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Tokenization operator in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(tryToParseNum        (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Tokenization number in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(tryToParseVarFunc       (tok_context_p) == RET_CORRECT){
            ON_DEBUG_CONSOLE(printf("Tokenization var of function in %d str %d symbol\n", POS.str, POS.symbol);)

        }else if(TXT[TXT_IDX] == '\0'){
            ON_DEBUG_CONSOLE(printf(YELLOW_COLOR "Tokenization end of file in %d str, %d symbol, end of tokenization\n" DEFAULT_COLOR, 
                POS.str, POS.symbol);)
            tokens_array_t tok_array = {.first_token_p = TOK_ARRAY, .num_of_tokens = TOK_IDX};
            return tok_array;

        }else{

            printf(RED_COLOR "SYNTAX ERROR: can't create correct token in %d str in %d symbol\n" DEFAULT_COLOR, POS.str, POS.symbol);
            printSyntaxError(TXT, POS);
            free(tokens_array);
            tokens_array_t tok_array = {.first_token_p = NULL, .num_of_tokens = 0};
            return tok_array;
        }

        TOK_IDX++; 
    }    

    printf(RED_COLOR "ERROR: too many tokens, max num of tokens: %d" DEFAULT_COLOR, MAX_NUM_OF_TOKENS);

    tokens_array_t tok_array = {.first_token_p = NULL, .num_of_tokens = 0};
    return tok_array;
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

    skipShortComment(tok_context_p);
    skipLongComment (tok_context_p);
}

void skipShortComment(tokenization_context_t* const tok_context_p){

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
}

void skipLongComment(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    printf("Try to detect comment\n");

    if(TXT[TXT_IDX] == '/' && TXT[TXT_IDX + 1] == '*'){
        
        printf("Start processing long comment in %d %d pos\n", POS.str, POS.symbol);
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

        TXT_IDX += 2;
        POS.symbol +=2;

        printf("End processing long comment in %d %d pos\n", POS.str, POS.symbol);

        if(TXT[TXT_IDX] == '\0'){

            printf(RED_COLOR "SYNTAX ERROR: expected */ in %d str %d symbol\n" DEFAULT_COLOR, POS.str, POS.symbol);
            printSyntaxError(TXT, POS);
            return;
        }
    }
}

bool tryToParseOperator(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    for(int i = 0; i < (int) (sizeof(OPERATORS) / sizeof(OPERATORS[0])); i++){

        if(OPERATORS[i].is_need_to_parse && (strncmp(TXT + TXT_IDX, OPERATORS[i].txt_form, OPERATORS[i].len - 1) == 0)){

                node_value_union_t value = {.operator_code = (operator_codes) OPERATORS[i].code};
                TOK_ARRAY[TOK_IDX].full_value = {.node_type = OPERATOR_NODE, .value = value};
                TOK_ARRAY[TOK_IDX].position   = POS;  
                NODE_INIT

                TXT_IDX    += (OPERATORS[i].len - 1);
                POS.symbol += (OPERATORS[i].len - 1);

                printf(YELLOW_COLOR "Parse %s, len: %d \n" DEFAULT_COLOR, OPERATORS[i].txt_form, OPERATORS[i].len);
                
                return true;
        }
    }

    return false;
}

bool tryToParseVarFunc(tokenization_context_t* const tok_context_p){

    assert(tok_context_p);

    position_t start_pos = POS;

    char name[MAX_LEN_OF_VAR_NAME + 1] = "";

    if(! isalpha(TXT[TXT_IDX])){

        return NULL;
    }

    int i = 0;

    while(isalpha(TXT[TXT_IDX]) || isdigit(TXT[TXT_IDX]) || TXT[TXT_IDX] == '_'){

        if(i >= MAX_LEN_OF_VAR_NAME){

            printf(RED_COLOR "SYNTAX ERROR: too long name of var or function (max %d symbols) in %d idx\n" DEFAULT_COLOR, MAX_LEN_OF_VAR_NAME, TXT_IDX);
            printSyntaxError(TXT, POS);

            return NULL;
        }

        name[i] = TXT[TXT_IDX];
        
        i++;
        TXT_IDX++;
        POS.symbol++;
    }

    name[i] = '\0';

    node_value_union_t value = {.name = NULL};
    strncpy(value.name, name, MAX_LEN_OF_VAR_NAME);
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

        node_value_union_t value      = {.const_value = num_value};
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

    while(str[idx] != '\0' && num_of_str < position.str){

        if(str[idx] == '\n'){

            num_of_str++;
            idx ++;

        }else{

            idx++;
        }
    }

    putchar('\n');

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