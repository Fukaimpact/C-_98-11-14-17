
#ifndef __C__
#define __C__

class A; // 前置声明,告诉编译器A是一个类,虽然此时类A没有定义,但是编译器知道A是一个类,所以可以在C中使用A的引用或者指针
	// 注意: 这里不能直接包含A.h,因为A.h中已经包含了C.h,如果在C.h中再包含A.h,
	// 就会造成循环包含,所以只能使用前置声明的方式来告诉编译器A是一个类,
	// 虽然此时类A没有定义,但是编译器知道A是一个类,所以可以在C中使用A的引用或者指针
class C {
public:
	void callCAF(int x, A& a);  // 只有public的函数才能成为其他类的友元函数
	void callCAF2(A& a);

};



#endif;
