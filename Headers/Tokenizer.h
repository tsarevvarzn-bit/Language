#ifndef PARSER_H
#define PARSER_H

const int MAX_LEN_OF_VAR_NAME = 100;

#include "Common.h"
#include ".\Tree\NodeType.h"
#include ".\Tree\TreeOperations.h"
#include "Operations.h"

struct token_t{
    
    node_t*  node_p      ;
    int      token_idx   ;
    token_t* next_token_p;
};

token_t* createToken        (node_t* node_p, int idx);
token_t* splitOnTokens      (const char* txt);
void skipCommentsAndSpaces  (const char* const txt, int* const idx_p);
void skipSpaces             (const char* const txt, int* const idx_p);
void skipComment            (const char* const txt, int* const idx_p);
token_t* tryToParseLangOp   (const char* const txt, int* const idx_p);
token_t* tryToParseMathOp   (const char* const txt, int* const idx_p);
token_t* tryToParseVar      (const char* const txt, int* const idx_p);

void printSyntaxError       (const char* const str, const int* const counter_p);

#endif