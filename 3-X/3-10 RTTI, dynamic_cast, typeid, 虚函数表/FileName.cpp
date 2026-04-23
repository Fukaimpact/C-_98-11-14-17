#include <iostream>

using namespace std;

#include "Human-10.h"
#include "Man-10.h"
#include "Women-10.h"

int main(){
	// 一: RTTI: Run-Time Type Information 运行时类型识别;
	// 通过运行时类型识别,程序能够使用基类的指针或引用来检查这些指针或者引用所指的对象的实际派生类型;
	
	/*Human* phuman = new Man;
	Human& q = *phuman; */// *phuman表示指针phuman所指的对象
	
	// RTTI 我们可以把这个称呼看成是一种系统提供给我们的一种能力,或者一种功能
		// 这种功能或者能力是通过两个运算符来实现:
	// (1) dynamic_cast运算符: 能够将基类的指针或者引用安全的转换为派生类的指针或者引用
	// (2) typeid运算符: 能够返回一个对象或者引用的实际类型
	// 补充:要想要让RTTI的两个运算符能够正常的工作,必须要保证基类中至少有一个虚函数,
		// 不然这两个运算符工作的结果就可能跟我我们预测的相悖
		// 因为只有虚函数的存在,这两个运算符才会使用指针或者引用所绑定的对象的动态类型(你new的类型)
	
	/*phuman->eat();
	phuman->manfunc();*/

	// 二: dynamic_cast运算符: 能够将基类的指针或者引用安全的转换为派生类的指针或者引用
		// 如果该运算符能够转换成功,说明这个指针实际上是要转换到的那个类型,这个运算符能够帮助我们进行安全检查
	// C语言风格的强制类型转换: (
	//Human* phuman = new Man;
	//Man* p = (Man*)(phuman); // 这种转换方式是C风格的强制类型转换,它不安全,因为它不会检查phuman所指的对象是否真的就是Man类型
	//p->manfunc();
	//Women* p1 = (Women*)(phuman); // 硬转,极有可能发生问题

	//Human* phuman = new Man;
	//Man* pman = dynamic_cast<Man*>(phuman); // 这种转换方式是C++风格的dynamic_cast,它是安全的,因为它会检查phuman所指的对象是否真的就是Man类型
	//if (pman != nullptr) {
	//	cout << "phuman实际是一个Man类型" << endl;
	//	// 这里操作类Man里面的成员函数,成员变量都能够安全 操作 
	//	pman->manfunc();
	//}
	//else {
	//	cout << "转换失败" << endl;
	//}

	// Man* pman = dynamic_cast<Human*>(phuman); // 转换失败
	// Man* pman = dynamic_cast<Women*>(phuman); // 转换失败

	// 对于引用,如果用dynamic_cast转换失败,会抛出一个std::bad_cast异常,所以我们需要使用try-catch块来捕获这个异常

	Human* phuman = new Man;
	Human& q = *phuman; // q是一个Human类型的引用,它绑定了phuman所指的对象
	try {
		Man manbm = dynamic_cast<Man&>(q); // 抓换不成功,则流程直接进入到catch里去,如果转换成功,则继续往下执行
		// 走到这里,则转换成功
		cout << "phuman实际上是一个Man类型" << endl;
		// 这里调用类Man的成员函数都是安全的
		manbm.manfunc();
	}
	catch (const std::bad_cast& e) {
		cout << "转换失败: " << e.what() << endl;
	}

	// 三:typeid运算符: 能够返回一个对象或者引用的实际类型
	// typeid(类型{指针/引用});也可能typeid(表达式)
	// 拿到对象类型信息;typeid就会返回一个常量对象的引用;
	// 这个常量对象是一个标准库类型,std::type_info类型的对象,这个对象中包含了这个对象的类型信息
	Human* phuman = new Man;
	Human& q = *phuman;
	cout << "phuman实际类型: " << typeid(*phuman).name() << endl; // class Man  // typeid(*phuman)返回一个std::type_info类型的对象的引用,这个对象中包含了*phuman的类型信息,然后调用name()函数来获取这个类型的名称
	cout << "q实际类型: " << typeid(q).name() << endl; // class Man // q是一个Human类型的引用,它绑定了phuman所指的对象,所以typeid(q)返回的也是*phuman的类型信息

	char a[10] = { 5,1 };
	int b = 120;
	cout << "a的类型: " << typeid(a).name() << endl; // char [10]
	cout << "b的类型: " << typeid(b).name() << endl; // int
	cout << "123的类型: " << typeid(123).name() << endl; // int
	cout << "3.14的类型: " << typeid(3.14).name() << endl; // double
	cout << "3.14f的类型: " << typeid(3.14f).name() << endl; // float
	
	// typeid主要是为了标胶两个指针是否指向同一种类型的对象
	// (1) 两个指针定义的类型相同(Human)
	// 识别不了是Man还是Women,该例子为满足期许 
	Human* phuman1 = new Man;
	Human* phuman2 = new Women;
	if (typeid(phuman1) == typeid(phuman2)) {
		cout << "phuman1和phuman2是同一种类型[看指针定义]" << endl;
		// 这里的*phuman1和*phuman2都是解引用操作,它们表示指针所指的对象,
		// 所以typeid(*phuman1)和typeid(*phuman2)返回的都是这个对象的类型信息,
		// 如果这两个类型信息相同,说明这两个指针指向同一种类型的对象
	}
	else {
		cout << "phuman1和phuman2是不同类型" << endl;
	}

	// 比较对象时,看的是new出来的是哪个对象或者该指针指向的是哪个对象,和定义该指针时定义的类型没有关系
	Human* phuman1 = new Man;
	Man* phuman2 = new Man;
	Human* phuman3 = phuman2;
	if (typeid(*phuman1) == typeid(*phuman2)) { // 比较的是phuman1和phuman2所指的对象的类型,而不是比较phuman1和phuman2的类型
		cout << "phuman1和phuman2指向同一种类型的对象" << endl;
	}
	if (typeid(*phuman2) == typeid(*phuman3)) {
		cout << "phuman2和phuman3指向同一种类型的对象" << endl;
	}

	Human* phuman = new Man;
	if (typeid(*phuman) == typeid(Man)) { // 成立
		cout << "phuman指向一个Man类型的对象" << endl;
	}
	// 基类必须要有虚函数,否则typeid(*phuman)返回的就是基类的类型信息,而不是对象的实际类型信息
	// 切记: 只有当基类有虚函数时,编译器才会对typeid()中的表达式求值,否则如果某个类型不含有虚函数
		// 则typeid()中的表达式就不会被求值,而是直接返回该类型的静态类型(定义时的类型),
		// 既然是定义的类型，编译器就不需要对表达式求值也能知道表达式的静态类型
		// 所以如果基类没有虚函数,则typeid(*phuman)返回的就是Human类型的信息

	// 四: type_info类
	// typeid就会返回一个常量对象的引用,这个常量对象,是一个标准库类型,std::type_info类型的对象,这个对象中包含了这个对象的类型信息
	// a).name:名字
	Human* phuman = new Man;
	const type_info& tp = typeid(*phuman);
	cout << tp.name() << endl; // class Man

	// b) == , != 
	Human* phuman2 = new Man;
	const type_info& tp2 = typeid(*phuman2);
	if (tp == tp2) {
		cout << "tp和tp2是同一种类型" << endl;
	}
	else {
		cout << "tp和tp2是不同类型" << endl;
	}
	Human* phuman3 = new Women;
	const type_info& tp3 = typeid(*phuman3);
	if (tp == tp3) {
		cout << "tp和tp3是同一种类型" << endl;
	}
	else {
		cout << "tp和tp3是不同类型" << endl;
	}

	// 五: RTTI与虚函数表
	// C++中,如果类里含有虚函数,编译器就会对该类产生一个虚函数表.
	// 虚函数表里有很多项,每一项都是一个指针,每个指针指向的是这个类里的各个虚函数的入口地址
	// 虚函数表项里,第一个表项很特殊,它指向的不是虚函数的入口地址,它指向的实际上是咱们这个类所关联的type_info对象
	Human* phuman = new Man;
	const type_info& tp = typeid(*phuman);

	// phuman对象里面有一个我们看不见的指针,这个指针指向谁,指向的是这个对象所在的类Man里的虚函数表.

	return 0;
}