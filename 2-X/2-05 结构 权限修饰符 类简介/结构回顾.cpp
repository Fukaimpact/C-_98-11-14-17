#include <iostream>
#include <Windows.h>

using namespace std;

struct student {
    int number;  //学号
    char name[100];  //学生名
    void func() {  //成员函数
        number++;
        return;
    }
};

//void func(student tmpstu) //形参用结构变量  //效率低,因为 实参传递给形参时发生了内存内容的一个拷贝
void func(student& tmpstu)  //形参变成了引用
{
    tmpstu.number = 2000;
    strcpy_s(tmpstu.name, sizeof(tmpstu.name), "who");
    return;
}

void pfunc(student* ptmpstu) //用指向结构体的指针做函数参数
{
    ptmpstu->number = 2000;  //->指向运算符
    strcpy_s(ptmpstu->name, sizeof(ptmpstu->name), "who");
    return;
}

int main(void)
{
    //一： 结构回顾
    //结构: 自定义的结构类型
    student student1;  //定义结构变量 这里可以省略struct,直接用结构名student
    student1.number = 1001;

    strcpy_s(student1.name, sizeof(student1.name), "zhangsan");
    cout << student1.number << endl;
    cout << student1.name << endl;

    student1.func();  //调用成员函数

    func(student1);

    //用指向结构体的指针做函数参数
    pfunc(&student1);

    cout << student1.number << endl; //值没有被函数改变
    cout << student1.name << endl;  //值没有被函数改变

    //C++中的结构和C中的结构有什么区别呢?
    //C++中的结构除具备了C中结构的所有功能外,还添加了很多扩展功能,其中最突出的扩展功能之一就是:
    //C++中的结构不仅仅有成员变量,还可以在其中定义 成员函数（方法） 

    system("pause");
    return 0;
}