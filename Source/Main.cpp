#include "..\Headers\Main.h"

int main(){

    const char* const str = "10+4*2+3";

    int counter = 0;

    int result = getG(str, &counter);

    printf("Result: %d", result);
}

int getG(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = getE(str, counter_p);

    if(str[*counter_p] == '$'){

        printf("Correct end of parsing by getG\n");
    }

    return val;
}

int getE(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = getT(str, counter_p);

    while(str[*counter_p] == '+'){

        (*counter_p)++;

        val += getT(str, counter_p);
    }

    printf("getE result: %d\n", val);

    return val;
}

int getT(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = getN(str, counter_p);

    while(str[*counter_p] == '*'){

        (*counter_p)++;

        val *= getN(str, counter_p);
    }
    printf("getT result: %d\n", val);

    return val;
}

int getN(const char* const str, int* const counter_p){

    assert(str);
    assert(counter_p);

    int val = 0;

    while(str[*counter_p] >= '0' && str[*counter_p] <= '9'){


        val = val*10 + (str[*counter_p] - '0');

        (*counter_p)++;
    }

    printf("getN result: %d\n", val);

    return val;
}
