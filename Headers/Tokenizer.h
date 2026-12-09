#ifndef PARSER_H
#define PARSER_H

const int MAX_LEN_OF_VAR_NAME = 100;

#include "Common.h"
#include ".\Tree\NodeType.h"
#include ".\Tree\TreeOperations.h"
#include "Operations.h"

// node_t* getG            (const char* const str, int* const counter_p);
// node_t* getExpression   (const char* const str, int* const counter_p);
// node_t* getMulDiv       (const char* const str, int* const counter_p);
// node_t* getParenthesis  (const char* const str, int* const counter_p);
// node_t* getNumberOrVar  (const char* const str, int* const counter_p);
// node_t* getNumber       (const char* const str, int* const counter_p);
// node_t* getVar          (const char* const str, int* const counter_p);

void printSyntaxError(const char* const str, const int* const counter_p);

#endif