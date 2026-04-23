#include <iostream>
#include <vector>
#include <string>

struct student {
	int num;
};

using namespace std;

int main() {
	// 一 vector类型简介: 标注库:集合或动态数组.可以把若干对象放在里面
	// vector能把其他对象装起来 也被称为容器
	vector<int> vjihe; //表示这个vjihe里面保存的是int型数据(int型对象)
	// <int>:类模板 vextor本身就是个类模板,<int>实际上就是类模板的实例化的过程
	// vector 当成类型(残缺的类类型)
	// vector <int>: 在vector之后加一对<>,<>内部放上类型信息.

	vector<student> studlist;

	vector< vector<string> > strchuan; //可以 集合里每一个元素又都是一个vector<string>对象 集合套集合
	vector<int*> intpvec; //集合里每一个元素都是int型指针
	// 不能往vextor里装引用
	// vector<int&> intrefvec; //错误 引用是个别名 不是个对象 不是对象不能往vector里面放

	// 二 定义和初始化vector对象
	// a) 空vector
	vector<string> mystr; //定义了一个string类型的空的vector对象 mystr
	// push_back()成员函数 往vector对象里添加元素
	mystr.push_back("hello");
	mystr.push_back("world");

	// b) 元素拷贝的初始化方式
	vector<string> mystr2(mystr); //把mystr元素拷贝给了mystr2
	vector<string> mystr3 = mystr; //把mystr元素拷贝给了mystr3

	// c) c++11标准 支持列表初始化, 用{}括起来
	vector<string> mystr4 = { "hello", "world" };

	// d) 指定元素个数和初始值的初始化方式. 有元素数量概念的东西,一般会用圆括号
	vector<int> myintvec(5, 10); //创建5个int类型的元素,每个元素初始值都是10
	vector<string> mystrvec(3, "hello"); //创建3个string类型的元素,每个元素初始值都是"hello"

	vector<int> ijihe2(20); // 20个元素 每一个元素都为零
	vector<string> strjihe2(10); //10个元素 每一个元素都是空字符串

	// e) 多种初始化方式, ()一般表示对象中元素数量这么一个概念 {}一般表示元素内容这么个概念.但不绝对
	vector<int> i1(10); //10个元素 每一个元素是缺省的0
	vector<int> i2{ 10 }; //1个元素 元素内容是10
	vector<string> snor{ "hello" }; //1个元素 元素内容是"hello"
	vector<string> snor2{ 3 }; //3个元素 每一个元素都是空字符串
	vector<string> snor3{ 3, "hello" }; //3个元素 每一个元素内容都是"hello"
	vector<int> i3(10, 1); //10个元素 每一个元素内容都是1
	vector<int> i4{ 10, 1 }; //2个元素 元素内容分别是10和1 等同于初始化列表
	// 想要正常的通过{}进行初始化,那么{}里面的值的类型,必须要跟vector后边这个<>里面的元素类型相同


	// 三 vector对象上的操作: 最常用的是不知道vector里面有多少元素. 需要动态增加/减少
	// 所以,一般先创建空vector
	// vector很多操作和string很类似
	// 
	// a) 判断时候为空 empty(),返回bool值
	vector<int> ivec;
	if (ivec.empty()) {
		cout << "ivec is empty" << endl;
	}
	else {
		cout << "ivec is not empty" << endl;
	}

	//  b) push_back() 在vector对象末尾添加元素
	ivec.push_back(10);
	ivec.push_back(20);
	
	// c) size() 返回vector对象中元素的个数
	cout << "ivec size: " << ivec.size() << endl;

	// d) clear() 清空vector对象中的所有元素
	ivec.clear();
	cout << "ivec size after clear: " << ivec.size() << endl;

	// e) v[n] 返回v中第n个元素 下标从0开始,必须小于.size(),否则越界,编译器不会检查越界
	cout << "mystr4[0]: " << mystr4[0] << endl;
	cout << "mystr4[1]: " << mystr4[1] << endl;

	// f) = 赋值
	vector<int> ivec2;
	ivec2.push_back(100);
	ivec2 = ivec; //把ivec的元素赋值给ivec2, 原来的值100被覆盖掉
	ivec2 = { 1, 2, 3, 4, 5 }; //用初始化列表给ivec2赋值 原来的值被覆盖掉

	// g) == != 比较两个vector对象是否相等
	//  只有当两个vector对象中元素个数相等,并且每一个位置上的元素都相等,那么这两个vector对象才相等
	vector<int> ivec3;
	ivec3 = ivec;
	if (ivec3 == ivec) {
		cout << "ivec2 equal ivec3" << endl;
	}
	else {
		cout << "ivec2 not equal ivec3" << endl;
	}
	ivec3.push_back(6); //ivec2增加了一个元素
	if (ivec3 != ivec) {
		cout << "ivec2 not equal ivec3" << endl;
	}
	ivec3.clear();
	ivec.clear();
	if (ivec3 == ivec) {
		cout << "ivec2 equal ivec3" << endl; //两个都是空的 输出
	}
	else {
		cout << "ivec2 not equal i-vec3" << endl;
	}

	// h) 范围for的使用
	vector<int> vecvalue{ 1,2,3,4,5 };
	for (auto& vecitem : vecvalue) { // 引用方式 修改每一个元素
		vecitem *= 2; //把每一个元素都乘以2
	}

	for (auto vecitem : vecvalue) { //值方式 不能修改每一个元素
		cout << vecitem << " "; //输出每一个元素
	}


	// 四 范围for进一步讲解
	for (auto vecitem : vecvalue) {
		vecvalue.push_back(100); //错误 在范围for里面不能修改容器的大小
		//会导致未定义行为
		cout << vecitem << " ";
	}  // 结论: 在范围for里面不能修改容器的大小(增加/删除都不可以)

	return 0;
}