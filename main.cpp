#include <bits/stdc++.h>
#include "src/VECTOR.h"
#include "src/SuperString.h"

char* createString(){
    static char str[5]="wang";
    return str;
}
int main()
{
    printf("%s",createString());
    createString()[0]='h';
    printf("%s",createString());
    return 0;
}