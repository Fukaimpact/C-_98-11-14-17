// 定义 基类/父类/超类
// 男人

#ifndef __WOMEN8__
#define __WOMEN8__

#include <iostream>
#include "Human-8.h"

// 类定义 /类声明
class Women : public Human { 

public:
	Women();
	~Women();

	void eat() override; // 表示子类中的同名函数想覆盖父类中的同名函数(不是同名函数会报错)
	// void eat(int a) override; // 报错了

	virtual void eat2() {
		std::cout << "women::eat()" << std::endl;
	};

public:


};



#endif;
