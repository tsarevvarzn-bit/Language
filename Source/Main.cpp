#include "..\Headers\Main.h"

int main(){

    const char* const str = "(10+valueOfNode)*  24.27 *5+3.79      +    9+       (10-7)";

    token_t* zero_token_p = splitOnTokens(str);

    visListOfTokens(zero_token_p);

    node_t* result = getG(str, zero_token_p);

    visualizeTree(result);
}


