#ifndef PARSER_H
#define PARSER_H

#include "Common.h"

int getG            (const char* const str, int* const counter_p);
int getExpression   (const char* const str, int* const counter_p);
int getMulDiv       (const char* const str, int* const counter_p);
int getParenthesis  (const char* const str, int* const counter_p);
int getNumber       (const char* const str, int* const counter_p);

#endif