#include <iostream>
#include <vector>

using namespace std;

class A {
public:
	A(int i, int j, int k = 5) {}
	A();
};

class B : public A {
public:
	// B(int i, int j, int k) : A(i, j, k) {}
	using A::A; // 继承A的构造函数  // using:就让某个名字在当前作用域内可见
				// 遇到这条代码的时候,会把基类的每个构造函数,都生成一个与之对应的派生类构造函数
				// B(构造函数形参列表...):A(照抄的构造函数形参列表) {} : 函数为空
				// B(int i, int j, int k) : A (i, j ,k) {};
	// 如果基类A的构造函数有默认参数的话,那么编译器遇到这种using A::A的时候,就会帮咱们在派生类B中构造出多个构造函数来
		// a) 第一个构造函数是带有所有参数的构造函数
		// b) 其余的构造函数,每个分别省略掉 一个默认参数
	// B(int i, int j, int k) : A(i, j, k) {}
	// B(int i, int j) : A(i, j) {}
	// 如果类B，只含有using A::A从A类继承来的构造函数的话,那么编译器是会给他合成默认的构造函数的.
};

class Grand { // 爷爷类
public:
	Grand(int i) : m_valuegrand(i) {
		cout << "Grand构造函数执行" << endl;
	}
	virtual ~Grand() {
		cout << "Grand析构函数执行" << endl;
	}
	void myinfo() {
		cout << m_valuegrand << endl;
	}
public:
	int m_valuegrand;

public:
	static int m_static;
};

// 为了能够使用,我们定义这个静态成员变量(分配内存);

int Grand::m_static = 6; // 如果你在代码中不用m_static,可以不定义
						 // 但如果要用到,则必须定义,否则链接出错

// 定义父类FA
//class FA : public Grand {
class FA :virtual public Grand { // 类FA从Grand虚继承 // virtual的位置可以和public互换
public:
	FA(int i) : Grand(i), m_valuea(i) { // 每个子类的构造函数,负责解决自己父类的初始化问题
		cout << "FA构造函数执行" << endl;
	}
	virtual ~FA() {
		cout << "FA析构函数执行" << endl;
	}
	void myinfo() {
		cout << m_valuea << endl;
	}
public:
	int m_valuea;
	int m_valuegrand;
};

// 定义FA2
//class FA2 :public Grand {
class FA2 :virtual public Grand { // 虚继承Grand类
public:
	FA2(int i) : Grand(i), m_valuea2(i) { // 每个子类的构造函数,负责解决自己父类的初始化问题
		cout << "FA2构造函数执行" << endl;
	}
	virtual ~FA2() {
		cout << "FA2析构函数执行" << endl;
	}
	void myinfo() {
		cout << m_valuea2 << endl;
	}
public:
	int m_valuea2;
	int m_valuegrand;
};


// 定义父类FB
class FB { // 不继承自Grand
public:
	FB() {
		cout << "B的默认构造函数执行" << endl;
	}
	FB(int i) : m_valueb(i) { // 每个子类的构造函数,负责解决自己父类的初始化问题
		cout << "FB构造函数执行" << endl;
	}
	virtual ~FB() {
		cout << "FB析构函数执行" << endl;
	}
	void myinfo() {
		cout << m_valueb << endl;
	}
public:
	int m_valueb;
};
// 类C，同时继承父类A与父类B
//class FC : public FA, public FB { // c语言没有明确规定可以有多少个父类 // 派生列表
//class FC : FA, FB { // 如果是默认继承,看C是struct还是class,如果C是class则默认是private, 如果C是struct,则默认是public继承
class FC : public FA, public FA2, public FB {
public:
	// FC(int i, int j, int k) : FA(i), FB(j), m_valuec(k) { //FA(i), FB(j) 显示的初始化基类
	//FC(int i, int j, int k) : FA(i), FA2(i), m_valuec(k) { // 只显示的初始化了FA这个基类,FB这个基类就会被隐式的初始化,也就是调用它的默认构造函数来初始化
	FC(int i, int j, int k) : FA(i), FA2(i), Grand(i), m_valuec(k) { // 虚基类时,用孙类初始化爷爷Grand
	cout << "FC构造函数执行" << endl;
	}
	virtual ~FC() {
		cout << "FC析构函数执行" << endl;
	}
	void myinfoC() {
		// cout << m_valuec << endl;
		FA::myinfo(); // 调用父类FA的myinfo函数
		FB::myinfo(); // 调用父类FB的myinfo函数
		myinfo(); // 调用自己的myinfo函数
	}
	void myinfo() {}

public:
	int m_valuec;

	int m_valuegrand;
};

class A4 {
public:
	A4(int tv) {};
};
class B4 {
public:
	B4(int tv) {};
};
class C4 : public A4, public B4 {
public:
	using A4::A4; // 继承A4的构造函数 C4(int tv) : A4(tv) {} 
	using B4::B4; // 继承B4的构造函数 C4(int tv) : B4(tv) {} 
	// 如果一个类从他的基类中继承了相同的构造函数,这个类必须为该构造函数定义它自己的版本
	C4(int tv) : A4(tv), B4(tv) {} // 既然A4和B4都有一个构造函数,并且它们的参数列表相同,那么C4就必须定义一个构造函数来调用这两个基类的构造函数,否则编译器就不知道该调用哪个基类的构造函数了
};

int main() {
	// 一: 继承的构造函数
	// 一个类只继承其直接基类(父类)的构造函数,默认,拷贝,移动构造函数是不能被继承的
	B ac(3, 4, 5);
	// 如果基类含多个构造函数,则多数情况下,派生类会继承所有这些构造函数,但如下例外情况:
		// 1) 如果你在派生类中定义的构造函数与基类构造函数有相同的参数列表,那么从基类中继承来的构造函数会被你在派生类中的定义覆盖掉(相当于你只继承了一部分基类中的构造函数)
		// 2) 默认,拷贝,移动构造函数 不会被继承
	B ab(3, 4); // using
	B ef();

	// 二: 多重继承
	// (2.1) 多重继承概述
	// 单继承, 如果从多个父类来产生出子类:多重继承;
	FC ctest(10, 20, 50);
	ctest.myinfoC();  // 50 
	// ctest.myinfo(); // 要增加作用域，明确的告诉系统调用的是父类FA的还是父类FB的成员函数
	ctest.FA::myinfo();  // 10
	// 如果在自己的类中定义了myinfo,则就会覆盖掉父类中的同名的函数

	// 派生类会包含每个基类的子对象

	// (2.2) 静态成员变量
	// 静态成员属于类,不属于对象,所以它不受继承的影响,它在内存中只有一份,无论你创建多少个对象,它都只有一份
	Grand::m_static = 1;
	FA::m_static = 2;
	// FB::m_static = 2; // 不可以
	FC::m_static = 4;
	ctest.m_static = 5; // 也可以通过对象来访问静态成员变量,但不推荐
	
	// (2.3) 派生类构造函数与析构函数
	// a) 构造一个派生类对象,将 同时构造并初始化所有的基类子对象
	// b) 派生类的构造函数初始化列表只初始化它的直接基类.每个类的析构函数都负责初始化它的直接基类,就会让所有类得到初始化;
	// c) 派生类构造函数初始化列表将实参分别传递给每个直接基类,基类的构造顺序跟 派生列表 中基类出现的顺序有关
	// 概念:显示的初始化基类: 隐式的初始化基类:
	FC ctest2(100, 200, 500);

	// (2/4) 从多个父类继承构造函数
	// 子类要定义同参数的构造函数的 自己的版本

	// 三: 类型转换
	// 基类指针可以指向派生类对象: 编译器帮助我们隐式执行这种派生类到基类的转换,转换成功的原因是因为每个派生类对象都包含一个基类对象部分.
		// 所以基类的引用或者指针是可以绑到基类对象这部分上来的
	Grand* p = new FC(100, 200, 500); // 派生类对象可以隐式转换为基类指针
	FA* pfa = new FC(100, 200, 500); // 派生类对象可以隐式转换为基类指针
	FB* pfb = new FC(100, 200, 500); // 派生类对象可以隐式转换为基类指针
	FC pfc(100, 200, 500); // 派生类对象可以隐式转换为派生类指针
	Grand mygrand(pfc); // 回顾节点: 第三章第十一节

	// 四: 虚基类(virtual base calss),虚继承(虚派生)
	// 派生列表中,同一个基类只能出现一次,但是如下两种情况例外;
	// a) 派生类可以通过它的两个直接基类分别继承同一个间接基类;
	// b) 直接继承某个基类,然后通过另一个基类间接继承该类
	// 这样导致Grand被构造了两次. 继承两次Grand是多余的,占空间,还可能产生名字冲突
	FC ctest3(100, 200, 500);
	// ctest3.m_valuegrand = 1000; // 这时候就会有歧义了,因为ctest3对象中有两个Grand子对象,所以编译器不知道你要访问哪个Grand子对象的m_valuegrand成员变量了
	// 虚基类:无论这个类在继承体系中出现多少次,派生类中,都只会包含唯一一个共享的虚基类(Grand)子内容.
	// 大家观察到一个现象,这种虚继承只对FC类有意义,骑士对于FC的父类FA,FA2没有意义
	// 换句话来说,FA,FA2从Grand类虚继承,只影响到FA,FA2这些类中进一步派生出来的类FC,而对FA,FA2本身没有什么影响.
	// 每个Grand的子类都要虚继承Grand类,那么才能保证Grand的孙类能够虚继承Grand;
	// 只要子类中都加virtual继承,那么Grand类自然就成为了"虚基类",virtual:表达一种意愿:表示后续从我(类FA,FA2)派生的类中应该共享虚基类Grand的同一份实例

	// 说明两点: 
	// (1) 现在是FC类初始化Grand类, 如果以后FC类有了孩子 ,则由FC类的孩子初始化Grand
			// 换句话说,虚基类的构造函数由最底层的派生类来调用,而不是由直接基类来调用了
	// (2) 初始化顺序问题: 先初始化虚基类,再按照派生列表中出现顺序来初始化其他类,最后初始化派生类自己
			// 如果多个虚基类,哪个虚基类先初始化呢?  按照派生列表中虚基类出现的顺序来初始化
			// 销毁和构造相反
	ctest.m_valuegrand = 18; // 两个父类中再定义一个m_valuegrand,产生歧义,解决方法,再孙类中定义一个m_valuegrand,就不会产生歧义了,因为访问的时候会优先访问自己的成员变量,如果没有才会访问父类的成员变量

	// 五: 总结
	// 小心虚继承,不太提倡使用
	// 简单,不容易出现二义性,实在必要 才使用多重继承.能用单一继承解决的问题就不要用多重继承了



	return 0;
}