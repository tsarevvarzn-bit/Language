#include "..\..\Headers\Common\Common.h"

FILE* printError(const char* const str){

    printf(RED_COLOR "%s" DEFAULT_COLOR, str);
    
    return printInLog(str);
}

FILE* printInLog(const char* const str){

    static FILE* log_p = NULL;

    if(log_p == NULL){

        log_p = fopen(LOG_FILE_NAME, "w");
    }

    fprintf(log_p, "%s", str);

    return log_p;
}