#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "..\Common\Common.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeOperations.h"
#include "..\Common\Operations.h"

const int MAX_NUM_OF_TOKENS = 100;

struct tokenization_context_t{

    const char* const txt         ;
    int               txt_idx     ;
    node_t*           tokens_array;
    int               token_idx   ;
    position_t        position    ; 
};

struct tokens_array_t{
    
    node_t* first_token_p;
    int     num_of_tokens;
};


tokens_array_t splitOnTokens    (const char* const txt);
void skipCommentsAndSpaces      (tokenization_context_t* const tok_context_p);
void skipShortComment           (tokenization_context_t* const tok_context_p);
void skipLongComment            (tokenization_context_t* const tok_context_p);
void skipSpaces                 (tokenization_context_t* const tok_context_p);
void skipComment                (tokenization_context_t* const tok_context_p);
bool tryToParseLangOp           (tokenization_context_t* const tok_context_p);
bool tryToParseMathOp           (tokenization_context_t* const tok_context_p);
bool tryToParseVar              (tokenization_context_t* const tok_context_p);
bool tryToParseNum              (tokenization_context_t* const tok_context_p);

void printSyntaxError           (const char* const txt, const position_t position);

#endif