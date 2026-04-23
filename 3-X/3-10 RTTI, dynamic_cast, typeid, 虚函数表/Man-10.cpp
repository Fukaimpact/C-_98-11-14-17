#include <iostream>
#include "Man-10.h"

// 实现

Man::Man() {
	std::cout << "执行了Man::Man()" << std::endl;

}

void Man::eat() {
	std::cout << "男人喜欢吃米饭" << std::endl;
}

Man::~Man() {
	std::cout << "Man::~Man()" << std::endl;
}