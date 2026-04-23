#include <iostream>
#include <vector>

using namespace std;

struct student {
	int num;
};

struct conf {
	char itemname[40];
	char itemcontent[100];
};

char *getinfo(vector<conf*> &conflist, const char* itemname) {
	for (auto it = conflist.begin(); it != conflist.end(); ++it) {
		if (strcmp((*it)->itemname, itemname) == 0) {
			return (*it)->itemcontent;
		}
	}
	return nullptr; // 未找到
}

int main() {
	// 一迭代器简介
	// vector
	// 迭代器是一种遍历容器内元素的 数据类型，类似于指针 可以理解为迭代器用来指向容器中的某个元素
	// string,vecrot, [],很少用[], 更常用的访问方式就是用迭代器(更通用)
	// 通过迭代器 可以读容器中的元素值 读string中的每个字符值 还可以修改每个迭代器所指向的元素
	// ++,--
	// list,set,map,unordered_map,unordered_set 都有迭代器
	
	// 二 容器的迭代器类型
	vector<int> iv = { 1,2,3,4,5 };
	vector<int>::iterator iter; // 定义迭代器, 也必须是vector<int>类型的迭代器

	// 理解：可以先把整个的vector<int>::iterator 理解为一个整体的类型,这种类型就专门应用于迭代器
	// 当我们用这个类型定义变量iter时,这个变量iter就被称为迭代器

	// 三 迭代器begin()/end()操作 反向迭代器rbegin()/rend()操作
	// begin()/end()返回值类型就是迭代器类型 rebegin()/rend()返回值类型是反向迭代器类型
	// a) begin() 返回一个迭代器类型(可以理解成返回一个迭代器)
	iter = iv.begin(); // 如果容器中有元素,则begin返回的迭代器,指向的是容器中的第一个元素
					   // 相当于 iter指向了iv[0]
	// b) end() 返回一个迭代器类型(可以理解成返回一个迭代器)
	iter = iv.end(); // 如果容器中有元素,则end返回的迭代器,指向的是容器中的最后一个元素的下一个位置
					 // 相当于 iter指向了iv[5] (iv[5]并不存在)
	// c) 如果一个容器是空的,则begin和end返回的迭代器是相同的,都指向容器的起始位置
	vector<int> iv2; // 空容器
	vector<int>::iterator iterbegin = iv2.begin();
	vector<int>::iterator iterend = iv2.end();
	if (iterbegin == iterend) {
		cout << "iv2是一个空容器" << endl;
	}

	// d) 
	vector<int> iv = { 100,200,300 };
	for (vector<int>::iterator it = iv.begin(); it != iv.end(); ++it) {
		cout << *it << " "; // 100 200 300
	}
	
	// 反向迭代器：大家想从后往前遍历一个容器，那么反向迭代器就比较方便。
	// 反向迭代器(逆向迭代器),用的rbegin()/rend()函数来获取
	// rbegin() 返回一个反向迭代器,指向反向迭代器的第一个元素(容器的最后一个元素)
	// rend() 返回一个反向迭代器,指向反向迭代器的最后一个元素的下一个位置(容器的第一个元素的前一个位置)
	for (vector<int>::reverse_iterator rit = iv.rbegin(); rit != iv.rend(); ++rit) {
		cout << *rit << " "; // 300 200 100
	}

	// 四 迭代器运算符
	// a) *iter:返回迭代器iter所指向的元素的引用,必须要保证这个迭代器指向的是有效的容器元素
	      //不能指向end(),因为end()是末端元素的后边.也就是end()指向的是一个不存在的元素
	vector<int>::iterator iter = iv.end();
	cout << *iter << endl; // 错误,iter指向end(),不能解引用

	// b) iter++, ++iter:让迭代器指向容器中的下一个元素,已经指向end()了,再++就越界了
	vector<int>::iterator iter2 = iv.begin();
	iter2++; // 指向iv[1]
	cout << *iter2 << endl; // 200

	// c) iter--, --iter:让迭代器指向容器中的上一个元素,已经指向begin()了,再--就越界了
	vector<int>::iterator iter3 = iv.end();
	iter3--; // 指向iv[2]
	cout << *iter3 << endl; // 300

	// d) iter1 == iter2: iter1 != iter2: 判断两个迭代器是否相等
		  //指向同一个容器的同一个元素,则认为是相等的

	// e) 如何引用结构中的成员
	vector<student> sv;
	student mystu;
	mystu.num = 1001;
	sv.push_back(mystu); // 把对象mystu赋值到容器sv中

	vector<student>::iterator iterst;
	iterst = sv.begin(); //指向第一个student对象
	cout << (*iterst).num << endl; // 1001
	cout << iterst->num << endl; // 1001

	// 五 const_iterator 常量迭代器
	// const_iterator 是一种特殊的迭代器,通过它所指向的元素值不能被修改 
					  // 而不是标志这个迭代器本身不能被修改
					  // 只能读不能写  
					  // iterator可以读也可以写
	vector<int> iv = { 10,20,30 };
	// const vector<int> iv = { 10,20,30 }; // 如果容器本身是const的,则只能用const_iterator来定义迭代器
	vector<int>::const_iterator citer;
	for(citer = iv.begin(); citer != iv.end(); ++citer) {
		cout << *citer << " "; // 10 20 30
		//*citer = 100; // 错误,不能通过const_iterator修改元素值
	}

	// (5.1) cbegin()和cend()操作
	// cbegin()和cend()都返回一个const_iterator
	for (auto cit = iv.cbegin(); cit != iv.cend(); ++cit) {
		cout << *cit << " "; // 10 20 30
		// *cit = 100; // 错误,不能通过const_iterator修改元素值
	}

	// 六 迭代器失效
	vector<int> vecvalue{ 1,2,3,4,5 };
	for (auto vecitem : vecvalue) {
		cout << vecitem << " "; // 1 2 3 4 5
		// 在范围for循环中 不要修改容器的大小 否则会导致迭代器失效
		// vecvalue.push_back(100); // 错误,会导致迭代器失效
	}

	for (auto beg = vecvalue.begin(); beg != vecvalue.end(); ++beg) {
		cout << *beg << " "; // 1 2 3 4 5
		// 在用迭代器遍历容器时 不要修改容器的大小 否则会导致迭代器失效
		// vecvalue.push_back(200); // 错误,会导致迭代器失效
	}
	// 在操作迭代器的过程中(使用了迭代器的这种循环体),千万不要改变vector容器的容量
	// 不要删除或增加vector容器中的元素,否则会导致指向容器元素的指针,引用,迭代器失效
	// 失效就表示不能再代表任何容器中的元素了 一旦使用了失效的迭代器,程序就会崩溃

	//vector,list,map

	for (auto beg = vecvalue.begin(), end = vecvalue.end(); beg != end; ++beg) {
		vecvalue.push_back(100); // 正确,因为end是在循环开始前获取的,不会失效
		break;
	}
	for (auto beg = vecvalue.begin(), end = vecvalue.end(); beg != end; ++beg) {
		cout << *beg << " "; // 1 2 3 4 5 100
	}

	// (6.1) 灾难程序演示1
	vector<int> vec = { 1,2,3,4,5 };
	auto beg = vec.begin();
	auto end = vec.end();
	while (beg != end) {
		cout << *beg << " "; // 1 2 3 4 5
		vec.insert(beg, 100); //插入新值，第一个参数为插入位置，第二个参数为插入的元素
		// 这个插入 肯定会导致迭代器失效 比如begin,end失效
		// 不明确哪个迭代器失效了,最明智的做法,就是我们只要一插入数据 插入完就break出循环体
		break; // 最明智的做法,插入完就break出循环体
		++beg; // 不要忘记,并且要放在循环末尾
	}

	beg = vec.begin();
	end = vec.end();

	while (beg != end) {
		cout << *beg << " "; // 1 2 3 4 5 100
		++beg; // 不要忘记,并且要放在循环末尾
	}

	// 如果不想要break出循环体,那么就要重新获取begin和end
	vector<int> vec = { 1,2,3,4,5 };
	auto beg = vec.begin();
	int icount = 0;
	while (beg != vec.end()) { // 每次都重新获取end
		beg = vec.insert(beg, icount + 20); 
		icount++;
		if (icount > 10) 
			break; // 插入完就break出循环体
		++beg; 
	}

	beg = vec.begin();
	auto end = vec.end();

	while (beg != end) {
		cout << *beg << " "; // 20 21 22 23 24 25 26 27 28 29 30 1 2 3 4 5
		++beg; // 不要忘记,并且要放在循环末尾
	}

	// (6.2) 灾难程序演示2
	vector<int> iv = { 1,2,3,4,5 };
	for (auto iter = iv.begin(); iter != iv.end(); ++iter) { //错误写法
		iv.erase(iter); //erase 函数，移除iter位置上的元素 饭hi下一个元素位置
	}
	vector<int>::iterator iter = iv.begin();
	while(iter != iv.end()) {
		iv.erase(iter); 
	}
	// 比较安全有效，简单粗暴的vector删除写法
	while (!iv.empty()) {
		auto iter = iv.begin(); //因为不为空 所以返回begin()是没有问题的
		iv.erase(iter); // 删除该位置上的元素
	}

	// 七 范例演示
	// (7.1) 用迭代器遍历一下string类型数据
	string str("Hello, World!");
	for (auto it = str.begin(); it != str.end(); ++it) {
		*it = toupper(*it); // 转成大写
	}

	cout << str << endl; // HELLO, WORLD!

	// (7.2) vector容器常用操作与内存释放
	// 实践程序
	// ServerName = 1区  //表示服务器名称
	// ServerID = 100000 //表示服务器ID
	conf* pconf1 = new conf;
	strcpy_s(pconf1->itemname, sizeof(pconf1->itemname), "ServerName");
	strcpy_s(pconf1->itemcontent, sizeof(pconf1->itemcontent), "1区");

	conf* pconf2 = new conf;
	strcpy_s(pconf2->itemname, sizeof(pconf2->itemname), "ServerID");
	strcpy_s(pconf2->itemcontent, sizeof(pconf2->itemcontent), "100000");

	vector<conf*> conflist;
	conflist.push_back(pconf1); // [0]
	conflist.push_back(pconf2); // [1]

	char* p_tmp = getinfo(conflist, "ServerName");
	if (p_tmp != nullptr) {
		cout << "ServerName=" << p_tmp << endl; // ServerName=1区
	}

	// 释放内存 自己new的就要自己释放 否则会造成内存泄露
	std::vector<conf*>::iterator pos;
	for(pos = conflist.begin(); pos != conflist.end(); ++pos) {
		delete (*pos); // 释放conf结构体内存 *pos才是那个指针
	}
	conflist.clear(); // 清空vector容器(要不要都行 系统会在结束后释放)

	return 0;
}