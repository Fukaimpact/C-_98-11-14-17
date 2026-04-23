// 定义 基类/父类/超类
// 男人

#ifndef __MAN10__
#define __MAN10__

#include <iostream>
#include "Human-10.h"

// 类定义 /类声明
class Man : public Human { 

public:
	Man();
	~Man();

public:
	void funcman() {};

	// virtual 子类加不加都可以(建议加,方便阅读)
	virtual void eat();

	void manfunc() {
		std::cout << "manfunc()" << std::endl;
	}

private:
	void funcman() const {
		std::cout << "友元函数 funcman()" << std::endl;
	};

	// 友元函数不属于类成员,所以友元函数的声明不受访问权限(public,protected,private)控制
	friend void func(const Man& tempmen);  // 友元函数声明

}; 



#endif;
