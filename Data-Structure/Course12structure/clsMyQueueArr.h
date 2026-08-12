#pragma once
#include"clsDynamicarray.h"
#include<iostream>
using namespace std;
template<class T>
class clsMyQueueArr
{
protected:
	clsDynamicArray<T> obj;
public:
	void push(T number)
	{
		obj.IsnertAtEnd(number);
	}
	void Print()
	{
		obj.PrintList();
	}
	T Size()
	{
		return obj.Size();
	}
	void pop()
	{
		obj.Deletefirst();
	}
	T front()
	{
		return obj.GetItem(0);
	}
	T back()
	{
		return obj.GetItem(Size() - 1);
	}
	T GetItem(int index)
	{
		return obj.GetItem(index);
	}
	void Reverse()
	{
		obj.Reverse();
	}
	void UpdateItem(int index, T newitem)
	{
		obj.InsertAt(index, newitem);
	}
	void InsertAfter(int index, T newitem)
	{
		obj.InsertAfter( index,  newitem);
	}
	void InsertFront(T index)
	{
		obj.InsertAt(0,index);
	}
	void InsertBack(T index)
	{
		obj.IsnertAtEnd(index);
	}
	void Clear()
	{
		obj.Clear();
	}
	

	
};

