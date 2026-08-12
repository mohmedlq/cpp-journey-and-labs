#pragma once
#include<iostream>
#include<queue>
#include"clsDate.h"

using namespace std;

class clsQueueLine
{

private:
	string _Prifx;
	int _Size;
	int _ServedClint;
	int _WitingTime;
	int _IssuedCount;
	queue<int>qq;

	string getPrefix()
	{
		return _Prifx;
	}
	void setPrefix(string prefix)
	{
		_Prifx = prefix;
	}
	__declspec(property(get = getPrefix, put = setPrefix)) string Prefix;

	int getSize() const
	{
		return _Size;

	}
	void pushSize()
	{
		qq.push(_Size);
	}
	void setSize(int size)
	{
		_Size = size;
	}
	__declspec(property(get = getSize, put = setSize)) int Size;
	void FillQueue()
	{
		for (int i = 1; i <= _Size; i++)
		{
			qq.push(i);
		}
	}
	int TickitNUmber()
	{
		if (qq.empty())
		{
			cout << "\nThere are no tickets.\n";
			system("pause");
			exit(0);
		}

		int num = qq.front(); 
		qq.pop();    
		_IssuedCount++;
		return num;
	}
	
	int WaitingClients()
	{
		return _IssuedCount-_ServedClint;
	}

public:
	clsQueueLine(string prifx, int Size)
	{
		_Prifx = prifx;
		_Size = Size;
		FillQueue();
	}
	
	void PrintInfo()
	{
		cout << "\n---------------------\n";
		cout << "   \n Queue Info \n";
	cout <<"------------------------------------- \n";
	cout << "\nPrifx   =" << Prefix<<endl;
	cout << "\nTotal Clients  =" <<_Size<<endl;
	cout << "\nServed Clients ="<<_ServedClint<<" Of "<<qq.size()<< endl;
	cout << "\nWiting Clients ="<< WaitingClients()<< endl;
		cout << "\n---------------------\n";
	}
	void IssiueTicket()
	{
		cout << "\n---------------------\n";
		cout << "\t\t " << _Prifx <<TickitNUmber() << endl<<"\n";
		cout << "Date :"<<clsDate::GetSystemDateTimeString()<<endl;
		cout << "Witing Clients =" << WaitingClients()<< endl;
		cout << "\n\n Serve Time In \n"<<_WitingTime*10<<" Minutesn\n";
		cout << "\n---------------------\n";
			}
	void Printfromltr()
	{
		cout << "Tickites ";
		for (int i =_Size ; i > 0; i--)
		{
			cout<<"--> " << _Prifx << i << " ";
		}
		cout << "\n";
	}
	void Printfromrtl()
	{
		cout << "Tickites ";
		for (int i = 1; i <= _Size; i++)
		{
			cout  << "--> " << _Prifx << i << " ";
		}
	}
	void Served()
	{
		_ServedClint++;
		_Size--;
		
	}
};
