#include <iostream>
#include <windows.h>

using namespace std;

struct student {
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
    //二： public和private权限修饰符： public(公有),private(私有),protected(保护)
    //public: 公共的意思,用这个修饰符修饰 结构/类中的成员变量/成员函数,就可以被外界访问.
      //一般我们需要能够被外界访问的东西,就定义为public.就好像是该类的外部接口一样.
    //private: 私有的意思,用这个修饰符修饰 结构/类中的成员变量/成员函数,只有被内部定义的成员函数才能使用
    student student1;
    strcpy_s(student1.name, sizeof(student1.name), "zhangsan");
    student1.number = 1001; //公有可以调用
    student1.func(); //私有不可调用 

    system("pause");
    return 0;
}