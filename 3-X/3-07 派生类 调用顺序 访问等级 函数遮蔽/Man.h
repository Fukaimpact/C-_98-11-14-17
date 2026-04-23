// 定义 基类/父类/超类
// 男人

#ifndef __MAN__
#define __MAN__

#include <iostream>
#include "Human.h"

// 类定义 /类声明
 class Man : public Human { // 表示Man时Human的子类  // 一般都用这个
// class Man : protected Human {
// class Man : private Human {
public:
	Man();

public:
	void samenamefunc(int);

 public:
	 using Human::samenamefunc; // 通过using这个关键字,让父类的同名函数在子类中可见

};  // 注意末尾的;



#endif;
