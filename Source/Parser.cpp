#include "..\Headers\Parser.h"

node_t* getG(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* val = getExpression(str, counter_p);

    if(str[*counter_p] == '$'){

        printf("Correct end of parsing by getG\n");

    }else{

        printf("Syntax error on %d\n", *counter_p);
    }

    return val;
}

node_t* getExpression(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* left_part = getMulDiv(str, counter_p);
    node_t* right_part = NULL;

    char symbol = 0;

    while((symbol = str[*counter_p]) == '+' || symbol == '-'){

        (*counter_p)++;

        right_part = getMulDiv(str, counter_p);

        if(symbol == '+'){

            left_part  = createOpNode(OP_ADD, left_part, right_part);

        }else{
            
            left_part  = createOpNode(OP_SUB, left_part, right_part);
        }
    }

    ON_DEBUG_CONSOLE(printf("getExpression result: %p\n", left_part);)

    return left_part;
}

node_t* getMulDiv(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* left_part  = getParenthesis(str, counter_p);
    node_t* right_part = NULL;

    char symbol = 0;

    while((symbol = str[*counter_p]) == '*' || symbol == '/'){

        (*counter_p)++;

        right_part = getParenthesis(str, counter_p);

        if(symbol == '*'){
            
            left_part = createOpNode(OP_MUL, left_part, right_part);

        }else{

            left_part = createOpNode(OP_DIV, left_part, right_part);
        }
    }

    return left_part;
}

node_t* getParenthesis(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* value  = NULL;

    if(str[*counter_p] == '('){

        (*counter_p)++;

        value = getExpression(str, counter_p);

        if(str[*counter_p] == ')'){

            (*counter_p)++;

        }else{

            printf("ERROR: expected ')' in %d symbol", *counter_p);
        }

    }else{

        value = getNumber(str, counter_p);
    }

    return value;
}

node_t* getNumber(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = 0;

    while(str[*counter_p] >= '0' && str[*counter_p] <= '9'){

        val = val*10 + (str[*counter_p] - '0');

        (*counter_p)++;
    }

    printf("getNumber result: %d\n", val);

    return createConstNode(val, NULL, NULL);
}