#include <iostream>

#include "Human-9.h"
#include "Man-9.h"
#include "Women-9.h"

#include "func.h" //有的编译器需要包含头文件，有的编译器不需要包含头文件

#include "A.h"
#include "C.h"

using namespace std;

class C; // 前置声明,告诉编译器C是一个类,虽然此时类C没有定义,但是编译器知道C是一个类,所以可以声明C为A的友元类
class A {
private:
	int data;
	friend class C; // 声明类C为A的友元类 ,虽然此时类C没有定义,但是编译器知道C是一个类,所以可以声明C为A的友元类
	// 单向,C是A的友元类,但是A不是C的友元类
};

class C {
public:
	void callCAF(int x, A& a) {
		a.data = x; // 正常情况下不可行,但是因为C是A的友元类,所以C的成员函数可以访问A的所有成员,包括私有成员(private,protected,public);
		cout << a.data << endl;
	}

	void callCAF2(A &a) {
		a.data;
	}
};

int main() {
	// friend

	// 一: 友元函数, 这是个函数
	// public, protected, private:
	// 只要让函数func成为类Man的友元函数，那么func这个函数就能够访问Man的所有成员（成员变量,成员函数）,private,protected,public;
	Man man;
	func(man);
	
	// 总结:友元函数func(...): 是个函数,通过声明为某个类Man的友元函数,
	// 他就能访问这个类(Man)的搜游成员,包括私有成员(private,protected,public);

	// 二: 友元类, 这是个类,可以把其他的类,定义成友元类.
		// 如果 你是 我的 友元类,那么你就可以在你的成员函数中访问我的所有成员,
		// 包括私有成员(private,protected,public);
	// 我们修改类A，让类C成为类A的友元类，那么类C就可以在它的成员函数中访问类A的所有成员，包括私有成员。
	A a;
	C c;
	c.callCAF(100, a);

	// 注意: 每个类都 负责控制自己的友元类和友元函数,所以:
	// a) 友元关系不能被继承（友元函数和友元类不具有传递性,也就是说,如果func是Man的友元函数,那么func就能访问Man的成员,但是func不能访问Man的子类Women的成员;
	// b) 友元关系是单向的(如果func是Man的友元函数,那么func就能访问Man的成员,但是Man不能访问func的成员;
	// c) 友元关系没有传递性,比如类B是类A的友元类,类C是类B的友元类,但是类C不是类A的友元类,所以类C不能访问类A的成员;

	// 三: 友元成员函数
	// 写这种友元成员函数,必须要注意代码组织结构,因为这里面有声明和定义这种依赖关系

	A a;
	C c;
	c.callCAF(100, a); 


	// 总结:friend:
	// 优点: 允许在特定情况下某些非成员函数访问类的protected,private成员,从而提出友元这么一个概念;
		// 使访问protected,private成员的函数和类的实现分离,从而提高了代码的可读性和可维护性;

	// 缺点: 破坏了类的封装性,见底了类的可靠性和可维护性.
		// 因为友元函数和友元类可以访问类的所有成员,包括私有成员(private,protected,public);

	return 0;
}