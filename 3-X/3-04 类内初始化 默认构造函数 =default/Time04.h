#ifndef __MYTIME04_H__
#define __MYTIME04_H__

class Time { //头文件中只写类的声明
private:
	int Millisecond; // 私有成员变量

public:
	int Hour;
	int Minute;
	// int Second;
	int Second = 0; // 类内初始值

	// const int ctestvalue = 80; // 定义了一个常量
	const int ctestvalue;  // 每一个构造函数都需要给初值

	// 成员函数
	void initTime(int tmphour, int tmpminute, int tmpsecond);
	void initMillTime(int tmpmillisecond);

	explicit Time();
	explicit Time(int tmphour, int tmpminute, int tmpsecond);

};

void WriteTime(Time& mytime);


#endif

