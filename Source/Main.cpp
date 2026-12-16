#include "..\Headers\Main.h"

int main(const int argc, const char* * argv){

    // const char* const str1 = "(10+valueOfNode)*  24.27 *5+3.79   +    99-     10-7 * 4 / (3.32)";
    // const char* const str2 = "double x = 10; double y_speed = 34.2-x;";

    const char* const txt = getTxtFromFile(argv[1]);

    token_t* zero_token_p = splitOnTokens(txt);

    visListOfTokens(zero_token_p);

    node_t* result = getG(txt, zero_token_p);

    visualizeTree(result);
}

const char* const getTxtFromFile(const char* const name_of_file){

    assert(name_of_file);

    int descr = open(name_of_file, O_RDONLY);
    struct stat file_stats = {};
    fstat(descr, &file_stats);

    if(file_stats.st_size > MAX_CODE_LEN){

        printf(RED_COLOR "ERROR: your file is too big! Max code length in symbols: %d\n" DEFAULT_COLOR, MAX_CODE_LEN);
        return NULL;
    }

    char* txt = (char*) calloc(sizeof(char), file_stats.st_size);

    if(txt == NULL){

        printf(RED_COLOR "ERROR: can't allocate memory to read input file\n" DEFAULT_COLOR);
        return NULL;
    }

    read(descr, txt, MAX_CODE_LEN);

    return txt;
}
