#ifndef PARSER_H
#define PARSER_H

#include "..\Common\Common.h"
#include "..\Common\NodeType.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeOperations.h"
#include "Tokenizer.h"
#include "..\Common\Vis.h"

struct parsing_context_t{

    tokens_array_t      tok_array;
    int                 idx      ;
    const char* const   txt      ;
          char*         var_names;
    FILE*               out_file ;
};

return_codes parseTokensAndPrintAST(tokens_array_t tok_array, const char* const txt, const char* const out_file_name);

node_t* getFunctions        (parsing_context_t* const parsing_context_p);
node_t* getFunction         (parsing_context_t* const parsing_context_p);

node_t* getCommands         (parsing_context_t* const parsing_context_p);
node_t* getCommand          (parsing_context_t* const parsing_context_p);

node_t* getInit             (parsing_context_t* const parsing_context_p);
node_t* getIf               (parsing_context_t* const parsing_context_p);
node_t* getVarEqual         (parsing_context_t* const parsing_context_p);
node_t* getOutput           (parsing_context_t* const parsing_context_p);
node_t* getRet              (parsing_context_t* const parsing_context_p);

node_t* getExpression       (parsing_context_t* const parsing_context_p);
node_t* getMulDiv           (parsing_context_t* const parsing_context_p);
node_t* getParenthesis      (parsing_context_t* const parsing_context_p);

node_t* getNumVarInCAll     (parsing_context_t* const parsing_context_p);
node_t* getNumber           (parsing_context_t* const parsing_context_p);
node_t* getVar              (parsing_context_t* const parsing_context_p);
node_t* getInput            (parsing_context_t* const parsing_context_p);
node_t* getCall             (parsing_context_t* const parsing_context_p);

node_t* checkOnEOL          (parsing_context_t* const parsing_context_p, node_t* val);

bool varToIdx               (node_t * const node_p, const char* const vars_array);
bool addVarInTable          (FILE* const out_file, char* const vars_array, node_t* const node_p);

#endif