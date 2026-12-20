#include "..\..\Headers\Backend\BackendReader.h"

#define FUNC_NAME   (back_context_p->funcs[back_context_p->num_of_funcs].func_name)
#define VAR_NAMES   (back_context_p->funcs[back_context_p->num_of_funcs].var_names)
#define NUM_OF_VARS (back_context_p->funcs[back_context_p->num_of_funcs].num_of_vars)
#define NUM_OF_FUNC (back_context_p->num_of_funcs)
#define IDX         (*idx_p)

#define RET_IF_ERROR(expr)  \
if(expr == RET_ERROR){      \
                            \
    return RET_ERROR;       \
}

return_codes readAST(node_t** root_p_p, backend_context_t* const back_context_p, const char* const ast_file_name){

    assert(root_p_p);
    assert(back_context_p);
    assert(ast_file_name);

    int in_file_descr = open(ast_file_name, _O_BINARY | _O_RDONLY);

    if(in_file_descr == EOF){

        printf(RED_COLOR "ERROR: can't open a file with name: <%s>\n" DEFAULT_COLOR, ast_file_name);
        return RET_ERROR;
    }

    struct stat file_stats = {};
    fstat(in_file_descr, &file_stats);

    char* txt  = (char*) calloc(file_stats.st_size, sizeof(char));

    if(txt == NULL){

        printf(RED_COLOR "ERROR: can't allocate enough memory to read input file with size: %lu byte\n" DEFAULT_COLOR, 
            file_stats.st_size);
        return RET_ERROR;
    }

    read(in_file_descr, txt, file_stats.st_size);


    int idx = 0;

    
    readTablesOfNames(txt, &idx, back_context_p);

    printf("num of func: %d\n", NUM_OF_FUNC);

    for(int i = 0; i < NUM_OF_FUNC; i++){

        printf(" func - %s num of vars - %d\n\n", back_context_p->funcs[i].func_name, back_context_p->funcs[i].num_of_vars);

        for(int j = 0; j < back_context_p->funcs[i].num_of_vars; j++){

            printf("var . %s\n", back_context_p->funcs[i].var_names + j * MAX_LEN_OF_VAR_NAME);
        }
    }

    startProcessingFile(root_p_p, txt + idx);    

    close(in_file_descr);

    visualizeTree(*root_p_p);

    return RET_CORRECT;
}



return_codes readTablesOfNames(const char* const txt, int* const idx_p, backend_context_t* back_context_p){

    assert(txt);
    assert(idx_p);
    assert(back_context_p);


    while(txt[IDX] != '('){

        if(NUM_OF_FUNC >= MAX_NUM_OF_FUNCS){

            printf(RED_COLOR "ERROR: to many funcs in ast, max num of funcs: %d" DEFAULT_COLOR, 
                    MAX_NUM_OF_FUNCS);
            return RET_ERROR;
        }

        if(sscanf(txt + IDX, "%s", FUNC_NAME) != 1){

            printf(RED_COLOR "ERROR: incorrect func name of %d func" DEFAULT_COLOR, NUM_OF_FUNC);
            return RET_ERROR;
        }

        printf("Read %s func\n", FUNC_NAME);

        skipToNewString(txt, idx_p);
        // Новая строка

        VAR_NAMES = (char*) calloc(MAX_NUM_OF_VARS, sizeof(char) * MAX_LEN_OF_VAR_NAME);

        if(VAR_NAMES == NULL){

            printf(RED_COLOR "ERROR: can't allocate enough memory for var names table for %d function reading",
                NUM_OF_FUNC);
        }

        RET_IF_ERROR(getFuncVars(txt, idx_p, back_context_p))

        NUM_OF_FUNC++;
    }

    return RET_CORRECT;
}

void skipToNewString(const char* const txt, int* const idx_p){

    assert(txt);
    assert(idx_p);

    while(txt[IDX] != '\n' && txt[IDX] != '\0'){
            
        IDX++;
    }

    IDX++;
}

return_codes getFuncVars(const char* const txt, int* const idx_p, backend_context_t* back_context_p){

    assert(txt);
    assert(idx_p);
    assert(back_context_p);

    while(isdigit(txt[IDX])){

        if(NUM_OF_VARS >= MAX_NUM_OF_VARS){

            printf(RED_COLOR "ERROR: to many vars in ast on %d func, max num of vars: %d" DEFAULT_COLOR, 
                NUM_OF_FUNC, MAX_NUM_OF_VARS);
            return RET_ERROR;
        }

        while(txt[IDX] != '|'){
        
            IDX++;
        }

        IDX++;
        
        if(sscanf(txt + IDX, "%s", VAR_NAMES + NUM_OF_VARS * MAX_LEN_OF_VAR_NAME) != 1){

            printf(RED_COLOR "ERROR: incorrect var name of %d func %d var, str: <%s>" DEFAULT_COLOR, 
                NUM_OF_FUNC, NUM_OF_VARS, txt + IDX);

            exit(0);
            return RET_ERROR;
        }

        printf("Read %s var\n", VAR_NAMES + NUM_OF_VARS * MAX_LEN_OF_VAR_NAME);
        NUM_OF_VARS++;

        //Считали новую переменную

        skipToNewString(txt, idx_p);
    }

    return RET_CORRECT;
}

#undef FUNC_NAME
#undef VAR_NAMES
#undef NUM_OF_VARS
#undef NUM_OF_FUNC
#undef IDX
