#pragma once
#include<iostream>
#include"clsDblLinkedList.h"
using namespace std;
template<class T>
class clsQueue
{
protected:
	clsDblLinkedList<T>obj;
public:

	void Print()
	{
		obj.printnode();
	}
	int Size()
	{
	return obj.Size();
	}
	void Pop()
	{
		obj.DeleteFirst();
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
	void UpdateItem(int item, T newitem)
	{
		obj.UpdateItem(item,newitem);
	}
	void InsertAfter(int item, T insert)
	{
		obj.InsertAfter(item,insert);
	}
	void InsertFront(T index)
	{
		obj.insertatbigining(index);
	}
	void InsertBack(T index)
	{
		obj.insertatlast(index);
	}
	void Clear()
	{
		obj.Clear();
	}
	void Push(T number)
	{
		obj.insertatlast(number);
	}
};
