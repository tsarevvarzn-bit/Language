#ifndef TREE_VIS_H
#define TREE_VIS_H

#include "Common.h"
#include "TreeOperations.h"
#include "TreeWriter.h"
#include "..\Frontend\Tokenizer.h"

const int         LEN_OF_STR_FOR_SYS_CALL = 250;

const char* const CONST_NODE_COLOR        = "#40b940";
const char* const MATH_OP_NODE_COLOR      = "yellow"   ;
const char* const LANG_OP_NODE_COLOR      = "#554dec";
const char* const VARIABLE_NODE_COLOR     = "#4fb6b6";
const char* const FUNCTION_NODE_COLOR     = "#b64f9b";


const char* const NAME_OF_DOT_DATA_FILE = ".\\Dump\\Log\\DataForVisualization.dot";

void visualizeTree             (const node_t* const root_p);
void addTreeToVisualization    (const node_t* const root_p, FILE* const out_file_p);
void addNodeToVisualization    (const node_t* const root_p, FILE* const out_file_p);
void endAndCompileDotFile      (FILE* out_dot_file_p, const char* const name_of_svg_file, int num_of_vis);

void visListOfTokens        (const tokens_array_t tok_array);
void addListToVisualization (const tokens_array_t tok_array, FILE* const out_file_p);
void addTokenToVisualization(      node_t* const node_p, FILE* const out_file_p);

const char* getNodeColor(const node_t* const root_p);

#endif
