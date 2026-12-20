#ifndef BACKEND_H
#define BACKEND_H

#include "..\Common\Common.h"
#include "..\Common\Operations.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeReader.h"

const int MAX_NUM_OF_VARS   = 20           ;
const int BEGIN_OF_FREE_RAM = 250 * 250 + 1;

// struct back_var_info_t{

//     char    name[MAX_LEN_OF_VAR_NAME + 1];
//     int     memory_idx;
// };

struct funct_t{

    char            name        [MAX_LEN_OF_FUNC_NAME + 1];
    char* const     var_names   [(MAX_LEN_OF_VAR_NAME + 1) * MAX_NUM_OF_VARS]; //Первый - обязательный параметр
    int             num_of_vars;
};

struct backend_context_t{

    FILE* const out_file  ;
    funct_t* vars_table;
};


xor
WEOF
var


func_1(a)

init x

func_2(a)

init x



func_1 - 3
a - 0
x - 1
y - 2

func_2 - 2
a - 0
x - 1

calc_descr - 4
a - 0
b - 1
c - 2
d - 3

main - 4
argc - 0    
a - 1 
b - 2
c - 3

:func_main
CALL :

/*!SECTION

PUSH 0

..


HLT

*/



/*

CALL func_1(a)

->

щоощщощоощ

PUSH[bx+1] // 1 - относительный индекс переменной a в main

PUSH 5  // 5 - разамер стэкового фрейма мейна
PUSH BX
ADD
POP BX

PUSH [bx] //Кладем параметр

лтлрршршршрршшр

INIT x = a + 3;

->

PUSH [bx]
PUSH 3
ADD

POP [bx + 2] // 2 - индекс 

*/
return_codes printCommandsTreeInAsmFile (node_t* root_p, const char* const name_of_asm_file, const char* const vars_array);

return_codes printCommandsInFile        (const backend_context_t back_context, const node_t* const root_p);
return_codes printVarInitCode           (const backend_context_t back_context, const node_t* const root_p);
return_codes printIf                    (const backend_context_t back_context, const node_t* const root_p);
return_codes printOutput                (const backend_context_t back_context, const node_t* const root_p);
return_codes printNewVarVal             (const backend_context_t back_context, const node_t* const root_p);
return_codes calculateExprInStack       (const backend_context_t back_context, const node_t* const root_p);
return_codes putVarValueInStack         (const backend_context_t back_context, const node_t* const root_p);

back_var_info_t*  createVarsTable            (const char* const vars);

#endif