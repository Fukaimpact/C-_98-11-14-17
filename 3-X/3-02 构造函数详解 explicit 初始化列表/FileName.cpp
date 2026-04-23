#include <iostream>
#include "Time02.h"

using namespace std;

void func1(Time myt) {

}

int main() {
	// 一 构造函数: 是一种特殊的成员函数,名字和类名相同，我们在创造类的对象的时候
				   // 这个特殊的成员函数会被自动调用.这个成员函数就叫"构造函数"
				   // 因为构造函数会被系统自动调用,所以我们可以简单的理解成:构造函数的目的就是初始化类对象的数据成员
	// (1) 构造函数没有返回值类型,也不写void.这是构造函数的特殊之处
	// (2) 不可以手工调用构造函数,否则编译就会出错
	// (3) 正常情况下,构造函数应该被声明为public,因为我们创建一个对象时,系统要替我们调用构造函数,
			//这说明构造函数必须是public的,否则系统无法访问这个构造函数
			//因为类缺省的成员是私有成员,所以我们必须显式地把构造函数声明为public
	// (4) 构造函数中如果有多个参数,则我们创建对象的失手也要带上这些参数

	Time myTime1 = Time(12, 14, 48); // 创建Time类的对象myTime
	Time myTime2(10, 20, 30); 
	Time myTime3 = Time(8, 16, 24); 
	Time myTime4{ 6, 12, 18 }; 
	Time myTime5 = Time{ 6, 12, 18 };
	Time myTime6 = { 6, 12, 18 };

	// 二 多个构造函数：一个类中可以有多个构造函数，可以为类对象的创建提供多种初始化方法，
					// 但多个构造函数的函数名必须相同，参数列表必须不同，这样编译器才能区分它们。

	Time myTime11 = Time(); // 创建Time类的对象myTime
	Time myTime12; // Time myTime12(); 错误
	Time myTime13 = Time(); 
	Time myTime14{}; 
	Time myTime15 = Time{};
	Time myTime16 = {};

	// 对象拷贝
	Time myTime20; 
	// 后面四个不调用无参的构造函数,他们调用的不是传统意义上的构造函数,调用的是拷贝构造函数
	Time myTime21 = myTime20; 
	Time myTime22(myTime20);
	Time myTime23{ myTime20 };
	Time myTime24 = { myTime20 };

	// 三 函数默认参数
	// 规定:
	// (1) 默认值只能放在函数声明中,除非该函数没有函数声明
	// (2) 在具有多个参数的函数中指定默认值时,默认参数都必须出现在不默认参数的右边,
		// 一旦某个参数开始定制默认值,他右边的参数必须指定默认值
	Time myTime31 = Time(12, 14); // 有了默认值 只用提供两个参数
	Time myTime32(10, 20);
	Time myTime33 = Time(8, 16);
	Time myTime34{ 6, 12 };

	// 四 隐式转换和explicit
	// 编译系统,在私下干了很多我们不知道和不了解的事
	Time myTime40 = 14; // 定义了单参数的构造函数后,不再报错
		// 编译系统肯定有个行为,把14这个数字 转换成了一个Time类型
	Time myTime41 = (12, 12, 24, 22); // 也调用单参数的构造函数 选中了 最后一个数

	func1(16); // 16被转换成了一个临时的Time对象导致func1的调用能够成功
				// 含糊不清 存在临时对象隐式转换问题

	Time myTime100 = { 16 }; // 写法正常,带一个参数
	Time myTime101 = 16; // 含糊不清,存在临时对象隐式转换

	// 是否可以强制系统 明确要求构造函数不能进行心事类型转换
	// 如果构造函数声明中带有explicit,则这个构造函数只能用于初始化和显示类型转换:

	// 带三个参数的构造函数添加explicit
	Time myTime51 = Time(12, 14, 48); // 创建Time类的对象myTime
	Time myTime52(10, 20, 30);
	Time myTime53 = Time(8, 16, 24);
	Time myTime54{ 6, 12, 18 };
	Time myTime55 = Time{ 6, 12, 18 };
	// Time myTime56 = { 6, 12, 18 }; //报错了 隐式类型转换 复制列表初始化

	// 带一个参数的构造函数添加explicit
	// 对于单参数的构造函数,一般都声明explicit,除非有特殊原因
	Time myTime100 = { 16 }; // 隐式类型转换
	Time myTime101 = 16; // 隐式类型转换
	func1(16);

	Time myTime100 = Time{ 16 }; 
	Time myTime101 = Time(16); 
	func1(Time(16));

	// 无参数的构造函数添加explicit
	Time myTime111 = Time(); 
	Time myTime112;
	Time myTime113 = Time();
	Time myTime114{};
	Time myTime115 = Time{};
	Time myTime116 = {}; // 不可以进行隐式类型转换 
	func1(Time{}); //可以

	// 五 构造函数初始化列表
	// (1) 显得高大上
	// (2) 效率上更高  // 这种写法是初始化,大括号里是赋值,大括号里的写法相当于放弃了初始化机会,让系统随便填了一个值,再去赋值
	Time  myTime = Time(12, 14, 14);
	





	return 0;
}