#include <iostream>
#include <vector>

using namespace std;

class TestInt { // 保存0-100之间的一个数字
public:
	// 定义一个函数指针类型,代表的函数带一个int形参,没有返回类型的
	// typedef void(*tfpoint)(int);
	using tfpoint = void(*)(int);  // 两个都行
public:
	static void mysfunc(int vl) { // 静态成员函数
		int test;
		test = 1;
	}
	// 新的类型转换运算符,能 本类类型对象 转换成一个函数指针类型
	operator tfpoint() { // const不是必须加的,所以这里不加
		// 必须要返回一个函数指针
		return mysfunc; // 函数地址(函数名)作为函数指针类型返回即可
	}

public:
	// explicit 关键字的作用:禁止隐式类型转换,只能进行显式类型转换
	// explicit TestInt(int x = 0) : m_i(x) { //类型转换构造函数,本构造函数就可以 将一个int数字转换成类类型TestInt
	TestInt(int x = 0) : m_i(x) {
		if(m_i < 0) m_i = 0;
		else if (m_i > 100) m_i = 100;
	}
	//类型转换运算符,将TestInt对象转换成其他类型
	//operator int() const { //类型转换运算符,将TestInt对象转换成int类型  // 谨慎使用
	explicit operator int() const { // explicit: 禁止编译器为我们做 隐式类型转换
		return m_i;
	}

	/*operator double() const {

	}*/

	int m_i;
};

class CT1 {
public:
	CT1(int ct) {} // 类型转换构造函数
};

class CT2 {
public:
	CT2(int ct) {} // 类型转换构造函数
};

void testfunc(const CT1& C) {}; 
void testfunc(const CT2& C) {};

class CT {
public:
	void ptfunc(int tmpvalue) {
		cout << "ptfunc普通成员函数被调用,value=" << tmpvalue << endl;
	}
	// 类中有虚函数则编译器会给该类生成虚函数表
	virtual void virtualfunc(int tmpvalue) {
		cout << "virtualfunc虚成员函数被调用,value=" << tmpvalue << endl;
	}
	static void staticfunc(int tmpvalue) {
		cout << "staticfunc静态成员函数被调用,value=" << tmpvalue << endl;
	}
	int m_a; // 普通成员变量
	static int m_stca; // 声明: 静态成员变量,属于类,不属于对象.
};

int CT::m_stca = 1; // 静态成员变量的定义

int main() {
	// 我们需要通过 转换构造函数 , 和 类型转换运算符 来做到 类型转换
	// 一: 类型转换构造函数,比如,他们能把一个数字 转换成一个类对象
	// 构造函数种类: 常规不带参数的(默认构造函数),带一个参数,带两个参数...
		// 拷贝构造函数,移动构造函数
	// 特点回顾:
	// a) 以类名作为函数名
	// b) 没有返回值,也不写void
	// 有一种构造函数 叫 类型转换构造函数, 主要能力是:它可以将某个其他的数据类型转换成该类类型的对象
		//类型转换构造函数的特点:
		// a) 只有一个参数(或者有多个参数,但从第二个参数开始都有默认值),该参数又不是本类的const引用. (const &A), 
			// 该参数其实就是待转换的数据类型,所以显然待转换的数据类型都不应该是本类的const引用
		// b) 在类型转换构造函数中,我们要指定转换的方法(再这个函数中要干什么)
	// TestInt t1 = 10; // 隐式类型转换，将数字12转换成了TestInt对象（调用了类型转换构造函数）
			// 编译器用10这个主子通过调用TestInt类的类型构造函数来创建一个临时的TestInt对象,并把这个对象构造到t1这个对象的预留空间里
	TestInt t1 = TestInt(10); // 这也是调用类型转换构造函数
	TestInt t2(20); // 调用了类型转换构造函数,但这里没有进行隐式类型转化

	// 类型转换运算符,也叫类型转换函数: 能力和 类型转换构造函数相反
	// 它的作用是:它能够将 一个类对象 转换成 其他数据类型
	// 格式:
	// operator type() const:
	// a) const 是可选项,const表示一般不应该改变待转换对象内容,但不是必须有const
	// b) type : 表示要转换成的目标数据类型. 只要是能够作为函数返回的类型,都可以; 数组指针,函数指针,引用等等类型也都可以
	// c) 类型转换运算符,没有形参(形参列表为空), 因为类型转换运算符都是隐式执行的,所以根本也没有办法给他传递参数
		// 同时,也不能指定返回类型,但是,他却能返回一个type指定的类型的值的
	// d) 必须定义为类的成员函数,不能定义为全局函数
	TestInt t3 = 12;
	TestInt t4;
	t4 = 6; // 编译器用6生成临时的TestInt对象(调用TestInt类型转换构造函数),又调用赋值运算符把临时对象的内容给了t4

	// int k = t4 + 5; // 11: 调用operator int() const将t4转换成了int,在和5做加法运算,结果给k
					// t4转int是隐式类型转换
	int k = static_cast<int>(t4) + 5; // 11 调用operator int const 将ti2转换成了int
	int k2 = t4.operator int() + 5; // 11: 显式调用operator int() const,没有形参,
	
	// (2.1) 显示的类型转换运算符 explicit
	// (2.2) 有趣范例: 
	TestInt myi(13);
	myi(123); // 看起来是个可调用对象的感觉 
		// 相当于调用了两个函数:1) 类型转换运算符[转换成函数指针类型] 2) 通过函数指针调用具体的函数
	(myi.operator TestInt::tfpoint())(123);

	// 三: 类型转换的二义性问题
	// 二义性 : 这么干也行,那么干也行, 导致编译器不知道该怎么办,所以 编译器只能报错
	TestInt aa;
	// int abc = aa + 123;  // 二义性 可以转换成整型,也可以转换成指针
	// 建议: 在一个类中,尽量只出现一个类型转换
	// testfunc(101); // 二义性,因为101是个int类型,可以转换成CT1对象,也可以转换成CT2对象
	testfunc(CT1(101)); // 明确调用的是void testfunc(const CT1 &C) {}; 这种手段表明你的代码设计的不好

	// 四: 类成员函数指针 : 是个指针,指向类成员函数
	
	// (4.1) 对于普通成员函数 的函数指针
	// 格式: 类名::*函数指针变量名   来声明普通成员函数指针
			// &类名::成员函数名    来获取类成员函数地址, "这是个真正的内存地址";
	// 定义一个普通的类成员函数指针
	void (CT:: * mytpotintpt)(int); // 一个类成员函数指针变量的定义,变量名字为myfpotintpt
	mytpotintpt = &CT::ptfunc; // 类成员函数指针变量myfpointpt被赋值
	// 大家注意: 成员函数是属于类的,不属于类对象,只要有类在就有成员函数地址在
	// 但是若要使用这个成员函数指针,就必须要把他绑定到一个类对象上才能调用
	// 使用函数指针的格式: "类对象名.*函数指针变量名"来调用,如果是个对象指针,则调用格式"指针名->*函数指针变量名"来调用
	CT ct, * pct;
	pct = &ct;
	(ct.*mytpotintpt)(100); // 对象ct,调用指针变量myfpointpt所指向的成员函数: ptfunc;
	(pct->*mytpotintpt)(200); //对pct所指的对象,调用指针变量myfpointpt所指向的成员函数: ptfunc;
		// 注意:圆括号是必要的 (100) 优先级高
	
	// (4.2) 对于虚函数
	void (CT:: * mytpotintvirtual)(int) = &CT::virtualfunc; // "这是个真正的内存地址";
	// 也必须要绑定到类对象上才能调用
	(ct.*mytpotintvirtual)(100);// 对象ct,调用指针变量mytpotintvirtual所指向的成员函数: virtualfunc;
	(pct->*mytpotintvirtual)(200);//对pct所指的对象,调用指针变量mytpotintvirtual所指向的成员函数: virtualfunc;
	
	// (4.3) 对于静态成员函数
	// 使用 "*函数指针变量名" 来声明静态成员函数指针,使用"&类名::成员函数名"来获取类成员函数地址. 这个也是真正的地址
	// 定义一个静态的类成员函数指针并赋值
	void(*myfpointstatic)(int) = &CT::staticfunc;
	myfpointstatic(100); // 直接使用静态成员函数指针名即可调用

	// 五: 类成员变量指针
	// (5.1) 对于普通成员变量
	int CT::*mp = &CT::m_a; // 定义一个类成员变量指针(有偏移量), 注意这种写法
				// 0xcccccccccccccccc , 并不是真正意义上的指针
				// 他不是指向内存中某个地址,而是该成员变量,与该类对象指针之间的偏移量

	CT ctestmp; // 当生成类对象时,如果这个类中有虚函数表,则对象中,就会有一个指向这个虚函数表的指针,这个指针占有4个字节
	ctestmp.*mp = 189; // 通过类成员变量指针来修改成员变量值,等价于ct.m_a  = 189;

	// (5.2) 对于静态成员变量
	// 这种执行静态成员变量的指针,是有真正的内存地址的
	int* stcp = &CT::m_stca; // 定义一个静态成员变量指针
	*stcp = 234; // 等价于CT::m_stca = 234;
	cout << *stcp << endl; //  234

	// 六: 总结
	// c++对象模型(高级的知识)







	return 0;
}