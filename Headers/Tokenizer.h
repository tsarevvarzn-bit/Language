#ifndef TOKENIZER_H
#define TOKENIZER_H

const int MAX_LEN_OF_VAR_NAME = 100;

#include "Common.h"
#include ".\Tree\NodeType.h"
#include ".\Tree\TreeOperations.h"
#include "Operations.h"
#include ".\Tree\Simplifier.h"

token_t* createToken            (node_t* node_p, int idx);
token_t* splitOnTokens          (const char* const txt);
void skipCommentsAndSpaces      (const char* const txt, int* const idx_p);
void skipSpaces                 (const char* const txt, int* const idx_p);
void skipComment                (const char* const txt, int* const idx_p);
token_t* tryToParseParentheses  (const char* const txt, int* const idx_p);
token_t* tryToParseLangOp       (const char* const txt, int* const idx_p);
token_t* tryToParseMathOp       (const char* const txt, int* const idx_p);
token_t* tryToParseVar          (const char* const txt, int* const idx_p);
token_t* tryToParseNum          (const char* const txt, int* const idx_p);
// token_t* tryToParseEndOfFile    (const char* const txt, int* const idx_p);

void printSyntaxError           (const char* const str, const int idx);

#endif