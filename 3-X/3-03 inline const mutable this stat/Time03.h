#ifndef __MYTIME03_H__
#define __MYTIME03_H__

// int g_a; // 全局变量 多次包含头文件会引起重复定义错误

// 类定义(类声明): 在不同源文件重复定义类不会引起重复定义错误
class Time { //头文件中只写类的声明
private:
	int Millisecond; // 私有成员变量

public:
	int Hour;
	int Minute;
	int Second;

	mutable int testvalue;

	// 成员函数
	void initTime(int tmphour, int tmpminute, int tmpsecond);
	void initMillTime(int tmpmillisecond); 

public:
	explicit Time();
	explicit Time(int tmphour, int tmpminute, int tmpsecond = 12);
	// Time(int tmphour, int tmpminute);
	explicit Time(int tmphour);

	void addhour(int tmphour) const;
private:
	//void addhour(int tmphour) { // 在类的定义中实现的成员函数
	//	Hour += tmphour;
	//}

public:
	//把对象自己给返回去了
	Time& add_hour(int tmphour);
	Time& add_minute(int tmpminute);

	static int mystatic; //声明静态成员变量, 还没有分配内存,所以也不能在这里初始化
	static void mstafunc(int Testvlaue);


private:


};

#endif
