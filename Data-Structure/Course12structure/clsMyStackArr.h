#pragma once
#include<iostream>
#include"clsDynamicarray.h"
#include"clsMyQueueArr.h"
using namespace std;
template<class T>
class clsMyStackArr :public clsMyQueueArr<T>
{
protected:
	clsDynamicArray<T> obj;
public:
	void Push(T Value)
	{
		clsMyQueueArr<T>::obj.IsnertAtBigianning(Value);
	}
	T Top()
	{
	return	clsMyQueueArr<T>::front();
	}
	T Bottom()
	{
	return	clsMyQueueArr<T>::back();
	}
	

};

