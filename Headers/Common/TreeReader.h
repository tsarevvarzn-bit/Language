#ifndef TREE_READER_H
#define TREE_READER_H

#include "Common.h"
#include "TreeOperations.h"

return_codes createTreeFromFile   (node_t** const root_p_p, const char* const name_of_in_file);
return_codes startProcessingFile  (node_t** const root_p_p, const char* const tree_text);

return_codes createSubtreeFromFile(node_t*  const parent_p, const char* const tree_text, size_t* const symbol_idx_p);
return_codes processBranch        (node_t*  const parent_p, const char* const tree_text, size_t* const symbol_idx_p, const branch_codes branch_code);


return_codes parseNodeValue     (const char* const        tree_text   ,
                                 size_t* const            symbol_idx_p,
                                 node_full_value_t* const full_value_p);

return_codes parseVarValue      (const char* const        tree_text   ,
                                 size_t* const            symbol_idx_p,
                                 node_full_value_t* const full_value_p);

return_codes parseFuncValue(const char* const       tree_text   ,
                           size_t* const            symbol_idx_p,
                           node_full_value_t* const full_value_p);
return_codes parseConstValue    (const char* const        tree_text   ,
                                size_t* const             symbol_idx_p,
                                node_full_value_t* const  full_value_p);

return_codes parseOperationValue(const char* const        tree_text   ,
                                 size_t* const            symbol_idx_p,
                                 node_full_value_t* const full_value_p);
                                 
#endif