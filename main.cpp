#include <bits/stdc++.h>
#include "src/entities/SuperString.h"
#include "src/utils/test.h"
int main()
{
    // test::testString();
    SuperString str("hello");
    std::string hello="hello";
    const char* newpdata=hello.c_str();
    str.setpdata(newpdata,3,10);
    str.printInfo();
}