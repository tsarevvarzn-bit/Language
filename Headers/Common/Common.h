#ifndef COMMON_H
#define COMMON_H


#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "Colors.h"

const int LEN_OF_STR_BUFFER     = 500;
const int SYSTEM_CORRECT_RETURN =   0;

const int MAX_LEN_OF_VAR_NAME   =  50;
const int MAX_LEN_OF_FUNC_NAME  =  50;
const int MAX_NUM_OF_VARS       =  50;
const int MAX_NUM_OF_FUNCS      =  10;

const char* const LOG_FILE_NAME    = ".\\Dump\\LogFile.html";

FILE* printError(const char* const str);
FILE* printInLog(const char* const str);

enum return_codes{

    RET_ERROR,
    RET_CORRECT
};

#ifdef DEBUG_VIS

    #define ON_DEBUG_VIS(...) __VA_ARGS__
    #define OFF_DEBUG_VIS(...)

#else

    #define ON_DEBUG_VIS(...)
    #define OFF_DEBUG_VIS(...) __VA_ARGS__

#endif

#ifdef DEBUG_CONSOLE

    #define ON_DEBUG_CONSOLE(...) __VA_ARGS__
    #define OFF_DEBUG_CONSOLE(...)

#else

    #define ON_DEBUG_CONSOLE(...)
    #define OFF_DEBUG_CONSOLE(...) __VA_ARGS__

#endif

#ifdef LOG

    #define ON_LOG(...) __VA_ARGS__
    #define OFF_LOG(...)

#else

    #define ON_LOG(...)
    #define OFF_LOG(...) __VA_ARGS__

#endif

#endif
