#ifndef MAIN_BACKEND_H
#define MAIN_BACKEND_H

#include "..\Common\Common.h"
#include "..\Common\Operations.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeTextFormat.h"

const int MAX_NUM_OF_VARS   = 20     ;
const int BEGIN_OF_FREE_RAM = 250 * 250 + 1;

struct var_t{

    char    name[MAX_LEN_OF_VAR_NAME + 1];
    int     idx;
};

return_codes printCommandsTreeInAsmFile (node_t* root_p, const char* const name_of_asm_file);

return_codes printCommandsInFile        (FILE* out_file, node_t* root_p, var_t* const vars_p);
return_codes printVarInitCode           (FILE* out_file, node_t* root_p, var_t* const vars_p);
return_codes printIf                    (FILE* out_file, node_t* root_p, var_t* const vars_p);
return_codes printOutput                (FILE* out_file, node_t* root_p, var_t* const vars_p);
return_codes printNewVarVal             (FILE* out_file, node_t* root_p, var_t* const vars_p);
return_codes calculateExprInStack       (FILE* out_file, node_t* node_p, var_t* const vars_p);
return_codes putVarInStack              (FILE* out_file, node_t* node_p, var_t* const vars_p);

#endif