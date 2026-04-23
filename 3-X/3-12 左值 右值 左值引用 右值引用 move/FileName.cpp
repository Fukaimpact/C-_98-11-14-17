#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
	// 一: 左值和右值
	int a = 10; // 对象:一块内存区域; a是一个左值

	// 左值: 可以出现在赋值运算符左边的表达式; 它能够代表 一个地址; 可以对它进行取地址操作; 可以被赋值
	// 右值: 不能出现在赋值运算符左边的表达式

	// 结论:
	// c++的一条表达式,要么就是左值,要么就是右值,不能既是左值又是右值
	// 左值有的时候能够被当作右值使用
	a = a + 1; // a 是个左值,不是个右值,虽然它出现在了等号右边
		// a用在等号右边的时候,,我们说a有一种右值属性(不是右值)
		// a出现在等号左边,用的是a代表的内存中的地址,我们说a有一种左值属性
	// 一个左值,它可能同时具有左值属性和右值属性

	// 用到左值的运算符有哪些:
	// a) 赋值运算符: =, +=, -=, *=, /=, %=
	int a;
	printf("%d\n", a); // printf函数的第一个参数是一个格式字符串,它是一个字符串字面量,字符串字面量是一个左值
	// 整个赋值语句的结果依然是左值.
	(a = 4) = 8;

	// b) 取地址运算符: &
	int a = 10;
	&a; // a是一个左值,我们对a取地址,得到a所在内存的地址

	// c) string, vector, 下标[]都需要左值
	string ab = "hello";

	vector<int>::iterator iter;
	iter++; // iter是一个左值,我们对iter进行迭代器的自增操作

	ab[0];

	// d) 通过看一个运算符在一个字面值上能不能操作,我们就可以判断运算符是否用到的是左值
	// i++; 5++;

	// 左值表达式，右值表达式，右值表达式，说的就是右值。
	// 左值:代表一个地址,所以左值表达式的求值结果,就得是一个对象,就得有地址.
		// 求职结果为对象的表达式,不代表一定是左值,具体再分析.
	// 100:右值


	// 二: 引用分类
	int value = 10;
	int& refval = value;
	refval = 13; // value = 13;
	// 三种类型的引用:
	// (1) 左值引用(绑定到左值);
	// (2) const引用(常量引用),也就是左值引用.我们不希望改变值的对象。
	const int& refval2 = value; // const int& refval2 = 10;
	// refval2 = 15; // error: assignment of read-only reference 'refval2'
	// (3) 右值引用(绑定到右值)：他是个引用
	int&& refrightvalue = 10; // 绑定到一个常数。(右值引用只能绑定到右值,不能绑定到左值
	refrightvalue = 15; // 右值引用是个引用,所以它也是一个左值,我们可以对它进行赋值操作

	// 三: 左值引用
	// 引用左值,绑定到左值上
	char* p = nullptr; // 有空指针
	// 没有空引用的说法,所以左值引用初始化的时候,必须绑定到一个对象上,不能绑定到一个空指针上
	int a = 1;
	int& b{ a };
	int& c; // 错误,引用必须要初始化 error: declaration of reference variable 'c' requires an initializer
	int& c = 1; // 不可以,左值引用不能绑定到一个右值上
	const int& c = 1; // 可以,常量引用可以绑定到一个右值上
	int tempvalue = 1;
	const int& c = tempvalue; // 常量引用可以绑定到一个左值上

	// 四: 右值引用: 就是引用右值,绑定到右值上
	// 必须是绑定到右值的引用
	// && 希望用右值引用来绑定一些即将销毁的或者是一些临时的对象
	int&& rref = 10; // 右值引用大家理解成一个对象的名字

	// 能绑定到左值上的引用,一般都不能绑定到右值
	int value = 10;
	int&& rref = value; // error: cannot bind rvalue reference of type 'int&&' to lvalue of type 'int'

	string str{ "hello" };
	string& r1{ str }; // 左值引用,绑定到一个左值上
	string& r2{ "hello" }; // 不可以,左值引用不能绑定到临时变量 error: cannot bind non-const lvalue reference of type 'std::string&' to an rvalue of type 'std::string'
	const string& r3{ "hello" }; // 可以,常量引用可以绑定到一个右值上
		// const引用不但可以绑定到右值,还可以执行到string的隐式类型转换并将得到的值放到string临时变量上
	string&& r4{ "hello" }; // 右值引用,绑定到一个右值上
	string&& r5{ str }; // 不可以,右值引用不能绑定到左值 error: cannot bind rvalue reference of type 'std::string&&' to lvalue of type 'std::string'

	int i = 10;
	int& r1 = i; // 左值引用,绑定到一个左值上
	int&& r2 = i; // 不可以,右值引用不能绑定到左值 error: cannot bind rvalue reference of type 'int&&' to lvalue of type 'int'
	int&& r3 = i * 100; // 可以,右值引用可以绑定到一个右值上
		// i * 100 是一个右值表达式,它的求值结果是一个右值,所以我们可以用一个右值引用来绑定它
	int& r4 = i * 100; // 不可以,左值引用不能绑定到一个右值上 error: cannot bind non-const lvalue reference of type 'int&' to an rvalue of type 'int'
	const int& r5 = i * 100; // 可以,常量引用可以绑定到一个右值上
	int&& r6 = i * 100; // 可以,右值引用可以绑定到一个右值上

	// 总结: 
	// 返回左值引用的函数,连通赋值,下标,解引用和前置递增递减运算符(--i),都是返回左值表达式的例子,我们可以将一个左值引用绑定到这类表达式的结果上
	// 返回非引用类型的函数,连同算术,关系,位,以及后置递增运算符(i--),都生成右值,不能将一个左值引用绑定到这类表达式上
		// 但是我们可以将一个const的左值引用或者一个右值引用绑定到这类表达式上

	++i; // 左值表达式, ++i直接给变量i+1,然后返回i本身
	// 因为i是变量,所以可以被赋值
	int i = 100;
	(++i) = 199; // i被赋值成199了

	// i++ 是一个右值表达式,它的求值结果是一个右值,所以我们不能将一个左值引用绑定到i++上
	// i++ 先产生一个临时变量_tmepi,记录i(_tmepi = i)的值用于使用的目的,再给i+1,接着返回这个临时变量.临时变量这个东西,是右值
	(i++) = 199; // error: cannot bind non-const lvalue reference of type 'int&' to an rvalue of type 'int'

	int i = 1;
	int&& r1 = i++; //成功绑定右值, 但是此后r1的值和i没有关系.
	i += 5;

	int& r2 = i++; // 不可以绑到右值表达式上 error: cannot bind non-const lvalue reference of type 'int&' to an rvalue of type 'int'
	int& r3 = ++i; // r3绑到i上,r3就变成i的别名了,所以r3和i是同一个东西
	int&& r4 = ++i; // 不可以,优质不能绑定左值表达式

	// 重点强调:
	// (1) r1虽然是右值引用(绑定到了右值),但是r1本身是左值(你要把r1看成一个变量).因为他在=左边呆着
	int& r5 = r1; // r1是一个左值,所以我们可以将一个左值引用绑定到r1上
	int&& r6 = r1; // r1是一个左值,所以我们不能将一个右值引用绑定到r1上 error: cannot bind rvalue reference of type 'int&&' to lvalue of type 'int'

	// (2) 所有变量,看成左值,因为他们是有地址的,而且你用右值引用也绑定不上
	int&& r11 = i; // error: cannot bind rvalue reference of type 'int&&' to lvalue of type 'int'

	// (3) 任何函数里面的形参都是左值. void f(int i, int&& w): w是右值引用,但w本身是左值
	// (4) 临时对象都是右值,下届详细解释临时对象.
	// (4.1) 右值引用的引入目的
	// a) c++11引入, && ,代表一种新数据类型,引用新数据类型肯定有目的.
	// b) 提高程序运行效率.把拷贝对象变成移动对象来提高程序运行效率
	// c) 移动对象如何发生. &&(应付移动构造函数,应付移动赋值运算符用的)   & 

	// 五: std::move函数
	// c++11标注库里的新函数
	// std::move : 移动. 实际上根本没有做移动的操作.
	// std::move函数的作用: 将一个左值强制转换成一个右值,让它具有右值属性. 带来的结果就是我一个右值可以绑上去了
	int i = 10;
	int&& ri20 = std::move(i); // 把一个左值转换成一个右值 std::move(i)是一个右值表达式,它的求值结果是一个右值,所以我们可以用一个右值引用来绑定它
	i = 20;
	ri20 = 30; // ri20就代表i了
	int&& ri6 = 100;
	int&& ri8 = ri6;
	int&& ri8 = std::move(ri6); // 绑定成功
	ri6 = 68;
	ri8 = 88; // ri8和ri6是同一个东西,所以ri6和ri8的值都是88了

	string st = "hello";
	const char* pst = st.c_str();
	string def = std::move(st); // def 是一个 "hello", st是一个空字符串了
	// 但这是string里的移动构造函数把st的内容移动到def里了, std::move函数只是把st的内容移动到了def中去了,而是std::move做的,而这个过程是通过拷贝进行的,
	const char* pdef = def.c_str();

	string&& def = std::move(st); // 不会触发移动
	st = "world"; //  一般使用std::move函数后,里面的参数(st)就不应该再使用了
	def = "hello world"; // 两个东西又绑定到一起了

	// 六: 左值右值总结说明
	// 右值引用尽量绑定临时变量,或一个即将销毁的对象上



	return 0;
}