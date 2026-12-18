#ifndef TREE_H
#define TREE_H

#include "..\Common.h"
#include "NodeType.h"
#include "TreeTextFormat.h"

node_t* createNode     (node_full_value_t full_value, position_t pos, node_t* left_p, node_t* right_p);

node_t* createConstNode (double            value, position_t pos, node_t* left_p, node_t* right_p);
node_t* createVarNode   (const char* const value, position_t pos, node_t* left_p, node_t* right_p);
node_t* createMathOpNode(math_op_codes     value, position_t pos, node_t* left_p, node_t* right_p);
node_t* createLangOpNode(lang_op_codes     value, position_t pos, node_t* left_p, node_t* right_p);
node_t* createSheet     (node_t* const parent_p, branch_codes branch_code, node_full_value_t full_value, position_t pos);

return_codes deleteNode       (node_t* const node_p);
return_codes deleteSheet      (node_t* const parent_p, branch_codes branch_code);
void         deleteTree       (node_t* const root_p);
void         deleteSubTree    (node_t* const parent_p, branch_codes branch_code);

node_t**     getBranchPointer (node_t* const parent_p, const branch_codes branch_code);

node_t*      createCopy       (const node_t* const root_p);

void replaceRootWithSubtree(node_t* const root_p, const branch_codes branch_code);

#endif
