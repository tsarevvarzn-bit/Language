#ifndef BACKEND_H
#define BACKEND_H

#include "..\Common\Common.h"
#include "..\Common\Operations.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeReader.h"
#include "..\Common\Vis.h"

const int BEGIN_OF_FREE_RAM = 250 * 250 + 1;

struct funct_t{

    char            func_name[MAX_LEN_OF_FUNC_NAME + 1] ;
    char*           var_names                           ; //Первый - обязательный параметр
    int             num_of_vars                         ;
};

struct backend_context_t{

    FILE*       const out_file          ;
    funct_t     funcs[MAX_NUM_OF_FUNCS] ;
    int         num_of_funcs            ;
    int         current_func            ;
};

return_codes printTreeInAsmFile         (backend_context_t* const back_context_p, const node_t* const root_p);

return_codes printFuncDefsInFile        (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printFuncDefCode           (backend_context_t* const back_context_p, const node_t* const root_p);

return_codes printCommandsInFile        (backend_context_t* const back_context_p, const node_t* const root_p);

return_codes printVarInitCode           (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printIf                    (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printOutput                (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printNewVarVal             (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printCall                  (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printRet                   (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes calculateExprInStack       (backend_context_t* const back_context_p, const node_t* const root_p);

char*        getNameOfVar          (backend_context_t* const back_context_p, const node_t* const root_p);

#endif