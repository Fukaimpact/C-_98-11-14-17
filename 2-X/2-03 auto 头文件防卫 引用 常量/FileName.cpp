#include <iostream> //头文件 没有扩展名
#include <windows.h>

#include "head1.h"
#include "head2.h" //防卫式声明 防止重复包含

using namespace std;

void func(int& ta, int& tb) { //引用作为函数参数传递
	ta = 10; //改变这个引用的值 会改变实参的值
	tb = 20;
}

constexpr int constExperfunc() {
	int x = 10;
	// int y; //错误 常量表达式函数中 不能有未初始化的变量
	for (int i = 0; i < x; i++) {
		//cout << i << endl; //错误 
	} 

	return 10;
}

int main(void)
{
//// 一 局部变量及初始化
    // 1 随时用到随时定义
    for (int i = 0; i < 10; i++) {
        cout << i << endl;
    }

	// 2 变量初始化
    int a = 5;
	int b{ 10 }; //C++11列表初始化
    int c = { 15 }; //等号 可有可无

	// 3 数组初始化
	int abc[]{ 1,2,3,4,5 }; //C++11列表初始化
    cout << abc[2] << endl;

	// 4 初始化的区别
	int d = 3.5f; //隐式类型转换 float->int 小数部分被截断
    //int D{ 3.5f }; //无法编译成功

////二 auto：变量的自动类型推导
	//auto可以在声明变量的时候根据变量初始值的类型自动为此变量选择匹配的类型（声明时要赋予初值）
	//auto自动类型推断发生在编译阶段 所以使用auto不会影响程序的运行效率
	auto bvalue = true; //bool
	auto ivalue = 123; //int
	auto fvalue = 3.14f; //float
	auto dvalue = 2.71828; //double
	auto cvalue = 'A'; //char

////三 头文件防卫式声明
	cout << "g_globalh1=" << g_globalh1 << endl;
	cout << "g_globalh2=" << g_globalh2 << endl;

	//#ifdef,ifndef 条件编译
	//#ifndef _HEAD1_H_ //如果没有定义_HEAD1_H_ 则编译下面的代码
		//程序段
	//#endif

////四 引用
	//引用是某个变量的别名  一般用&表示 起别名后 这变量就可以通过两个名字来访问
	int var = 10;
	int &refVar = var; //refVar是var的引用
			//定义引用 并不额外占用内存，
			//引用必须在定义时进行初始化，且一旦初始化后就不能再引用其他变量
	cout << "var=" << var << endl;
	cout << "refVar=" << refVar << endl;

	// int &refVar2 = 10; //错误 引用必须引用一个变量或对象 不能是常量或字面值
	// float &refVar3 = var; //错误 类型要相同
	
	int ta = 13;
	int tb = 17;
	cout << "ta=" << ta << ",tb=" << tb << endl;
	func(ta, tb); //引用作为函数参数传递
	cout << "ta=" << ta << ",tb=" << tb << endl;

////五 常量:不变的量
	//const 修饰的变量 其值在程序运行过程中不能被改变
	const int constVar = 100; //一种承诺 表示这个变量的值不会被改变(命名常量)
	//constVar = 200; //错误 不能改变const修饰的变量的值
	int &refConstVar = (int &)constVar; 
	refConstVar = 200; //通过引用改变const变量的值 (不推荐)
	cout << "constVar=" << constVar << endl;		//100
	cout << "refConstVar=" << refConstVar << endl;	//200


	//constexpr 关键字 c++11引入的 用于修饰常量表达式 在编译阶段求值 肯定能提升性能
	constexpr int constExprVar = 300; //必须在定义时初始化

	constexpr int constExperVar2 = constExperfunc(); //函数返回值必须在编译阶段能求出
	int Var2 = constExperfunc();

	cout << "constExprVar=" << constExprVar << endl;
	int& refConstExprVar = (int&)constExprVar;
	refConstExprVar = 400; //通过引用改变const变量的值 (不推荐)
	cout << "constExprVar=" << constExprVar << endl;		//300
	cout << "refConstExprVar=" << refConstExprVar << endl;	//400

	if(constExprVar == refConstExprVar)
		cout << "same" << endl;//不会相等 编译器里看起来相同 但内存中是两个不同的变量


    system("pause");
    return 0;
}