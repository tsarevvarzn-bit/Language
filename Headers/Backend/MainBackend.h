#ifndef MAIN_BACKEND_H
#define MAIN_BACKEND_H

#include "..\Common\Common.h"
#include "..\Common\Operations.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeTextFormat.h"

const int MAX_NUM_OF_VARS   = 20           ;
const int BEGIN_OF_FREE_RAM = 250 * 250 + 1;

struct var_info_t{

    char    name[MAX_LEN_OF_VAR_NAME + 1];
    int     memory_idx;
};

struct backend_context_t{

    FILE* const out_file  ;
    var_info_t* vars_table;
};

return_codes printCommandsTreeInAsmFile (node_t* root_p, const char* const name_of_asm_file, const char* const vars_array);

return_codes printCommandsInFile        (const backend_context_t back_context, const node_t* const root_p);
return_codes printVarInitCode           (const backend_context_t back_context, const node_t* const root_p);
return_codes printIf                    (const backend_context_t back_context, const node_t* const root_p);
return_codes printOutput                (const backend_context_t back_context, const node_t* const root_p);
return_codes printNewVarVal             (const backend_context_t back_context, const node_t* const root_p);
return_codes calculateExprInStack       (const backend_context_t back_context, const node_t* const root_p);
return_codes putVarValueInStack              (const backend_context_t back_context, const node_t* const root_p);

var_info_t* createVarsTable             (const char* const vars);

#endif