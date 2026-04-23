#include <iostream>
#include "Human-11.h"

// 实现

Human::Human() {
	std::cout << "执行了Human::Human()" << std::endl;
}

Human::Human(int abc) {
	std::cout << "执行了Human::Human(int)" << std::endl;
}

void Human::eat() {
	std::cout << "人类吃各种粮食" << std::endl;
}


Human::~Human() {
	std::cout << "Human::~Human()" << std::endl;
}