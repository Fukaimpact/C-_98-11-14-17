#include <iostream>
#include <string>

using namespace std;

class CTempValue {
public:
	int val1;
	int val2;

public:
	CTempValue(int v1 = 0, int v2 = 0);
	CTempValue(const CTempValue& t) : val1(t.val1), val2(t.val2) {
		cout << "调用拷贝构造函数CTempValue(const CTempValue& t)" << endl;
	}

	// 拷贝赋值运算符
	CTempValue& operator=(const CTempValue& t) {
		cout << "调用拷贝赋值运算符CTempValue& operator=(const CTempValue& t)" << endl;
		if (this == &t) { // 处理自赋值的情况
			return *this;
		}
		val1 = t.val1;
		val2 = t.val2;
		return *this;
	}

	virtual ~CTempValue() {
		cout << "调用析构函数~CTempValue()" << endl;
	}
public:
	int Add(CTempValue& ts);
};

CTempValue::CTempValue(int v1, int v2) : val1(v1), val2(v2) {
	cout << "调用构造函数CTempValue(int v1, int v2)" << endl;
	cout << "val1 = " << v1 << endl << "val2 = " << v2 << endl;
}
// int CTempValue::Add(CTempValue tobj) { // 以传值的方式,会调用拷贝构造函数,产生一个临时对象tobj,这个tobj和t1是两个不同的对象
int CTempValue::Add(CTempValue& tobj) { // 以传引用的方式,不会调用拷贝构造函数,所以tobj和t1是同一个对象.
	int tmp = tobj.val1 + tobj.val2;
	tobj.val1 = 1000;// tobj是一个临时对象,在函数Add结束后就会被销毁,所以tobj.val1=1000;这一行代码是没有任何意义的.
	return tmp;
}

CTempValue Double(CTempValue& ts) {
	//CTempValue tmp;   // 消耗一个构造函数,一个析构函数的调用
	//tmp.val1 = 2 * ts.val1;
	//tmp.val2 = 2 * ts.val2;
	//return tmp; // 调用一个拷贝构造函数, 调用一个析构函数

	return CTempValue(2 * ts.val1, 2 * ts.val2); // 直接在return语句中构造一个临时对象,这个临时对象会被编译器优化掉,不会调用拷贝构造函数和析构函数
}

// 统计字符ch在字符串str中出现的次数,返回这个次数
int calc(const string& strsource, char ch) { // strsource这个形参绑定到了string对象上
	int count = 0;
	for (size_t i = 0; i < strsource.size(); ++i) {
		if (strsource[i] == ch) {
			count++;
		}
	}
	return count;
}

class mynum {
public:
	mynum(int n1 = 0, int n2 = 0) : num1(n1), num2(n2) {}
public:
	int num1;
	int num2;
};

mynum operator+(const mynum& m1, const mynum& m2) {
	/*mynum tmp;
	tmp.num1 = m1.num1 + m2.num1;
	tmp.num2 = m1.num2 + m2.num2;
	return tmp; */
	
	// 优化
	return mynum{ m1.num1 + m2.num1, m1.num2 + m2.num2 }; // 直接返回一个匿名对象,这个匿名对象会被编译器优化掉,不会调用拷贝构造函数和析构函数
}


int main() {
	// 一: 临时对象的概念
	// i++; ++i;
	int i = 1;
	int&& r1 = i++; // r1和i之间没有什么关系.
	r1 = 19;
	i = 80;

	// 另外一些临时对象,是因为我们代码书写问题而产生的,统一称临时变量为临时对象
	// new /delete, 栈

	// 二: 产生临时对象的情况和解决:三种情况和解决方法
	// (2.1) 以传值的方式
	CTempValue t1(10, 20); // 调用构造函数
	int Sum = t1.Add(t1); // 这个会导致拷贝构造函数的执行
	cout << "Sum = " << Sum << endl;
	cout << "tm.vall" << t1.val1 << endl; // 30
	
	// (2.2) 类型转换生成的临时对象/隐式类型转换以保证函数调用成功
	CTempValue sum;
	sum = 1000; // 这里产生了一个真正的临时对象
	// (1) 用1000这个数字创建了一个类型为CTempValue的临时对象,
	// (2) 调用拷贝赋值运算符把这个临时对象里面的各个成员值赋给了sum对象
	// (3) 销毁这个临时创建的CTempValue对象
	// 调用函数太多,如何优化? --->
	CTempValue sum = 1000; // 把定义对象和给对象初值放在一行上
							// 为sum对象预留了空间/用1000构造sum对象,而且是直接构造在sum对象预留空间里. 没有创建临时对象
	
	// 隐式类型转换以保证函数调用成功
	char mystr[100] = "hello world";
	// string mystr = "hello world"; // 类型相同, 也不会产生临时对象
	int result = calc(mystr, 'o'); // 类型不同,char[], string /产生临时对象
	// c++语言只会为const引用(const string& strsource)产生临时变量,而不会为非const引用(string& strsource)这种参数产生临时变量

	// (2.3) 函数返回对象的时候
	CTempValue ts1(10, 20);
	Double(ts1); // 产生临时对象 因为返回临时对象导致占用了一个拷贝构造函数,和一个析构函数
	CTempValue ts2 = Double(ts1); // ts2吸收了Double函数返回的临时对象, 少调用了一个析构函数
	CTempValue&& ts3 = Double(ts1); // 被右值引用接管了临时对象,也不会被立即析构
									// 临时对象是一种右值

	// Double函数引起的消耗,
	// CTempValue tmp;   // 消耗一个构造函数,一个析构函数的调用
	// return tmpm;  // 产生临时对象,占用一个拷贝构造函数, 调用一个析构函数
	// return CTempValue(2 * ts.val1, 2 * ts.val2); // 这种优化节省了一个拷贝构造函数,一个析构函数

	// 再举例: 介绍知识点: 类外运算符重载
	// Time& Time::operator=(const Time& tmpTime) {.... return *this};

	mynum tm1;
	tm1.num1 = 10;
	tm1.num2 = 100;

	mynum tm2;
	tm2.num1 = 20;
	tm2.num2 = 200;

	mynum tm3 = tm1 + tm2; 

	// (1) 代码优化
	// (2) 锻炼眼神和经验(寻找临时对象)
	
	return 0;
}