#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
	// 一 隐式类型转换 系统自动进行,不需要程序开发人员接入
	int a = 10 + 45.6;  // 45.6隐式转换为int类型,小数部分被截断
	double b = 3 + 48.6; 

	// 二 显式类型转换（强制类型转换）
	// int k = 5 % 3.2;  // 语法错误,不能对不同类型进行取模运算
	int k = 5 % (int)3.2;  // C风格强制类型转换
	int k = 5 % int(3.2);  //函数风格的轻质类型转换(C风格强制类型转换)

	// C++强制类型转换分为4种：
	// 这四种强制类型转换,分别用于不同的目的,每一个都有一个不同的名字,
	// 提供四种类的目的:提供更丰富的含义和功能,更好的类型检查机制,更好的代码可读性.
	// a) static_cast
	// b) dynamic_cast
	// c) const_cast
	// d) reinterpret_cast
	// 这四种强制类型转换被称呼为:命名的强制类型转换
	// 通用形式
	// 强制类型转换名<type>(express)
	// 强制类型转换名:static_cast,dynamic_cast,const_cast,reinterpret_cast
	// type:目标类型
	// express:要转换的表达式
	// (2.1)static_cast:静态转换,就是"正常转换",编译时进行类型检查
			// 代码中要保持转换的安全性和正确性,static_cast含义跟c语言中的轻质类型转换差不多
			// c风格的强制类型转换,以及编译器能够进行的隐式类型转化,都可以用static_cast类显示完成
	// 可用于:
	
	// a) 相关类型转换,比如整型和实型之间的转换:
	double f = 3.5;
	int i = (int)f;  // c风格强制类型转换
	int i2 = static_cast<int>(f);  // static_cast类型转换

	// b) 后续学习类的时候 子类转换成父类类型，也能用static_cast
	class A {};
	class B : public A {};
	B bb;
	A aa = static_cast<A>(bb); // 子类转换成父类类型
	B bb2 = static_cast<B>(aa); // 父类转换成子类类型(不安全)

	// c) void* 指针和其他类型指针之间的转换,void*: 无类型指针：可以指向任何类型指针（万能指针）
	int i = 10;
	int *p = &i;
	void *pv = static_cast<void*>(p); // int* 转换成 void*
	int* db = static_cast<int*>(pv); // void* 转换成 int*

	// 不能用于指针类型之间的转换，比如:int * 转换成 double*,float*转double*等
	double f = 100.0f;
	double* pd = &f;
	int* pi = static_cast<int*>(pd); // 错误，不能用于指针类型之间的转换
	float* pf = static_cast<float*>(pd); // 错误，不能用于指针类型之间的转换

	// (2.2) dynamic_cast:动态转换,主要用于 运行时类型识别和检查 
		    // 主要用来处理 父类型和子类型之间的转换（父类型指针指向子类型对象，然后用dynamic_cast把父指针类型往子指针类型转）
			// 详情见第三章 第十节

	// (2.3) const_cast:常量转换,用于去除对象的const属性
			// 只能用于指针和引用类型的const属性去除
			// 编译时就会进行类型转换
	const int ai = 90;
	int ai2 = const_cast<int>(ai); // 错误，ai不是指针或引用类型
	const int* p = &ai;
	int* pai2 = const_cast<int*>(p); // 正确，去除const属性
	*pai2 = 100; // 修改了ai的值，未定义行为,不要这么干
	cout << "ai=" << ai << endl; // ai的值未定义
	cout << "*p=" << *p << endl; // *p的值未定义
	
	int i = 10;
	double d = const_cast<double>(i); // 错误，i不是指针或引用类型

	// (2.4) reinterpret_cast:重新解释转换(将操作数内容解释为另一种不同的类型[能把操作数的类型都转了]),用于不同类型指针之间的转换
			// 重新解释表达式的比特位模式,不进行任何实际的数据转换
			// 编译时进行类型转换
			// 主要用于不同类型指针之间的转换
			// 处理无关类型之间的转换,也就是两个转换类型之间没有任何继承关系.可以随便转
			// 常用于如下两种转换:
			// a) 将一个整形(地址)转换成指针,一种类型指针转换成另一种指针,按照转换后的内容重新解释内存中的内容
			// b) 将一个指针转换成整形(地址)
	int i = 65;
	int* pi = &i;
	int* p2 = reinterpret_cast<int *>(&pi); 
	char* pc = reinterpret_cast<char*>(pi); // int* 转换成 char*

	void* povid = reinterpret_cast<void*>(pi); // int* 转换成 void*
	int* pi2 = reinterpret_cast<int*>(povid); // void* 转换成 int*

	// 被认为是危险的类型转换，随便转,编译器都不会报错,但是运行时可能会出错
	int ivl = 100;
	long long lvl = 8898899400; //8字节 十六进制 2 126A 6dc8
	int* piv1 = (int*)ivl; // c语言风格
	int* piv2 = reinterpret_cast<int*>(lvl); // reinterpret_cast风格
	piv2 = reinterpret_cast<int*>(lvl); // 0x 126A 6dc8 //把前面的2丢了 因为piv2是4字节
	long long ne = reinterpret_cast<long long>(piv2); //308964808 = 0x126A 6dc8 

	// 总结 ：
	// 1) 强制类型转换,不建议使用.强制类型转换能够抑制编译器报错
	// 2) 学习目的:认识转换符 方便阅读别人代码
	// 3) reinterpret_cast 危险,使用const_cast意味着设计缺陷.
	// 4) 一般static_cast和reinterpret_cast用的比较多


	return 0;
}