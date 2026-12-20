#ifndef BACKEND_H
#define BACKEND_H

#include "..\Common\Common.h"
#include "..\Common\Operations.h"
#include "..\Common\NodeType.h"
#include "..\Common\TreeReader.h"
#include "..\Common\Vis.h"

const int BEGIN_OF_FREE_RAM = 250 * 250 + 1;

struct funct_t{

    char            func_name[MAX_LEN_OF_FUNC_NAME + 1] ;
    char*           var_names                           ; //Первый - обязательный параметр
    int             num_of_vars                         ;
};

struct backend_context_t{

    FILE*       const out_file          ;
    funct_t     funcs[MAX_NUM_OF_FUNCS] ;
    int         num_of_funcs            ;
    int         current_func            ;
};

/*!SECTION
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
return_codes printTreeInAsmFile         (backend_context_t* const back_context_p, const node_t* const root_p);

return_codes printFuncDefsInFile        (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printFuncDefCode           (backend_context_t* const back_context_p, const node_t* const root_p);

return_codes printCommandsInFile        (backend_context_t* const back_context_p, const node_t* const root_p);

return_codes printVarInitCode           (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printIf                    (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printOutput                (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printNewVarVal             (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printCall                  (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes printRet                   (backend_context_t* const back_context_p, const node_t* const root_p);
return_codes calculateExprInStack       (backend_context_t* const back_context_p, const node_t* const root_p);

char*        getNameOfVar          (backend_context_t* const back_context_p, const node_t* const root_p);

#endif