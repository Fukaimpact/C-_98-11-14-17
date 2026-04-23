// 定义 基类/父类/超类

#ifndef __HUMAN11__
#define __HUMAN11__

#include <iostream>

// 类定义 /类声明
class Human {
public:
	Human();
	Human(int);
	virtual ~Human();

	// 声明成虚函数
	virtual void eat();
	// 加了final后,子类无法覆盖该函数

public:
	int m_Age;
	char m_Name[100];
	void funchuman() {};

public:
	// 拷贝构造函数
	Human(const Human& tmphuman) { // tmphuman是得到了Man对象的引用.但是human作为基类,它只能处理基类自己的成员,无法处理派生类中的成员
		int a;
		a = 1;
	}

	// 赋值运算符
	Human& operator=(const Human& tmphuman) { // tmphuman是得到了Man对象的引用.但是human作为基类,它只能处理基类自己的成员,无法处理派生类中的成员
		int a;
		a = 1;
		return *this; // 返回当前对象的引用
	}


};  // 注意末尾的;



#endif;
