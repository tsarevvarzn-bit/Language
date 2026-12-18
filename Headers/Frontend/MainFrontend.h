#ifndef MAIN_H
#define MAIN_H

#include "..\Common\Common.h"
#include "..\Common\NodeType.h"
#include "..\Common\Vis.h"
#include "Tokenizer.h"
#include "Parser.h"

const int MAX_CODE_LEN = 100000;
char* getTxtFromFile(const char* const name_of_file);

#endif