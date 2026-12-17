#ifndef BACKEND_H
#define BACKEND_H

#include "Common.h"
#include "Operations.h"
#include ".\Tree\NodeType.h"
#include ".\Tree\TreeTextFormat.h"

const int MAX_NUM_OF_VARS   = 20     ;
const int BEGIN_OF_FREE_RAM = 250 * 250 + 1;

struct var_t{

    char    name[MAX_LEN_OF_VAR_NAME + 1];
    int     idx;
};

#endif