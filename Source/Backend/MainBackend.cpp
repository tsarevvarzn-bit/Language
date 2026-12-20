#include "..\..\Headers\Backend\MainBackend.h"

int main(const int argc, const char* * argv){

    if(argc != 2){

        printf(RED_COLOR "ERROR: enter the name of file with code in first CMD argument\n" DEFAULT_COLOR);
        return errno;
    }

    node_t* root_p = NULL;

    backend_context_t back_context = {

        .out_file = fopen(argv[1], "w"),
        .funcs = {},
        .num_of_funcs = 0,
        .current_func = 0
    }; 

    if(back_context.out_file == NULL){

        printf(RED_COLOR "ERROR: can't open AST file\n" DEFAULT_COLOR);
        return errno;
    }


    if(readAST(&root_p, &back_context, "AST_after_frontend.txt") == RET_ERROR){

        printf(RED_COLOR "ERROR: incorrect reading of AST\n" DEFAULT_COLOR);
        return errno;
    }


    if(printTreeInAsmFile(&back_context, root_p) == RET_CORRECT){

        printf(GREEN_COLOR "Correct printing in asm file!\n" DEFAULT_COLOR);
    
    }else{

        printf(RED_COLOR "ERROR: can't printing in asm file\n" DEFAULT_COLOR);
    
    }

    fclose(back_context.out_file);
}
