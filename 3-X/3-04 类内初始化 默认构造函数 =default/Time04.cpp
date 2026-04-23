#include "Time04.h"
#include <iostream>
using namespace std;

void WriteTime(Time& mytime) {
	cout << mytime.Hour << endl;
}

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
	:Hour(12), Minute(50), Second(50), ctestvalue(80) { //给ctestvalue赋值后,其就具有常量属性了
	/*Hour = 0;
	Minute = 0;
	Second = 0;*/
	initMillTime(0);

	cout << "Time()" << endl;
}

Time::Time(int tmphour, int tmpminute, int tmpsecond)
	:Hour(tmphour), Minute(tmpminute), Second(tmpsecond), ctestvalue(80), Millisecond(0) { //构造函数初始化列表    
	cout << "Time(int tmphour, int tmpminute, int tmpsecond)" << endl;
}
