#include "..\..\Headers\Frontend\MainFrontend.h"

int main(const int argc, const char* * argv){

    if(argc != 2){

        printf(RED_COLOR "ERROR: enter the name of file with code in first CMD argument\n" DEFAULT_COLOR);
        return errno;
    }

    char* txt = getTxtFromFile(argv[1]);

    tokens_array_t tokens_array = splitOnTokens(txt);

    if(tokens_array.num_of_tokens <= 0 || tokens_array.first_token_p == NULL){

        printf("Incorrect tokenization\n");
        return errno;
    }

    // printf("1\n");

    visListOfTokens(tokens_array);

    // printf("2\n");

    ast_t result = getG(tokens_array, txt);

    free(txt);

    visualizeTree(result.root_p);

    printTreeInFile(result, "AST_after_frontend.txt");

    

    // printCommandsTreeInAsmFile(result, "TestAsm.txt");
}

char* getTxtFromFile(const char* const name_of_file){

    assert(name_of_file);

    int descr = open(name_of_file, O_RDONLY | _O_BINARY);

    if(descr == EOF){

        printf(RED_COLOR "ERROR: can't open file with name: %s\n" DEFAULT_COLOR, name_of_file);
        return NULL;
    }
    struct stat file_stats = {};
    fstat(descr, &file_stats);

    if(file_stats.st_size > MAX_CODE_LEN){

        printf(RED_COLOR "ERROR: your file is too big! Max code length in symbols: %d\n" DEFAULT_COLOR, MAX_CODE_LEN);
        return NULL;
    }

    char* txt = (char*) calloc(sizeof(char), file_stats.st_size + 1);

    if(txt == NULL){

        printf(RED_COLOR "ERROR: can't allocate memory to read input file\n" DEFAULT_COLOR);
        return NULL;
    }

    read(descr, txt, file_stats.st_size);

    printf("Size of file: %lu, prelast: %c last elem: %c, end: %c", file_stats.st_size, txt[file_stats.st_size - 2],
        txt[file_stats.st_size - 1], txt[file_stats.st_size]);
    txt[file_stats.st_size] = '\0';

    printf("Txt: %s", txt);

    return txt;
}
