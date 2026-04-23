#include "Time05.h"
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

	cout << "Time()" << endl;
}

Time::Time(int tmphour, int tmpminute, int tmpsecond)
	:Hour(tmphour), Minute(tmpminute), Second(tmpsecond), Millisecond(0) { //构造函数初始化列表    
	cout << "Time(int tmphour, int tmpminute, int tmpsecond)" << endl;
}

Time::Time(const Time& tmptime, int a) :Hour(12), Minute(12), Second(23) {

	cout << "Time(Time& tmptime, int a)" << endl;
}