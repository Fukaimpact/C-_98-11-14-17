#include <iostream>
#include "Man.h"

// 实现

Man::Man() {
	m_pro1 = 12;
	// m_priv1 = 12;
	m_Age = 14;
	// funcpro();
	std::cout << "执行了Man::Man()" << std::endl;
}

void Man::samenamefunc(int) {
	// Human::samenamefunc(12);  //调用的是父类的带参的samenamefunc函数
	// Human::samenamefunc();  //调用的是父类的不带参的samenamefunc函数
	std::cout << "执行了Man::samenamefunc(int)" << std::endl;
}