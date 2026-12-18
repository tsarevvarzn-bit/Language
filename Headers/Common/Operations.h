#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <math.h>

#include "Common.h"

// const double EXP_CONST = 2.718;
const int MAX_LEN_OF_OP_NAME = 100;

enum math_op_codes{

    OP_ADD    ,
    OP_SUB    ,
    OP_MUL    ,
    OP_DIV    ,

    // SIN    ,
    // COS    ,
    // TG     ,
    // CTG    ,

    // ARC_SIN,
    // ARC_COS,
    // ARC_TG ,
    // ARC_CTG,

    // SINH   ,
    // COSH   ,
    // TANH   ,
    // CTANH  ,

    // POW    ,
    // LN     ,
    // LOGTHM ,
    // EXP
};

typedef double (*function_t)(double, double);

struct math_op_t{

    const char*       txt_form     ;
    unsigned char     num_of_args  ;
    function_t        calc_func_p  ;
    const char*       asm_txt_code ;

};

double calcAdd(double left_arg, double right_arg);
double calcSub(double left_arg, double right_arg);
double calcMul(double left_arg, double right_arg);
double calcDiv(double left_arg, double right_arg);

// double calcSin(double left_arg, double right_arg);
// double calcCos(double left_arg, double right_arg);
// double calcTg (double left_arg, double right_arg);
// double calcCtg(double left_arg, double right_arg);

// double calcArcsin(double left_arg, double right_arg);
// double calcArccos(double left_arg, double right_arg);
// double calcArctg (double left_arg, double right_arg);
// double calcArcctg(double left_arg, double right_arg);

// double calcSh (double left_arg, double right_arg);
// double calcCh (double left_arg, double right_arg);
// double calcTh (double left_arg, double right_arg);
// double calcCth(double left_arg, double right_arg);

// double calcPow(double left_arg, double right_arg);
// double calcLn (double left_arg, double right_arg);
// double calcLog(double left_arg, double right_arg);
// double calcExp(double left_arg, double right_arg);


const math_op_t MATH_OPS[] = {

    {.txt_form = "+"     , .num_of_args = 2, .calc_func_p = calcAdd   , .asm_txt_code = "ADD"},
    {.txt_form = "-"     , .num_of_args = 2, .calc_func_p = calcSub   , .asm_txt_code = "SUB"},
    {.txt_form = "*"     , .num_of_args = 2, .calc_func_p = calcMul   , .asm_txt_code = "MUL"},
    {.txt_form = "/"     , .num_of_args = 2, .calc_func_p = calcDiv   , .asm_txt_code = "DIV"},

    // {.txt_form = "sin"   , .num_of_args = 1, .calc_func_p = calcSin   , .math_priority = 0},
    // {.txt_form = "cos"   , .num_of_args = 1, .calc_func_p = calcCos   , .math_priority = 0},
    // {.txt_form = "tg"    , .num_of_args = 1, .calc_func_p = calcTg    , .math_priority = 0},
    // {.txt_form = "ctg"   , .num_of_args = 1, .calc_func_p = calcCtg   , .math_priority = 0},

    // {.txt_form = "arcsin", .num_of_args = 1, .calc_func_p = calcArcsin, .math_priority = 0},
    // {.txt_form = "arccos", .num_of_args = 1, .calc_func_p = calcArccos, .math_priority = 0},
    // {.txt_form = "arctg" , .num_of_args = 1, .calc_func_p = calcArctg , .math_priority = 0},
    // {.txt_form = "arcctg", .num_of_args = 1, .calc_func_p = calcArcctg, .math_priority = 0},

    // {.txt_form = "sh"    , .num_of_args = 1, .calc_func_p = calcSh    , .math_priority = 0},
    // {.txt_form = "ch"    , .num_of_args = 1, .calc_func_p = calcCh    , .math_priority = 0},
    // {.txt_form = "th"    , .num_of_args = 1, .calc_func_p = calcTh    , .math_priority = 0},
    // {.txt_form = "cth"   , .num_of_args = 1, .calc_func_p = calcCth   , .math_priority = 0},

    // {.txt_form = "^"     , .num_of_args = 2, .calc_func_p = calcPow   , .math_priority = 0},
    // {.txt_form = "ln"    , .num_of_args = 1, .calc_func_p = calcLn    , .math_priority = 0},
    // {.txt_form = "log"   , .num_of_args = 2, .calc_func_p = calcLog   , .math_priority = 0},
    // {.txt_form = "exp"   , .num_of_args = 1, .calc_func_p = calcExp   , .math_priority = 0}
};

//Номера, которые хранятся в ноде
enum lang_op_codes{

    L_P_ROUND_CODE   = 0,
    R_P_ROUND_CODE   = 1,
    EQUAL_CODE       = 2,
    EOL_CODE         = 3,
    OP_CONNECT_CODE  = 4,
    VAR_INIT_CODE    = 5,
    IF_CODE          = 6,
    L_P_CURLY_CODE   = 7,
    R_P_CURLY_CODE   = 8,
    INPUT_CODE       = 9,
    OUTPUT_CODE      = 10,
    NEW_VAR_VAL      = 11
};

//Соответствующие обозначения в языке или фиктивные
const char* const LANG_OPS[] = {

    "(",
    ")",
    "=",
    ";",
    "OP_CONNECT",  // Фиктивное
    "signal",
    "prozvonit",
    "{",
    "}",
    "izmerit",
    "vivesti_na_oscilograph",
    "="            // Фиктивное
};

#endif
