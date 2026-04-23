#ifndef __MYTIME05_H__
#define __MYTIME05_H__

class Tmpclass {
public:
	Tmpclass() {
		cout << "调用了Tmpclass类的构造函数" << endl;
	}
	Tmpclass(Tmpclass& tmpclass) {
		cout << "调用了Tmpclass类的拷贝构造函数" << endl;
	}
};



class Time { //头文件中只写类的声明
private:
	int Millisecond; // 私有成员变量

public:
	int Hour;
	int Minute;
	// int Second;
	int Second = 0; // 类内初始值

	// const int ctestvalue = 80; // 定义了一个常量

	// 成员函数
	void initTime(int tmphour, int tmpminute, int tmpsecond);
	void initMillTime(int tmpmillisecond);

	explicit Time();
	explicit Time(int tmphour, int tmpminute, int tmpsecond);

	// 拷贝构造函数  // 参数1:类类型的引用(一般加const),参数2,3,4... 都要有默认值
	Time(const Time& tmptime, int a = 56);
	Tmpclass cl;

};

#endif


