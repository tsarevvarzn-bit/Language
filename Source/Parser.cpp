#include "..\Headers\Parser.h"

node_t* getG(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* val = getExpression(str, counter_p);

    if(str[*counter_p] != '$'){
        
        printf(RED_COLOR "SYNTAX ERROR: expected $ in %d idx\n" DEFAULT_COLOR, *counter_p);
        printSyntaxError(str, counter_p);

        deleteTree(val);
        return NULL;
    }

    return val;
}

node_t* getExpression(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* left_part = getMulDiv(str, counter_p);

    if(left_part == NULL){

        return NULL;
    }

    node_t* right_part = NULL;

    char symbol = 0;

    while((symbol = str[*counter_p]) == '+' || symbol == '-'){

        (*counter_p)++;

        right_part = getMulDiv(str, counter_p);

        if(symbol == '+'){

            left_part  = createMathOpNode(OP_ADD, left_part, right_part);

        }else{
            
            left_part  = createMathOpNode(OP_SUB, left_part, right_part);
        }
    }

    return left_part;
}

node_t* getMulDiv(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* left_part  = getParenthesis(str, counter_p);

    if(left_part == NULL){

        return NULL;
    }

    node_t* right_part = NULL;

    char symbol = 0;

    while((symbol = str[*counter_p]) == '*' || symbol == '/'){

        (*counter_p)++;

        right_part = getParenthesis(str, counter_p);

        if(symbol == '*'){
            
            left_part = createMathOpNode(OP_MUL, left_part, right_part);

        }else{

            left_part = createMathOpNode(OP_DIV, left_part, right_part);
        }
    }

    return left_part;
}

node_t* getParenthesis(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* val  = NULL;

    if(str[*counter_p] == '('){

        (*counter_p)++;

        val = getExpression(str, counter_p);

        if(str[*counter_p] == ')'){

            (*counter_p)++;

        }else{

            printf(RED_COLOR "SYNTAX ERROR: expected ')' in %d idx\n" DEFAULT_COLOR, *counter_p);
            printSyntaxError(str, counter_p);

            deleteTree(val);
            return NULL;
        }

    }else{

        val = getNumberOrVar(str, counter_p);
    }

    return val;
}

node_t* getNumberOrVar(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    node_t* val = NULL;

    if((val = getNumber(str, counter_p)) != NULL){

        return val;
    }

    if((val = getVar(str, counter_p)) != NULL){

        return val;
    }

    printf(RED_COLOR "SYNTAX ERROR: expected number or var in %d idx\n" DEFAULT_COLOR, *counter_p);
    printSyntaxError(str, counter_p);

    return NULL;
}

node_t* getNumber(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = 0;

    if(str[*counter_p] < '0' || str[*counter_p] > '9'){

        return NULL;
    }

    while(str[*counter_p] >= '0' && str[*counter_p] <= '9'){

        val = val * 10 + (str[*counter_p] - '0');

        (*counter_p)++;
    }

    return createConstNode(val, NULL, NULL);
}

node_t* getVar(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    char name_of_var[MAX_LEN_OF_VAR_NAME + 1] = "";

    if(! isalpha(str[*counter_p])){

        return NULL;
    }

    int i = 0;

    while(isalpha(str[*counter_p]) || isdigit(str[*counter_p])){

        if(i >= MAX_LEN_OF_VAR_NAME){

            printf(RED_COLOR "SYNTAX ERROR: too long name of var (max %d symbols) in %d idx\n" DEFAULT_COLOR, MAX_LEN_OF_VAR_NAME, *counter_p);
            printSyntaxError(str, counter_p);
            return NULL;
        }

        name_of_var[i] = str[*counter_p];
        
        i++;
        (*counter_p)++;
    }

    name_of_var[i] = '\0';

    return createVarNode(name_of_var, NULL, NULL);
}

void printSyntaxError(const char* const str, const int* const counter_p){

    assert(str);
    assert(counter_p);

    printf("\n%s\n", str);

    for(int i = 0; i < *counter_p; i++){

        putchar('_');
    }

    printf(RED_COLOR "^\n\n" DEFAULT_COLOR);
}