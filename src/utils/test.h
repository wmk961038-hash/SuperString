#pragma once

#include <iostream>
#include <string>
#include "SuperString.h"

namespace test
{
    inline void testString()
    {
        std::cout << "=== 开始测试 SuperString 所有功能 ===" << std::endl;
        int passCount = 0;
        const int totalCount = 13;

        std::cout << "\n1. 测试默认构造：";
        SuperString s1;
        if (s1.isEmpty() && s1.length() == 0 && std::string(s1.c_str()).empty())
        {
            std::cout << "测试通过";
            ++passCount;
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
            ++passCount;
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
        const bool idxOk =
            std::string(s3.c_str()) == "tEst" && s3[100] == s3[0];
        if (idxOk)
        {
            std::cout << "\n测试通过（修改后：" << s3.c_str() << "）";
            ++passCount;
        }
        else
        {
            std::cout << "\n测试失败（索引修改/越界处理异常）";
        }

        std::cout << "\n4. 测试拷贝构造：";
        SuperString s4(s3);
        s4[0] = 'T';
        if (std::string(s3.c_str()) == "tEst" &&
            std::string(s4.c_str()) == "TEst")
        {
            std::cout << "测试通过（原串：" << s3.c_str()
                      << "，拷贝串：" << s4.c_str() << "）";
            ++passCount;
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
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（自我赋值/普通赋值异常）";
        }

        std::cout << "\n6. 测试字符串拼接：";
        SuperString s7("Hello");
        SuperString s8("");
        SuperString s9(" World");
        SuperString s10 = s8 + s7;
        SuperString s11 = s7 + s9;
        const bool concatOk =
            std::string(s10.c_str()) == "Hello" &&
            std::string(s11.c_str()) == "Hello World";
        if (concatOk)
        {
            std::cout << "测试通过（空+非空：" << s10.c_str()
                      << "，非空+非空：" << s11.c_str() << "）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（拼接结果异常）";
        }

        std::cout << "\n7. 测试比较运算符：";
        SuperString s12("abc");
        SuperString s13("abc");
        SuperString s14("abd");
        const bool cmpOk = (s12 == s13) && (s12 != s14);
        if (cmpOk)
        {
            std::cout << "测试通过（相同相等、不同不相等）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（比较逻辑异常）";
        }

        std::cout << "\n8. 测试子串截取：";
        SuperString s15("abcdefg");
        SuperString sub1 = s15.substr(2, 3);
        SuperString sub2 = s15.substr(5, 10);
        SuperString sub3 = s15.substr(10, 2);
        const bool substrOk =
            std::string(sub1.c_str()) == "cde" &&
            std::string(sub2.c_str()) == "fg" &&
            sub3.isEmpty();
        if (substrOk)
        {
            std::cout << "测试通过（sub1：" << sub1.c_str()
                      << "，sub2：" << sub2.c_str() << "，sub3：空）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（子串截取异常）";
        }

        std::cout << "\n9. 测试字符查找：";
        const int pos1 = s15.find('d');
        const int pos2 = s15.find('x');
        if (pos1 == 3 && pos2 == -1)
        {
            std::cout << "测试通过（'d'在索引" << pos1 << "，'x'未找到）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（'d'实际：" << pos1
                      << "，'x'实际：" << pos2 << "）";
        }

        std::cout << "\n10. 测试单字符处理：";
        SuperString s16("a");
        SuperString s17("b");
        SuperString s18 = s16 + s17;
        const bool singleOk =
            s16.length() == 1 && std::string(s18.c_str()) == "ab";
        if (singleOk)
        {
            std::cout << "测试通过（单字符：" << s16.c_str()
                      << "，拼接：" << s18.c_str() << "）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（单字符构造/拼接异常）";
        }

        std::cout << "\n11. 测试长字符串构造：";
        char longStr[1001];
        for (int i = 0; i < 1000; ++i)
        {
            longStr[i] = 'A';
        }
        longStr[1000] = '\0';
        SuperString s19(longStr);
        if (s19.length() == 1000 && std::string(s19.c_str()).size() == 1000)
        {
            std::cout << "测试通过（长度：" << s19.length() << "）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（实际长度：" << s19.length() << "）";
        }

        std::cout << "\n12. 测试析构安全性：";
        {
            SuperString s20("temp");
        }
        std::cout << "测试通过（对象离开作用域）";
        ++passCount;

        std::cout << "\n13. 测试 resize(0)：";
        SuperString s21("clear me");
        s21.resize(0);
        if (s21.isEmpty() && s21.length() == 0 &&
            std::string(s21.c_str()).empty())
        {
            std::cout << "测试通过（已清空）";
            ++passCount;
        }
        else
        {
            std::cout << "测试失败（清空后仍有数据）";
        }

        std::cout << "\n\n=== 测试结束 ===" << std::endl;
        std::cout << "总测试项：" << totalCount
                  << "，通过项：" << passCount << std::endl;
        if (passCount == totalCount)
        {
            std::cout << "所有功能测试通过！" << std::endl;
        }
        else
        {
            std::cout << "有 " << (totalCount - passCount)
                      << " 项测试失败，请检查代码！" << std::endl;
        }
    }
}
