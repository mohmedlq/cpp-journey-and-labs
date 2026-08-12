#include<iostream>
#include"clsDblLinkedList.h"
#include"clsQueue.h"
#include"clsDynamicarray.h"
#include"clsStack.h"
#include"clsMyString.h"
using namespace std;
int main()
{
	
	clsDblLinkedList<string>obj2;
	obj2.insertatbigining("A");
	obj2.insertatbigining("B");
	obj2.insertatlast("C");
	obj2.update(1,"M");
	cout<<"\nThe Last Value ",cout << obj2.FindLast()<<endl;
	obj2.printnode();
	cout <<endl<< " Linked Lists" << endl;
	clsQueue<int>obj;
	obj.Push(10);
	obj.Push(20);
	obj.Push(30);
	obj.Print();
	cout << "\nSize is: " << obj.Size() << endl;

	clsQueue<string>obj1;
	obj1.Push("A");
	obj1.Push("B");
	obj1.Push("C");
	obj1.Print();
	cout << "\nSize is: " << obj1.Size() << endl;
	clsStack<int>obj3;
	obj3.Push(100);
	obj3.Push(200);
	obj3.Push(300);
	obj3.Print();
	cout << "\nSize is: " << obj3.Size() << endl;
	clsStack<string>obj4;
	obj4.Push("X");
	obj4.Push("Y");
	obj4.Push("Z");
	obj4.Print();
	cout << "\nSize is: " << obj4.Size() << endl;

	return 0;
}