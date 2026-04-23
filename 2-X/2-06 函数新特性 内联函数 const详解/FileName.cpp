#include <iostream>
#include <windows.h>
using namespace std;

// 一 函数回顾与后置返回类型

void func1(int, int);//函数声明（函数原型）；
void func2(int a, int b)//函数定义
{
    return;
}

//auto :变量自动类型推断
auto func3(int a, int b) -> void; //函数声明(后置返回类型)
auto func3(int a, int b) -> void //函数定义
{
    return;
}
// 二 内联函数

inline int myfunc(int testv)  //函数定义前加inline,这个普通函数就变成内联函数了
{
    return 1;
}

// 三 函数杂糅用法总结

void funca()
{

}

void funcb()
{
    return;         //可以
    return funca(); //也可以
}

int* myfunc()
{
    int tmpvalue = 9;
    return &tmpvalue;  //这不可以,因为函数执行完毕后,tmpvalue这段内存被系统回收,你不能够再使用
}
//可更改为
    // int tmpvalue = 9;
    // int *myfunc()
    // {
    //  return &tmpvalue;
    // }

int& myfunc_()
{
    int tmpvalue = 9;
    cout << &tmpvalue << endl;
    return tmpvalue;//一个巨大隐患
}

int myfunc__(void)
{
    return 1;
}

int a();
int b();
int c();

struct student { int num; }; //定义一个结构
void fs(student& stu) //传引用,效率更高
{                      //防止只拷贝,降低效率
    stu.num = 100;
}

void fa(const int i)
{

}
void fa(int i)
{

}
void fa(float i)
{

}
void fa(int i, int j)
{

}


constexpr int mf()
{
    //..要写的特别简单
}


// 五 函数形参中带const


struct student { int num; }; //定义一个结构

//void fs(const student &stu) //学习这种在形参中增加const的写法的习惯
void fs(student& stu)
{
    //stu.num = 1000;
}

void fs2(const int i)
{
    //i = 100;
}

//void func2(int &a) //引用,必须要绑定一个实际内存
void func2(const int& a) //这样写就可以传常量了
{
    return;
}


int main(void)
{
//// 一.函数回顾与后置返回类型
    //函数定义中，形参如果在函数体内用不到的话，则可以不给形参变量名字，只给其类型。
    //函数声明时,可以只有形参类型,没有形参名
    //把函数返回类型放到函数名字之前,这种写法,交前置返回类型
    //C++11中,后置返回类型.就是在函数声明和定义中,把返回类型写在函数类型列表之后
        //前面放auto,表示函数返回类型放到函数列表之后,而放到参数列表之后的返回类型是通过->开始的
    func1(12, 13); 

///// 二.内联函数: 在函数定义前增加了关键字 inline ,导致该函数变成内联函数
    //函数体很小,调用有很频繁的这种函数.咱们引入inline(内联函数)
    //(1) inline 影响编译器,在编译阶段对inline这种函数进行处理 
    //!!!系统尝试将调用该函数的动作替换为函数本体!!!.通过这种方式,来提升性能
    int ab = myfunc(5);  //int abc = 1;
    //(2)inline只是我们开发者对编译器的一个建议,编译器可以尝试去做,也可以不去做,这取决于编译器的诊断功能
    //也就是说 决定权在编译器 我们控制不了.
    //(3)内联函数定义就要放在头文件中.这样需要用到这个内联函数的.cpp文件都能够通过#include把这个内联函数的源代码#include进来
        //以便找到这个函数的本体源代码并尝试将该函数的调用替换为函数体内的语句

    //优缺点: 
    //代码膨胀的问题;所以内联函数的函数体尽量要小.

    //注意:各种编译器对inline的处理各不相同.inline 函数尽可能简单,代码尽可能少.循环 分支 递归调用尽量不要出现在inline函数中。
      //否则的话,编译器很可能因为你写这些代码的原因决绝让这个函数成为一个inline函数.
    //constexpr函数 可以看成是更严格的一种内联函数
    //#define宏展开也类似于inline,

//// 三.函数杂合用法总结
    //(1) 函数返回类型为void,表示函数不返回任何类型.但是我们可以调用一个 返回类型是void 的函数,让它作为另一个返回类型是void的函数的返回值
    //(2)函数返回指针和返回引用的情况

    int *p = myfunc();
    *p = 6;//你往一个不属于你的地址写了数字

    int &k = myfunc_();
    cout << &k << endl;
    k = 10;   //往一个不属于你的地址写了数字

    int k = myfunc_();//用整型变量接,可以
    cout << &k << endl;//地址不一样
    k = 10;//安全

    //(3) 没有形参可以保持形参列表为空(),或者int myfunc(void)
    //(4) 如果一个函数我们如果不调用的话,则该函数可以只有声明部分,没有调用部分.
    //(5) 普通函数,定义只能定义一次(定义放在.cpp文件中),声明可以声明多次.
          //一般函数定义.cpp文件会#include自己的函数声明文件(.h)
    //(6) void func(int &ta, int &tb),在c++中,更习惯用引用类型的形参来取代指针类型的形参
          //提倡在C++中 多使用引用类型的形参
    student abc;
    abc.num = 100;
    fs(abc);
    cout << abc.num << endl;

    //(7) C++ 中，函数允许重名，但是形参列表的参数类型后者数量应该有明显的区别

//// 四 const char * ,char const * ,char * const 三者的区别
    // const int abc = 12;
    // char *p; //const混用；
    // //4.1 const char *p
    // char str[] = "I Love China!";
    // const char *p;//p指向的东西不能通过p来修改(p所指向的目标,那个目标中的内容不能通过p来改变)
    // p = str;
    // *p = 'Y';//语法错误
    // p++;
    // str[0] = 'Y'; //这个OK

    // //char const * 等价于 const char *p;

    char str[] = "I Love China!";
    char* const p = str;  //定义的时候必须初始化
    //p一旦指向了一个东西之后,就不可以再指向其他东西了
    p++; //不可以,p一旦指向了一个东西之后,就不可以再指向其他东西了
    *p = 'Y'; //但可以修改p指向的目标中的内容

    char const* const p = str; //p的指向也不能改变,p指向的内容也不能通过p来改变.
    //一
    int i = 100;
    const int& a = i; //代表a的内容不能通过a自己来修改.
    i = 100;
    a = 500;//不合法

    int& b = 31; //错误的
    const int& b = 31;  //b现在是一个常量属性
    //分配了内存的;
    b = 45; //不可以 错误

//// 五 函数形参中带const

    //把形参写成const 的形式有很多好处
    //(1) 可以防止你无意中修改了形参值导致实参值被无意修改.
    //(2) 实参类型可以更灵活.

    student abc;
    abc.num = 100;
    fs(abc);
    cout << abc.num << endl;
    const student& def = abc;
    fs(def);
    student& hij = abc;
    fs(hij);

    int aaa = 10;
    func2(aaa);
    func2(12);

    system("pause");
    return 0;
}