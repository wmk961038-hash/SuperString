#include <bits/stdc++.h>
#include "src/VECTOR.h"
#include "src/SuperString.h"
int main()
{
    std::cout << "\n1. 测试默认构造：";
    SuperString s1;
    if (s1.isEmpty() && s1.length() == 0 && std::string(s1.c_str()).empty())
    {
        std::cout << "测试通过";
    }
    else
    {
        std::cout << "测试失败（预期空串，实际：" << s1.c_str() << "）";
    }

    std::cout << "\n2. 测试常量构造（中文字符）：";
    SuperString s2("自定义字符串");
    if (std::string(s2.c_str()) == "自定义字符串")
    {
        std::cout << "测试通过（内容：" << s2.c_str() << "）";
    }
    else
    {
        std::cout << "测试失败（预期“自定义字符串”，实际：" << s2.c_str() << "）";
    }

    std::cout << "\n3. 测试索引访问：";
    SuperString s3("test");
    const SuperString s33("test");
    std::cout << "\nconst 对象索引 s33[1] = " << s33[1];
    s3[1] = 'E';
    if (s3[1] == 'E')
    {
        std::cout << "\n测试通过（修改后：" << s3.c_str() << "）";
    }
    else
    {
        std::cout << "\n测试失败（索引修改）";
    }

    std::cout << "\n4. 测试拷贝构造：";
    SuperString s4(s3);
    s4[0] = 'T';
    if (std::string(s3.c_str()) == "tEst" &&
        std::string(s4.c_str()) == "TEst")
    {
        std::cout << "测试通过（原串：" << s3.c_str()
                  << "，拷贝串：" << s4.c_str() << "）";
    }
    else
    {
        std::cout << "测试失败（拷贝后内存未独立）";
    }
    std::cout << "\n5. 测试赋值运算符：";
    SuperString s5("old");
    SuperString s6;
    s5 = s5;
    s6 = s5;
    s6[0] = 'N';
    const bool assignOk =
        std::string(s5.c_str()) == "old" &&
        std::string(s6.c_str()) == "Nld";
    if (assignOk)
    {
        std::cout << "测试通过（原串：" << s5.c_str()
                  << "，赋值串：" << s6.c_str() << "）";
    }
    else
    {
        std::cout << "测试失败（自我赋值/普通赋值异常）";
    }
    return 0;
}