#ifndef __MYTIME042_H__
#define __MYTIME042_H__

//class Otherclass {
//public:
//	Otherclass(int) {};
//};

class Time2 { //头文件中只写类的声明
public:
	// explicit Time2(); // 不带参数的构造函数:默认构造函数
	Time2(int) {};
	//Time2(int) = default;// 错误 带参数的构造函数 也不可以使用 = default;
	//int prfuncX() = default; // 错误 非特殊函数,不可以使用 = default;

	// Time2() {};
	Time2() = default; // 编译器能够为这种 = default; 的函数自动生成函数体

	Time2() = delete; //让程序员显示的金庸某个函数
			// 停止系统生成合成的默认构造函数

public:
	int Hour;
	int Minute;
	int Second{ 0 };

	//Otherclass oc1; //此时"合成的默认构造函数"就不够用了
};

#endif


