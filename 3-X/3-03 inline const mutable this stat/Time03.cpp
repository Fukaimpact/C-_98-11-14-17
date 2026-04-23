#include "Time03.h"
#include <iostream>
using namespace std;

// 成员函数的实现
// 其中这两个冒号叫 作用域解析运算符,表示initTime函数属于Time类
// 其中 Time:: 表示这个函数是Time类的成员函数
void Time::initTime(int tmphour, int tmpminute, int tmpsecond) {
	Hour = tmphour; // 成员函数可以直接访问成员变量
	// 哪个对象调用这个成员函数,这个成员函数就操作哪个对象的成员变量
	Minute = tmpminute;
	Second = tmpsecond;

	initMillTime(0);
}

void Time::initMillTime(int tmpmillisecond) {
	Millisecond = tmpmillisecond; // 成员函数可以直接访问成员变量,不管成员是否是私有
}

Time::Time() {
	Hour = 0;
	Minute = 0;
	Second = 0;
	initMillTime(0);

	cout << "Time()" << endl;
}

Time::Time(int tmphour, int tmpminute, int tmpsecond)
	:Hour(tmphour), Minute(tmpminute), Second(tmpsecond), Millisecond(0) //构造函数初始化列表    
	// 初始化过程中,Hour,Minute谁先有值,取决于头文件定义中,先定义Hour,还是Minute
	//:Hour(tmphour),Minute(Hour)  //不安全
	//在大括号里面内容执行之前执行 //比较提倡这种写法
{
	//Hour = tmphour; // 成员函数可以直接访问成员变量
	//// 哪个对象调用这个成员函数,这个成员函数就操作哪个对象的成员变量
	//Minute = tmpminute;
	//Second = tmpsecond;
	//initMillTime(0);

	cout << "Time(int tmphour, int tmpminute, int tmpsecond)" << endl;
}

// 带一个参数的构造函数
Time::Time(int tmphour) {
	Hour = tmphour;
	Minute = 0;
	Second = 0;
	initMillTime(0);

	cout << "Time(int tmphour)" << endl;
}

void Time::addhour(int tmphour) const {
	// Minute = tmphour; // 无法修改
	testvalue = 100;  // 添加mutable修饰词后 可以修改了
}

Time& Time::add_hour(int tmphour) { //编译器:Time& Time::add_hour(Time *this, int tmphour)
	Hour += tmphour; // this->Hour += tmphour;

	this->Hour; //一般不写this,隐式使用
	return *this; // 把对象自己给返回去了
}

Time& Time::add_minute(int Minute) {
	this->Minute += Minute;

	return *this;
}

void Time::mstafunc(int Testvlaue) { //实现的时候前面不要加static
	// 属于某个对象的变量不能在这里面改
	// Minute = 12; // 错误,因为Minute成员变量是和对象相关的成员变量
	mystatic = Testvlaue; // 可以,因为mystatic和类相关的
}