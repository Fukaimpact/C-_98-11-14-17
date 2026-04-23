#include <iostream>
#include <windows.h>

using namespace std;

class student {
public: //结构成员缺省都有public的属性,所以可以不加public.
    //成员变量
    int number;  //学号
    char name[100];  //学生名

private: //私有的
    void func() {  //成员函数(方法)
        number++; 
        return;
    }
};

int main(void)
{
    //二： 类简介: 类也是用户自定义的数据类型
    //已知:
        //(1) 不管是C还是C++,结构都用struct定义
        //(2) 为了方便理解 曾说过:可以把C语言中的结构当成C++中的类,这个说法并不全面 只是为了方便理解
    //那么结构和类到底有什么区别?
        //(2.1) 类这个东西,只在C++中才有这个概念,C中没有类这个概念
        //(2.2) 结构用struct定义,类用class定义
        //在C中 我们定义一个属于该结构的变量我们叫结构变量
        //在C++中 我们定义了一个属于该类的变量 我们叫对象
            //结构变量和对象 都是一块能够存储数据并且具有某种类型的内存空间
        //(2.3) C++中,结构和类极其相似,区别有两点:
            //a) C++结构内部的成员变量以及成员函数 默认的访问权限都是public
                //C++类内部的成员变量以及成员函数 默认的访问权限都是private
            //b) C++结构体继承默认的是public 而C++类的继承默认都是private
        //额外说明:
        //标准C++库里包含大量丰富的类和函数 string:

    system("pause");
    return 0;
}