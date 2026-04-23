#include<iostream>
#include "Time.h"

using namespace std;

class student {
public:
	int number;
	char name[100];
};

// 头文件 Time.h 和 实现文件 Time.cpp 中的内容
//class Time {
//public:
//	int Hour;
//	int Minute;
//	int Second;
//
//	// 成员函数
//	void initTime(int tmphour, int tmpminute, int temsecond) {
//		Hour = tmphour;
//		Minute = tmpminute;
//		Second = temsecond;
//	}
//};

//void initTime(Time& stmptime, int tmphour, int tmpminute, int temsecond) {
//	stmptime.Hour = tmphour;
//	stmptime.Minute = tmpminute;
//	stmptime.Second = temsecond;
//}


int main() {
	// 一 综述：类是我们自己定义的数据类型(新类型)
	// 设计类时要考虑的角度:
	// (1)站在设计和实现者的角度来考虑
	// (2)站在使用者的角度来考虑 
	// (3)子类 父类

	// 二 类基础
	// (1) 一个类就是一个用户自己定义的数据类型 我们可以把类想象成一个命名空间,包着一堆东西(成员函数,成员变量)
	// (2)一个类的构成:成员变量,成员函数(有许多特殊成员函数,)
	// (3)我们访问类成员时,如果是类的对象,我们就使用对象名.成员名 来访问成成员.
		// 如果是指向这个对象的指针,我们就用 指针名->成员名 来访问成员.
	// (4)public成员提供类的接口,暴露给外界,供外界调用.private成员提供各种实现类功能的细节方法,但不暴露给使用者,外界无法使用这些private成员
	// (5)struct是成员默认为public的class;struct A{...}
	// (6)class成员默认是private(私有);class A{...};
	// struct A{...}等价于 
	// class A{public:...};

	student someone; //定义类的对象
	someone.number = 1000;
	student* psomeone = &someone;
	psomeone->number = 2000;

	cout << someone.number << endl;

	// 三 成员函数:
	Time myTime; // 类对象
	// initTime(myTime, 10, 20, 30);
	// cout << myTime.Hour << ":" << myTime.Minute << ":" << myTime.Second << endl;

	myTime.initTime(12, 30, 45);
	cout << myTime.Hour << ":" << myTime.Minute << ":" << myTime.Second << endl;

	// 四 对象的拷贝
	// 对象本身是可以拷贝的
	// 默认情况下,这种类对象的拷贝是逐位拷贝(浅拷贝),每个成员变量都被逐个拷贝
	// 如果在类Time中我们要定义适当的"赋值运算符",就能狗控制对象的这种拷贝行为

	Time myTime2 = myTime; // 对象拷贝
	Time myTime3 (myTime);
	Time myTime4{myTime};
	Time myTime5 = { myTime };
	myTime5.Hour = 5;
	
	// 五 私有成员
	Time myTime6;
	myTime6.Hour = 10; // public成员可以直接访问
	myTime6.Millisecond = 500; // private成员不能直接访问
	
	return 0;
}