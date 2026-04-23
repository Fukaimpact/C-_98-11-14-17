#include <iostream>
#include "Time03.h"

using namespace std;

extern int g_abc; //引入其他.cpp文件中定义的变量

void f() {
	cout << g_abc << endl;
}