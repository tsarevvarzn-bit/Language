#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <math.h>

#include "Common.h"

const int MAX_LEN_OF_OP_NAME = 100;

enum operator_codes{

    ADD_CODE         = 0,
    SUB_CODE         = 1,
    MUL_CODE         = 2,
    DIV_CODE         = 3,

    VAR_INIT_CODE    = 5,
    IF_CODE          = 6,
    L_P_CURLY_CODE   = 7,
    R_P_CURLY_CODE   = 8,
    INPUT_CODE       = 9,
    OUTPUT_CODE      = 10,
    L_P_ROUND_CODE   = 11,
    R_P_ROUND_CODE   = 12,
    EQUAL_CODE       = 13,
    EOL_CODE         = 14,
    OP_CONNECT_CODE  = 15,

    FUNC_DEF_CODE    = 16,
    FUNC_CALL_CODE   = 17,
    FUNC_RET_CODE    = 18
};

typedef double (*function_t)(double, double);

struct operator_t{

    const char*       txt_form        ;
    const int         len             ;
    const char*       ast_form        ;
    int               code            ;
    bool              is_need_to_parse;
    bool              is_math         ;
    function_t        calc_func_p     ;
};

double calcAdd(double left_arg, double right_arg);
double calcSub(double left_arg, double right_arg);
double calcMul(double left_arg, double right_arg);
double calcDiv(double left_arg, double right_arg);


const operator_t OPERATORS[] = {

    {.txt_form = "+"                , .len = sizeof("+")            , .ast_form = "ADD"   , .code = ADD_CODE          , .is_need_to_parse = 1, .is_math = 1, .calc_func_p = calcAdd},
    {.txt_form = "-"                , .len = sizeof("-")            , .ast_form = "SUB"   , .code = SUB_CODE          , .is_need_to_parse = 1, .is_math = 1, .calc_func_p = calcSub},
    {.txt_form = "*"                , .len = sizeof("*")            , .ast_form = "MUL"   , .code = MUL_CODE          , .is_need_to_parse = 1, .is_math = 1, .calc_func_p = calcMul},
    {.txt_form = "/"                , .len = sizeof("/")            , .ast_form = "DIV"   , .code = DIV_CODE          , .is_need_to_parse = 1, .is_math = 1, .calc_func_p = calcDiv},

    
    {.txt_form = "signal"           , .len = sizeof("signal")       , .ast_form = "INIT", .code = VAR_INIT_CODE     , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "prozvonit"        , .len = sizeof("prozvonit")    , .ast_form = "IF"  , .code = IF_CODE           , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "{"                , .len = sizeof("{")            , .ast_form = "{"   , .code = L_P_CURLY_CODE    , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "}"                , .len = sizeof("}")            , .ast_form = "}"   , .code = R_P_CURLY_CODE    , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "izmerit"          , .len = sizeof("izmerit")      , .ast_form = "IN"  , .code = INPUT_CODE        , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "vivesti"          , .len = sizeof("vivesti")      , .ast_form = "OUT" , .code = OUTPUT_CODE       , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "("                , .len = sizeof("(")            , .ast_form = "("   , .code = L_P_ROUND_CODE    , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = ")"                , .len = sizeof(")")            , .ast_form = ")"   , .code = R_P_ROUND_CODE    , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "="                , .len = sizeof("=")            , .ast_form = "="   , .code = EQUAL_CODE        , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = ";"                , .len = sizeof(";")            , .ast_form = ";"   , .code = EOL_CODE          , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "OP_CONNECT"       , .len = sizeof("OP_CONNECT")   , .ast_form = "OP"  , .code = OP_CONNECT_CODE   , .is_need_to_parse = 0, .is_math = 0, .calc_func_p = NULL   },

    {.txt_form = "spaiat"           , .len = sizeof("spaiat")       , .ast_form = "DEF" , .code = FUNC_DEF_CODE     , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "vkluchit"         , .len = sizeof("vkluchit")     , .ast_form = "CALL", .code = FUNC_CALL_CODE    , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
    {.txt_form = "vikluchit"        , .len = sizeof("vikluchit")    , .ast_form = "RET" , .code = FUNC_RET_CODE     , .is_need_to_parse = 1, .is_math = 0, .calc_func_p = NULL   },
};


#endif
