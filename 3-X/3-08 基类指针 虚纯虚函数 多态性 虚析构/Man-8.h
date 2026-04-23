// 定义 基类/父类/超类
// 男人

#ifndef __MAN8__
#define __MAN8__

#include <iostream>
#include "Human-8.h"

// 类定义 /类声明
class Man : public Human { 

public:
	Man();
	~Man();

public:
	void funcman() {};

	// virtual 子类加不加都可以(建议加,方便阅读)
	virtual void eat();
	virtual void eat2() {
		std::cout << "man::eat()" << std::endl;
	};

};  // 注意末尾的;



#endif;
