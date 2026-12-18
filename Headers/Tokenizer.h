#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "Common.h"
#include ".\Tree\NodeType.h"
#include ".\Tree\TreeOperations.h"
#include "Operations.h"
#include ".\Tree\Simplifier.h"

const int MAX_NUM_OF_TOKENS = 100;

struct tokenization_context_t{

    const char* const txt         ;
    int               txt_idx     ;
    node_t*           tokens_array;
    int               token_idx   ;
    position_t        position    ; 
};

// node_t* createToken            (node_t* node_p, position_t position);
tokens_array_t splitOnTokens           (const char* const txt);
void skipCommentsAndSpaces      (tokenization_context_t* const tok_context_p);
void skipSpaces                 (tokenization_context_t* const tok_context_p);
void skipComment                (tokenization_context_t* const tok_context_p);
bool tryToParseLangOp           (tokenization_context_t* const tok_context_p);
bool tryToParseMathOp           (tokenization_context_t* const tok_context_p);
bool tryToParseVar              (tokenization_context_t* const tok_context_p);
bool tryToParseNum              (tokenization_context_t* const tok_context_p);

void printSyntaxError           (const char* const txt, const position_t position);

#endif