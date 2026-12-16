#include "..\Headers\Main.h"

int main(){

    const char* const str1 = "(10+valueOfNode)*  24.27 *5+3.79   +    99-     10-7 * 4 / (3.32)";
    const char* const str2 = "double x = 10; double y_speed = 34.2-x;";

    token_t* zero_token_p = splitOnTokens(str2);

    visListOfTokens(zero_token_p);

    node_t* result = getG(str2, zero_token_p);

    visualizeTree(result);
}
