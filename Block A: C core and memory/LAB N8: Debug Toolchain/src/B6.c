#include <stdio.h>

int main(void){
    int x;

    if(x>108) { /*(Uninitialized read affecting a branch)*/
        printf("x is greater than 108\n");
    } else {
        printf("x is less than or equal to 108\n");
    }
    return 0;
}