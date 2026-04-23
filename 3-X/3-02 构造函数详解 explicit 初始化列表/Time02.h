#ifndef __MYTIME02_H__
#define __MYTIME02_H__

// int g_a; // 全局变量 多次包含头文件会引起重复定义错误

// 类定义(类声明): 在不同源文件重复定义类不会引起重复定义错误
class Time { //头文件中只写类的声明
private:
	int Millisecond; // 私有成员变量
private:
	void initMillTime(int tmpmillisecond); // 私有成员函数
public:
	int Hour;
	int Minute;
	int Second;

	// 成员函数
	void initTime(int tmphour, int tmpminute, int tmpsecond);

public:
	explicit Time();
	explicit Time(int tmphour, int tmpminute, int tmpsecond = 12);
	// Time(int tmphour, int tmpminute);
	explicit Time(int tmphour);
private:


public:


private:


};

#endif
