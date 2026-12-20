#include "..\..\Headers\Common\TreeReader.h"


return_codes createTreeFromFile(node_t** const root_p_p, const char* const name_of_in_file){

    assert(root_p_p);
    assert(name_of_in_file);

    int in_file_descr = open(name_of_in_file, _O_BINARY | _O_RDONLY);

    if(in_file_descr == EOF){

        printf(RED_COLOR "ERROR: can't open a file with name: <%s>\n" DEFAULT_COLOR, name_of_in_file);
        return RET_ERROR;
    }

    struct stat file_stats = {};
    fstat(in_file_descr, &file_stats);

    char* tree_text  = (char*) calloc(file_stats.st_size, sizeof(char));

    if(tree_text == NULL){

        printf(RED_COLOR "ERROR: can't allocate enough memory to read input file with size: %lu byte\n" DEFAULT_COLOR, file_stats.st_size);
        return RET_ERROR;
    }

    read(in_file_descr, tree_text, file_stats.st_size);


    startProcessingFile(root_p_p, tree_text);


    close(in_file_descr);

    return RET_CORRECT;
}

return_codes startProcessingFile(node_t** const root_p_p, const char* const tree_text){

    assert(root_p_p);
    assert(tree_text);

    size_t symbol_idx = 1;

    node_full_value_t full_value = {};

    if(parseNodeValue(tree_text, &symbol_idx, &full_value) == RET_ERROR){ // При этом скипаем до (

        return RET_ERROR;
    }

    position_t pos = {.str = -1, .symbol = -1};
    if((*root_p_p = createNode(full_value, pos, NULL, NULL)) == NULL){

        printf(RED_COLOR "ERROR: can't create a root of tree from file\n" DEFAULT_COLOR);
        return RET_ERROR;
    }

    ON_DEBUG_CONSOLE(

    printf("Processed root with value: <");
    printValueOfNode(stdout, full_value);
    printf(">\n");

    )

    return createSubtreeFromFile(*root_p_p, tree_text, &symbol_idx);
}

return_codes createSubtreeFromFile(node_t* const parent_p, const char* const tree_text, size_t* const symbol_idx_p){

    assert(parent_p);
    assert(symbol_idx_p);
    assert(tree_text);

    if(tree_text[*symbol_idx_p] == '(' && processBranch(parent_p, tree_text, symbol_idx_p, BRANCH_LEFT ) == RET_ERROR){

        return RET_ERROR;
    }

    if(tree_text[*symbol_idx_p] == '(' && processBranch(parent_p, tree_text, symbol_idx_p, BRANCH_RIGHT) == RET_ERROR){

        return RET_ERROR;
    }

    return RET_CORRECT;
}

return_codes processBranch(node_t* const parent_p, const char* const tree_text, size_t* const symbol_idx_p, const branch_codes branch_code){

    assert(parent_p);
    assert(symbol_idx_p);
    assert(tree_text);

    node_full_value_t full_value = {};

    node_t** node_p_p = getBranchPointer(parent_p, branch_code);

    (*symbol_idx_p)++; // Скипаем ( и смотрим на сам аргумент

    if(parseNodeValue(tree_text, symbol_idx_p, &full_value) == RET_ERROR){

        return RET_ERROR;
    }

    ON_DEBUG_CONSOLE(

    printf("Create kid of <");
    printValueOfNode(stdout, parent_p->full_value);
    printf(">, <");
    printValueOfNode(stdout, full_value);
    printf(">\n");

    )

    position_t pos = {.str = -1, .symbol = (int) *symbol_idx_p};
    if(createSheet(parent_p, branch_code, full_value, pos) == NULL){

        return RET_ERROR;
    }

    if(createSubtreeFromFile(*node_p_p, tree_text, symbol_idx_p) == RET_ERROR){

        return RET_ERROR;
    }

    (*symbol_idx_p)++; // Скипаем ), полностью завершая обработку ветки

    return RET_CORRECT;
}

return_codes parseNodeValue(const char* const        tree_text   ,
                            size_t* const            symbol_idx_p,
                            node_full_value_t* const full_value_p){
    assert(tree_text);
    assert(symbol_idx_p);
    assert(full_value_p);

    ON_DEBUG_CONSOLE( printf("Parse str: %s\n", tree_text + *symbol_idx_p); )

    return_codes return_code = RET_CORRECT;

    if(tree_text[*symbol_idx_p] == '['){

        printf("Detected [ on %llu idx\n", *symbol_idx_p);

        (*symbol_idx_p)++;

        if(isdigit(tree_text[*symbol_idx_p])){

            return_code = parseVarValue(tree_text, symbol_idx_p, full_value_p);
        }else{

            return_code = parseFuncValue(tree_text, symbol_idx_p, full_value_p);
        }

    }else if(isdigit(tree_text[*symbol_idx_p]) || (tree_text[*symbol_idx_p] == '-' && isdigit(tree_text[(*symbol_idx_p) + 1]))){

        return_code = parseConstValue(tree_text, symbol_idx_p, full_value_p);

    }else{

        return_code = parseOperationValue(tree_text, symbol_idx_p, full_value_p);
    }


    while(tree_text[(*symbol_idx_p)] != '(' && tree_text[(*symbol_idx_p)] != ')'){

        (*symbol_idx_p)++;
    }

    ON_DEBUG_CONSOLE( printf("idx: %llu\n", *symbol_idx_p); )

    return return_code;
}

return_codes parseVarValue(const char* const        tree_text   ,
                           size_t* const            symbol_idx_p,
                           node_full_value_t* const full_value_p){

    assert(tree_text);
    assert(symbol_idx_p);
    assert(full_value_p);


    full_value_p->node_type = VAR_IDX_NODE;

    if(sscanf(tree_text + *symbol_idx_p, "%d", &(full_value_p->value.idx_in_table_of_names)) == 1){

        printf("TreeReader readed variable with idx %d\n", full_value_p->value.idx_in_table_of_names);
        return RET_CORRECT;
    }

    return RET_ERROR;
}

return_codes parseFuncValue(const char* const       tree_text   ,
                           size_t* const            symbol_idx_p,
                           node_full_value_t* const full_value_p){

    assert(tree_text);
    assert(symbol_idx_p);
    assert(full_value_p);


    full_value_p->node_type = FUNCTION_NODE;

    printf("\n%s\n", tree_text + (*symbol_idx_p));

    // printf("%d", sscanf(tree_text + (*symbol_idx_p), "%[^]]", (full_value_p->value.name)));

    // char buf[100] = "";

    if(sscanf(tree_text + (*symbol_idx_p), "%[^]]", (full_value_p->value.name)) == 1){

        printf("TreeReader readed func with name %s\n", full_value_p->value.name);
        return RET_CORRECT;
    }

    printf("can't read\n");

    return RET_ERROR;
}

return_codes parseConstValue(const char* const        tree_text   ,
                             size_t* const            symbol_idx_p,
                             node_full_value_t* const full_value_p){

    assert(tree_text);
    assert(symbol_idx_p);
    assert(full_value_p);


    full_value_p->node_type = CONST_NODE;

    if(sscanf(tree_text + *symbol_idx_p, "%lg", &(full_value_p->value.const_value)) != 1){

        printf(RED_COLOR "ERROR: incorrect data in file of tree, in %llu idx incorrect const number\n" DEFAULT_COLOR,
        *symbol_idx_p);

        return RET_ERROR;
    }

    return RET_CORRECT;
}

return_codes parseOperationValue(const char* const        tree_text   ,
                                 size_t* const            symbol_idx_p,
                                 node_full_value_t* const full_value_p){

    assert(tree_text);
    assert(symbol_idx_p);
    assert(full_value_p);

    full_value_p->node_type = OPERATOR_NODE;

    for(size_t i = 0; i < (sizeof(OPERATORS)/sizeof(OPERATORS[0])); i++){

        if(strncmp(tree_text + *symbol_idx_p, OPERATORS[i].ast_form, strlen(OPERATORS[i].ast_form)) == 0){

            full_value_p->value.operator_code = (operator_codes) OPERATORS[i].code;

            ON_DEBUG_CONSOLE( printf("Detected operation %s\n", OPERATORS[i].txt_form); )

            return RET_CORRECT;

        }
    }

    ON_DEBUG_CONSOLE( printf(RED_COLOR "ERROR: incorrect data in file of tree, in %llu idx incorrect name of operation\n" DEFAULT_COLOR, *symbol_idx_p); )

    return RET_ERROR;
}

void printValueOfNode(FILE* const out_file_p, const node_full_value_t node_full_value){

    assert(out_file_p);

    switch(node_full_value.node_type){

        case CONST_NODE:

            fprintf(out_file_p, "%lg", node_full_value.value.const_value);
            break;

        case OPERATOR_NODE:

            printOperator(out_file_p, node_full_value);
            break;

        case VARIABLE_NODE:

            fprintf(out_file_p, "[");
            printVar(out_file_p, node_full_value);
            fprintf(out_file_p, "]");
            break;
        
        case VAR_IDX_NODE:

            fprintf(out_file_p, "[%d]", node_full_value.value.idx_in_table_of_names);
            break;

        case FUNCTION_NODE:

            fprintf(out_file_p, "%s", node_full_value.value.name);
            break;

        default:

            printf(RED_COLOR "ERROR: incorrect node value type\n" DEFAULT_COLOR);
    }
}