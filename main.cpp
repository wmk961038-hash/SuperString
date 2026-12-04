#include <bits/stdc++.h>
#include "src/VECTOR.h"
#include "src/SuperString.h"
int main()
{
    SuperString str1("hello");
    SuperString str2=str1.substr(0,3);
    str2.printInfo();
}