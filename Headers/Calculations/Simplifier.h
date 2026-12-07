#ifndef SIMPLIFIER_H
#define SIMPLIFIER_H

#include "NodeType.h"
#include "TreeOperations.h"
#include "TreeTextFormat.h"
#include "Operations.h"
#include "..\Common.h"
#include "Visualization.h"
#include ".\TexLogPrinting.h"

const double EPSILON = 0.0001;

node_t*   copyAndSimplifyTree(const node_t* const root_p);

bool   simplifyConstSubtrees(      node_t* const orig_func_root_p);
bool   simplifyConstSubtree (      node_t*       orig_func_root_p, const double value_of_tree);
double calculateConstSubtree(const node_t* const func_root_p     );

bool deleteNeutralNodes  (node_t* root_p);
bool tryDeleteNeutralNode(node_t* root_p);

bool optimizeAddSub(node_t* root_p);
bool optimizeMul   (node_t* root_p);
bool optimizeDiv   (node_t* root_p);
bool optimizePow   (node_t* root_p);

bool isZero(double x);

#endif
