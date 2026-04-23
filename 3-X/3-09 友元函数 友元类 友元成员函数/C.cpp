#include "C.h"
#include "A.h"

using namespace std;


void C::callCAF(int x, A& a) {
	a.data = x;
	cout << a.data << endl;
}

void C::callCAF2(A& a) {
	a.data; //´íÎó
}

