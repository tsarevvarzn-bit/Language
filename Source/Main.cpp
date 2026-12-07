#include "..\Headers\Main.h"

int main(){

    const char* const str = "(10+4)*2+3*(10-7)$";

    int counter = 0;

    node_t* result = getG(str, &counter);

    printf("Result: %d", result);
}