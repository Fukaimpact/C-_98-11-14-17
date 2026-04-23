// 定义 基类/父类/超类

#ifndef __HUMAN__
#define __HUMAN__

#include <iostream>

// 类定义 /类声明
class Human {
public:
	Human();
	Human(int);


public:
	int m_Age;
	char m_Name[100];
	void funcpub() {};

	void samenamefunc();
	void samenamefunc(int);

protected:
	int m_pro1;
	void funcpro();


private:
	int m_priv1;
	void funcpriv() {};


};  // 注意末尾的;



#endif;
