#include <stdio.h>
#include <iostream>
#include <windows.h>

#include "namespace-head.h"

using namespace std;

namespace zhangsan
{
    void radius()
    {
        printf("张三的radius");
    }
}

using namespace lisi; // 使用lisi命名空间
using namespace zhangsan;

//int main(void)
//{
//    // 命名空间概念简介
//    //同名实体：同名函数，同名的变量，同名的类定义
//    //命名空间 就是为了防止名字冲突而引用的一种机制
//    //系统中可以定义多个命名空间 每个空间都有自己的名字,不可以重名
//    //就可以把这个明明空间看成一个作用域 我们在这个命名空间里定义函数,跟你另外一个命名空间里定义函数,即使重名,也互不影响
//    // (1) / 命名空间的定义:
//    //namespace 命名空间名
//    //{
//    //    //.....
//    //}
//    // (2) / 命名空间的定义可以不连续，甚至可以写在多个文件中。如果你以往没有定义这个命名空间，
//        //那么"namesapce 命名空间"这种写法 就相当于定义了一个命名空间,如果以往你已经定义了这个命名空间,
//        //那么"namesapce 命名空间"这种写法 就相当于打开已经存在的命名空间 并为其添加新成员的声明
//    // (3) / 外界如何访问这个 某个命名空间中的radius()函数呢 ?
//        //格式: 命名空间名::实体名                   -------其中这"::"叫"作用域运算符"
//        //zhangsan::radius();
//
//    zhangsan::radius();
//    std::cout << "\n";
//    lisi::radius();
//    std::cout << "\n";
//    radius2();//使用lisi命名空间后
//    std::cout << "\n";
//
//    system("pause");
//
//    return 0;
//}