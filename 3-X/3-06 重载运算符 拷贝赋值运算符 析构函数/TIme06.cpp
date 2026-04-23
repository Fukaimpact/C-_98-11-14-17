#include "Time06.h"
#include <iostream>
using namespace std;

void Time::initTime(int tmphour, int tmpminute, int tmpsecond) {
	Hour = tmphour;
	Minute = tmpminute;
	Second = tmpsecond;

	initMillTime(0);
}

void Time::initMillTime(int tmpmillisecond) {
	Millisecond = tmpmillisecond;
}

Time::Time()
	:Hour(12), Minute(50), Second(50) { //给ctestvalue赋值后,其就具有常量属性了
	/*Hour = 0;
	Minute = 0;
	Second = 0;*/
	initMillTime(0);

	p = new char [100];

	cout << "Time()" << endl;
}

// 带三个参数的构造函数
Time::Time(int tmphour, int tmpminute, int tmpsecond)
	:Hour(tmphour), Minute(tmpminute), Second(tmpsecond), Millisecond(0) { //构造函数初始化列表    
	cout << "Time(int tmphour, int tmpminute, int tmpsecond)" << endl;
}

Time::Time(const Time& tmptime, int a) :Hour(12), Minute(12), Second(23) {

	cout << "Time(Time& tmptime, int a)" << endl;
}

Time& Time::operator=(const Time&tmpobj) { //重载的赋值运算符
	Hour = tmpobj.Hour;
	Minute = tmpobj.Minute;
	Second = tmpobj.Second;

	
	cout << "调用了赋值运算符重载" << endl;
	return *this; // 把对象自身返回去了.
}

// 析构函数(释放函数)
Time::~Time() {
	delete[] p; // 这种变量要自己释放,系统不会帮助释放.

	cout << "调用了析构函数" << endl;
}