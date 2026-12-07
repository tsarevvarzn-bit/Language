#include "..\Headers\Parser.h"

int getG(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = getExpression(str, counter_p);

    if(str[*counter_p] == '$'){

        printf("Correct end of parsing by getG\n");

    }else{

        printf("Syntax error on %d\n", *counter_p);
    }

    return val;
}

int getExpression(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = getMulDiv(str, counter_p);

    char symbol = 0;

    while((symbol = str[*counter_p]) == '+' || symbol == '-'){

        (*counter_p)++;

        if(symbol == '+'){

            val += getMulDiv(str, counter_p);

        }else{

            val -= getMulDiv(str, counter_p);
        }
    }

    printf("getExpression result: %d\n", val);

    return val;
}

int getMulDiv(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = getParenthesis(str, counter_p);

    char symbol = 0;

    while((symbol = str[*counter_p]) == '*' || symbol == '/'){

        (*counter_p)++;

        if(symbol == '*'){

            val *= getParenthesis(str, counter_p);

        }else{

            val /= getParenthesis(str, counter_p);
        }
    }

    printf("getMulDiv result: %d\n", val);

    return val;
}

int getParenthesis(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = 0;

    if(str[*counter_p] == '('){

        (*counter_p)++;

        val = getExpression(str, counter_p);

        if(str[*counter_p] == ')'){

            (*counter_p)++;

        }else{

            printf("ERROR: expected ')' in %d symbol", *counter_p);
        }

    }else{

        val = getNumber(str, counter_p);
    }

    return val;
}

int getNumber(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = 0;

    while(str[*counter_p] >= '0' && str[*counter_p] <= '9'){

        val = val*10 + (str[*counter_p] - '0');

        (*counter_p)++;
    }

    printf("getNumber result: %d\n", val);

    return val;
}