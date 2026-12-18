#ifndef MAIN_H
#define MAIN_H

#include "Common.h"
#include ".\Tree\NodeType.h"
#include ".\Tree\Vis.h"
#include "Tokenizer.h"
#include "Parser.h"
#include "Backend.h"

const int MAX_CODE_LEN = 100000;
char* getTxtFromFile(const char* const name_of_file);

#endif
