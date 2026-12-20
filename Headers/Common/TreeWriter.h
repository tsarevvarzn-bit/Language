#ifndef TREE_WRITER_H
#define TREE_WRITER_H

#include "Common.h"
#include "TreeOperations.h"

return_codes printTreeInFile      (ast_t ast, const char* const name_of_out_file);
void         printSubtreeInFile   (const node_t* const root_p, FILE* const out_file_p);

void printValueOfNode(FILE* const out_file_p, const node_full_value_t node_full_value);
void printOperator   (FILE* const out_file_p, const node_full_value_t node_full_value);
void printVar        (FILE* const out_file_p, const node_full_value_t node_full_value);
void printNodeType   (FILE* const out_file_p, const node_full_value_t node_full_value);

void printNamesTable(const char* const names_array, FILE* const out_file);
#endif
