#include "..\Headers\Main.h"

int main(){

    const char* const str = "(10+valueOfNode)*2*5+3*(10-7)$";

    token_t* zero_token_p = splitOnTokens(str);

    visualizeListOfTokens(zero_token_p);

    // int counter = 0;

    // node_t* result = getG(str, &counter);

    // visualizeTree(result);
}


