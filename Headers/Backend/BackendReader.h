#ifndef BACKEND_READER_H
#define BACKEND_READER_H

#include "Backend.h"
#include "..\Common\TreeReader.h"

return_codes    readAST(node_t** root_p_p, backend_context_t* const back_context_p, const char* const ast_file_name);
return_codes    readTablesOfNames(const char* const txt, int* const idx_p, backend_context_t* back_context_p);
void            skipToNewString(const char* const txt, int* const idx_p);
return_codes    getFuncVars(const char* const txt, int* const idx_p, backend_context_t* back_context_p);

#endif