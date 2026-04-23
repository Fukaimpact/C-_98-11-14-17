// 定义 基类/父类/超类
// 男人

#ifndef __WOMEN11__
#define __WOMEN11__

#include <iostream>
#include "Human-11.h"

// 类定义 /类声明
class Women : public Human { 

public:
	Women();
	~Women();

	void eat() override; 

public:


};



#endif;
