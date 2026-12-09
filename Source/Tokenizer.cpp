#include "..\Headers\Tokenizer.h"

token_t* splitOnTokens(const char* txt){

    int idx = 0;

    while(txt[idx] != '\0'){
        
        skipCommentsAndSpaces(txt, &idx);

        if(txt[idx] == '('){

            createToken(LEFT_P);
            idx++;
            continue;
        }
        
        if(txt[idx] == ')'){

            createToken(RIGHT_P);
            idx++;
            continue;
        }
        
        if(tryToParseOperation(txt, &idx))
            continue;
        
        if(tryToParseVar(txt, %idx))
            continue;   
    }
}

void skipCommentsAndSpaces(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    int idx_prev = *idx_p;

    do
    {
        skipSpaces(txt, idx_p);
        skipComment(txt, idx_p);

    } while (idx_prev != *idx_p);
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
            printSyntaxError(txt, idx_p);
            return;
        }
    }
}

bool tryToParseOperation(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    for(int i; i < sizeof(OPERATIONS) / sizeof(OPERATIONS[0]); i++){

        if(strncmp(txt + (*idx_p), OPERATIONS[i].txt_form, MAX_LEN_OF_OP_NAME) == 0){

                create;
                *(idx_p) += strnlen(OPERATIONS[i].txt_form, MAX_LEN_OF_OP_NAME);
                return 
        }
    }
}