#include <iostream> //头文件 没有扩展名
#include <windows.h>

using namespace std;

int main(void)
{
    //C++中,我们不用printf,而是用C++提供的标准库
 ////iosteam库(输入输出流) 什么叫流 : 流就是 一个字符序列

 ////std:cout 基本输出
    std::cout << "hello\n";
    //(1)std:: 命名空间 标准库命名空间
    //(2)cout 发音 c out (console output) "标准输出"对象 我们就认为这个对象是屏幕
        //C语言中 叫结构 C++中叫类
        //C语言中我们定义一个结构变量,我们不叫结构变量,我们叫他对象
    //(3) << : "输出" 运算符 直接扎到cout去了,就表示将 << 右边的值写道 cout 去了
        // << 可以当成函数,有参数,第一个参数就在左边 就是cout对象
        //"hello\n"当成 << 的第二个参数,在 << 右边
    //(4) \n 换行符 跟C语言中一个意思

    int x = 3;
    std::cout << x << "的平方是" << x * x << "\n";
    x++;
    std::cout << x << "的平方是" << x * x << std::endl;
    //
 ////std::endl: 是个模板函数名 相当于函数指针,建议暂时理解成函数
    //能看到std:cout的地方,就能看到std:endl
    //std::endl一般都位于std::cout语句的末尾
    //作用:
    //(1) 输出换行符 \n
    //(2) 强制 刷新 输出缓冲区 , 缓冲区中所有数据 都被系统清楚了
        //输出缓冲区:一段内存.cout输出的时候实际上是往输出缓冲区输出内容
        //那么输出缓冲区什么时候把内容输出到屏幕去的呢?
            //a)缓冲区满了
            //b)程序执行到main的return语句;
            //c)调用了这个std::endl了,能够 强制 刷新 输出缓冲区(把缓冲区的内容往屏幕上写)
            //d)当系统不太繁忙的时候,系统也会查看缓冲区内容,发现新内容也会正常输出到屏幕

    //ostream &std::cout.operator<<();  //<<定义 , <<返回的是一个写入了给定值的cout对象
    std::cout << "hello\n";    //返回的是cout对象

    std::cout << x << "的平方是" << x * x << std::endl;   //等价于
    (std::cout << x) << "的平方是" << x * x << std::endl;   //等价于
    ((std::cout << x) << "的平方是") << x * x << std::endl;   //等价于
    (((std::cout << x) << "的平方是") << x * x) << std::endl;   //等价于

    int i = 3;
    std::cout << i-- << i--;    //2,3(不同编译器有不同结果)
    //避免 在一个表达式中多次的(超过一次的)改变一个变量的值;

 ////std::cin 基本输入
    //cin:  (c in) 这也是个对象,叫标准输入 scanf

    std::cout << "请输入两个数:" << std::endl;
    int value1 = 0, value2 = 0;
    std::cin >> value1 >> value2;
    std::cout << value1 << "和" << value2 << "相加的结果为:" << value1 + value2 << std::endl;
    //(1) cin 也是一个iostream相关对象.叫"标准输入" 大家就理解成键盘
    //(2) >> 是一个"输入"运算符
    //(3) 返回其左侧运算对象作为其计算结果
    std::cin >> value1 >> value2; //相当于
    (std::cin >> value1) >> value2;
    // << 运算符重载

    system("pause");
    return 0;
}