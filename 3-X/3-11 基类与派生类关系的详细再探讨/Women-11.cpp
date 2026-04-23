#include <iostream>
#include "Women-11.h"

// 实现

Women::Women() {
	std::cout << "Women::Women()" << std::endl;
}

void Women::eat() {  // virtual 加不加都可以
	std::cout << "女人喜欢吃面食" << std::endl;
}

Women::~Women() {
	std::cout << "执行了Women::~Women()" << std::endl;
}