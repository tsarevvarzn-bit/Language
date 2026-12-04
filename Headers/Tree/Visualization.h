#ifndef VISUALIZATION_H
#define VISUALIZATION_H

#include "..\Common.h"
#include "Tree.h"
#include "TreeTextFormat.h"
#include "..\TexLogPrinting.h"

const int         LEN_OF_STR_FOR_SYS_CALL = 250;

const char* const CONST_NODE_COLOR        = "#40b940";
const char* const OPERATION_NODE_COLOR    = "yellow"   ;
const char* const VARIABLE_NODE_COLOR     = "#4fb6b6";


const char* const NAME_OF_DOT_DATA_FILE = ".\\Dump\\Log\\DataForVisualization.dot";

void visualizeTree             (const node_t* const root_p);
void addTreeToVisualization    (const node_t* const root_p, FILE* const out_file_p);
void addNodeToVisualization    (const node_t* const root_p, FILE* const out_file_p);
void endAndCompileDotFile      (FILE* out_dot_file_p, const char* const name_of_svg_file, int num_of_vis);

const char* getNodeColor(const node_t* const root_p);


#endif
