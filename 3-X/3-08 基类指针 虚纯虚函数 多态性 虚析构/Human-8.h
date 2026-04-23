// 定义 基类/父类/超类

#ifndef __HUMAN8__
#define __HUMAN8__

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
	virtual void sleep() final;
	// 纯虚函数, 没有函数体, 只有一个函数声明
	virtual void eat2() = 0; 

public:
	int m_Age;
	char m_Name[100];
	void funchuman() {};


};  // 注意末尾的;



#endif;
