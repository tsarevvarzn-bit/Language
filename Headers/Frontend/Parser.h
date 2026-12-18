#ifndef PARSER_H
#define PARSER_H

#include "..\Common\Common.h"
#include "..\Common\NodeType.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeOperations.h"
#include "Tokenizer.h"

node_t* getG                (const char* const str, const node_t* token_p);

node_t* getCommands         (const char* const str, const node_t* * token_p_p);
node_t* getCommand          (const char* const str, const node_t* * token_p_p);
node_t* getInit             (const char* const str, const node_t* * token_p_p);
node_t* getIf               (const char* const str, const node_t* * token_p_p);
node_t* getVarEqual         (const char* const str, const node_t* * token_p_p);
node_t* getOutput           (const char* const str, const node_t * * token_p_p);

node_t* getExpression       (const char* const str, const node_t* * token_p_p);
node_t* getMulDiv           (const char* const str, const node_t* * token_p_p);
node_t* getParenthesis      (const char* const str, const node_t* * token_p_p);

node_t* getNumberOrVarOrIn  (const char* const str, const node_t* * token_p_p);
node_t* getNumber           (const char* const str, const node_t* * token_p_p);
node_t* getVar              (const char* const str, const node_t* * token_p_p);
node_t* getInput            (const char* const str, const node_t* * token_p_p);

node_t* checkOnEOL          (const char* const str, const node_t* * token_p_p, node_t* val);

#endif