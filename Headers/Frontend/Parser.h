#ifndef PARSER_H
#define PARSER_H

#include "..\Common\Common.h"
#include "..\Common\NodeType.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeOperations.h"
#include "Tokenizer.h"

struct parsing_context_t{

    tokens_array_t      tok_array;
    int                 idx      ;
    const char* const   txt      ;
          char* const   var_names;
};

node_t* getG                (tokens_array_t tok_array, const char* const txt);

node_t* getCommands         (parsing_context_t* const parsing_context_p);
node_t* getCommand          (parsing_context_t* const parsing_context_p);
node_t* getInit             (parsing_context_t* const parsing_context_p);
node_t* getIf               (parsing_context_t* const parsing_context_p);
node_t* getVarEqual         (parsing_context_t* const parsing_context_p);
node_t* getOutput           (parsing_context_t* const parsing_context_p);

node_t* getExpression       (parsing_context_t* const parsing_context_p);
node_t* getMulDiv           (parsing_context_t* const parsing_context_p);
node_t* getParenthesis      (parsing_context_t* const parsing_context_p);

node_t* getNumberOrVarOrIn  (parsing_context_t* const parsing_context_p);
node_t* getNumber           (parsing_context_t* const parsing_context_p);
node_t* getVar              (parsing_context_t* const parsing_context_p);
node_t* getInput            (parsing_context_t* const parsing_context_p);

node_t* checkOnEOL          (parsing_context_t* const parsing_context_p, node_t* val);

bool isVarInTable           (const char* const name, const char* const vars_array);
bool addVarInTable          (const char* const name,       char* const vars_array);

void printNamesTable        (const char* const names_array, FILE* const out_file);

#endif