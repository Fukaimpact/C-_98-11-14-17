#include <iostream>
#include <string>
using namespace std;

int main() {
	// 一 前言 int float chat c++标准库:string, vector
	// string:可变长字符串的处理 vector 一种集合或者容器的概念

	// 二 string类型简介: c++标准库中的类型 代表一个可变长字符串
	// string这个类型 看成一个类类型(类似于struct)
	char str[100] = "hello world"; //c风格字符串

	// 三 定义和初始化string对象
	string s1; //默认初始化,空字符串,表示里面没有字符
	string s2 = "hello world"; // 把hello world这个字符串内容拷贝到了s2代表的一段内存中 拷贝时不包括末尾的\0
	string s3("hello world"); //跟s2写法效果一样
	string s4 = s2; //拷贝s2中的字符串内容到s4中
	
	int num = 6;
	string s5(num, 'A'); //s5中存放6个字符A "AAAAAA",这种方式不太推荐,因为会在系统内部创建临时对象

	// 四 string对象上的操作
	// a)判断是否为空empty() 返回bool类型
	string s6;
	if (s6.empty()) {
		cout << "s6是空字符串" << endl;
	}

	// b)获取字符串长度size() 或者length() 返回值是size_t类型 unsigned int
	string s7 = "hello world";
	cout << s7.size() << endl; //11
	cout << s7.length() << endl; //11

	// c) s[n]:返回s中的第n个字符 下标从0开始 到size()-1
	// 注意:不做下标越界检查
	cout << s7[0] << endl; //h

	// d) s1+s2:字符串拼接 返回一个新的string对象
	string s8 = s2 + s5;
	cout << s8 << endl; // hello worldAAAAAA

	// e) s1 += s2; 把s2拼接到s1的结尾处
	string s9 = "hello";
	s9 += " world";
	cout << s9 << endl; //hello world

	// f) s1 = s2; 字符串对象赋值,把s2的内容赋值给s1
	string s10 = "abc";
	string s11 = "e";
	s10 = s11;
	cout << s10 << endl; //e

	// g) 比较字符串 s1 == s2 判断两个字符串内容是否相等 返回bool类型
		  //大小写敏感:大写字符和小写字符被认为是不相等的
		  //相等:长度相等 字符全通想
	string s12 = "hello";
	string s13 = "Hello";
	if (s12 == s13) {
		cout << "s12和s13相等" << endl;
	} else {
		cout << "s12和s13不相等" << endl; //会输出这行
	}

	// h) s1 != s2 判断两个字符串内容是否不相等 返回bool类型

	// i) s.c_str() 返回一个const char* 指向字符串内容的首地址
		  // 返回一个字符串s中的内容指针.返回一个指向正规的c字符串的指针常量, 该指针指向的内容是以\0结尾的
		  // 这个函数的引入是为了与c风格字符串兼容 在c语言中没有string类型 只有char数组和char指针 所以需要这个函数来进行转换
	string s14 = "abC";
	const char* p1 = s14.c_str(); //p1指向s15字符串内容的首地址 abC
	
	char str2[100];
	strcpy_s(str2, sizeof(str), p1); //把s14字符串内容拷贝到str2中
	cout << str2 << endl; //abC

	// 也是一种初始化string的方式 用的是C语言形式的字符数组(字符串)来初始化string
	string s15(str); //用c风格字符串初始化string对象

	// j) 读写string对象:
	string s1;
	cin >> s1; //从标准输入读取一个单词(遇到空格,回车,制表符停止)
	cout << s1 << endl; //输出读取的字符串

	// k) getline(cin, s1); 从标准输入读取一行字符串(遇到回车停止)
	string s16;
	getline(cin, s16);
	cout << s16 << endl; //输出读取的一行字符串

	// l) 字面值和string相加+
	string s17 = "hello";
	s17 = s17 + " world"; //合法

	string s18 = "hello" + "world"; //不合法 编译错误
	string s19 = "hello" + s1 + "world"; //合法
	string s20 = "hello" + "world" + s1; //不合法 左结合性

	// m) 范围for针对string的使用:C++11中提供了范围for语句 可以用来遍历一个序列中的每个元素
	// string可以看作是一个字符序列
	string s21 = "hello world";
	for (auto c : s21) {
		cout << c << " "; //h e l l o   w o r l d 
	}
	for (auto& c : s1) {
		c = toupper(c); //把s1中的每个字符都转换成大写
	}
	cout << s21 << endl;

	return 0;
}