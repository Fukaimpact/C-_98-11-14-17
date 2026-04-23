// 定义 基类/父类/超类

#ifndef __HUMAN10__
#define __HUMAN10__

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


};  // 注意末尾的;



#endif;
