#include <iostream>
#include <windows.h>
using namespace std;

#include "student.h"

int main(void)
{
    //二： 类的组织, 书写规范:
    //类的定义代码会放在一个.h头文件中,头文件名可以跟类名相同,student.h
    //类的具体实现代码,放在一个.cpp文件中,student.cpp

    student student1;
    student1.name;

    system("pause");
    return 0;
}