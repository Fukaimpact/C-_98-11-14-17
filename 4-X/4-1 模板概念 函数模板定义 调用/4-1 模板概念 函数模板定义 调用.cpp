// 4-1 模板概念 函数模板定义 调用.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>

using namespace std;

//int funcadd(int a, int b) {
//	int addhe = a + b;
//	return addhe;
//}
//
//double funcadd(double a, double b) {
//	int addhe = a + b;
//	return addhe;
//}

// 函数模板 (公式/样板)
//template<typename T>
//T funcadd(T a, T b) {
//	T addhe = a + b;
//	return addhe;
//}
// (1) 模板定义使用template关键开头的,后边跟<>,<>里边叫模板参数列表(模板实参),
	// 如果模板参数列表里有多个参数,需要用逗号分隔开
	// <>里必须至少有一个模板参数,模板参数前面有个typename/class(不是用来定义类的)关键字
	// template<typename T> 这种写法是最常见的,我们也可以写成 template<class T> 这种写法,两者没有任何区别,完全等价
	// 如果模板参数列表里边有多个模板参数,我们可以这样写: template<typename T1, typename T2>


int main() {
	// 一 概述
	// vector   :vector<int> 

	// 几句话:
	// (1) 所谓泛型编程 是以独立于任何特定类型的方式编写代码.
		// 使用泛型编程时,我们需要提供具体程序实例所操作的类习惯或者值;
	// (2) 模板是泛型编程的基础.模板是篡改金类或者函数的蓝图或者公式.
		// 我们给这些蓝图或者公式提供足够的信息,让这些蓝图或者公式真正的转变具体的类或者函数,这种转变发生在编译时
	// (3) 模板支持将类型作为参数的程序设计方式,从而实现了对泛型程序设计的直接支持.
		// 也就是说,c++模板极致允许 在定义类,函数时将类型作为参数

	// 模板一般分为 函数模板 和 类模板 .

	// 二 函数模板的定义
	
	cout << "hello" << endl;







}