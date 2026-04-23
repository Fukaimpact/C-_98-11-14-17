
#ifndef __A__
#define __A__

#include <iostream>
#include "Human-9.h"
#include "Man-9.h"
#include "Women-9.h" 
#include "C.h"

class C; // 仅仅表示类声明.(前置声明,告诉编译器C是一个类,虽然此时类C没有定义,但是编译器知道C是一个类,所以可以在A中使用C的引用或者指针

class A {
	friend void C::callCAF(int x, A& a); // 该函数是友元成员函数的声明

private:
	int data;
};


#endif;
