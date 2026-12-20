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
    }

    if(readAST(&root_p, &back_context, "AST_after_frontend.txt") == RET_ERROR){

        printf(RED_COLOR "ERROR: incorrect reading of AST\n" DEFAULT_COLOR);
    }

    printCommandsInFile(&back_context, root_p);

    




    // if(createTreeFromFile(&root_p, argv[1]) == RET_ERROR){

    //     printf("Incorrect tokenization\n");
    //     return errno;
    // }

    // visualizeTree(root_p);

    // printf("Correct tree reading\n");

}
