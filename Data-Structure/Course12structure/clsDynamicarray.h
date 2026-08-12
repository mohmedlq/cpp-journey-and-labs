#pragma once

#include <iostream>
using namespace std;

template <class T>
class clsDynamicArray
{

protected:
    int _Size = 0;
    T* _TempArray;
  
public:
    T* OriginalArray;
    clsDynamicArray(int Size = 0)
    {
        if (Size < 0)
            Size = 0;

        _Size = Size;

        OriginalArray = new T[_Size];

    }
    ~clsDynamicArray()
    {

        delete[]  OriginalArray;

    }
    bool SetItem(int index, T Value)
    {

        if (index >= _Size || _Size < 0)
        {
            return false;
        }

        OriginalArray[index] = Value;
        return true;

    }
    int Size()
    {
        return _Size;
    }
    bool IsEmpty()
    {
        return (_Size == 0 ? true : false);

    }
    void PrintList()

    {

        for (int i = 0; i <= _Size - 1; i++)
        {
            cout << OriginalArray[i] << " ";
        }

        cout << "\n";

    }
    void Resize(int newsize) 
    { 
        if (newsize<0)
        {
            newsize = 0;
        }

        _TempArray = new T[newsize];
        if (newsize<_Size)
        {
            _Size = newsize;
        }
        for (int i = 0; i < _Size; i++)
        {
            _TempArray[i] =OriginalArray[i];
        }
        _Size = newsize;
        delete[]OriginalArray;
        OriginalArray = _TempArray;
    }
    T GetItem(int item)
    {
        if (item>_Size||item<0)
        {
            item = 0;
        }
        return OriginalArray[item];
    }
    void Clear()
        {
            _Size = 0;
            _TempArray = new T[0];
            delete[] OriginalArray;
            OriginalArray = _TempArray;
        }
    void  Reverse()
    {

        _TempArray = new T[_Size];

        int counter = 0;

        for (int i = _Size - 1; i >= 0; i--)
        {
            _TempArray[counter] = OriginalArray[i];
            counter++;
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;

    }
    bool DeleteItemAt(int index)
    {

        if (index >= _Size || index < 0)
        {
            return false;
        }

        _Size--;

        _TempArray = new T[_Size];

        //copy all before index
        for (int i = 0; i < index; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        //copy all after index
        for (int i = index + 1; i < _Size + 1; i++)
        {
            _TempArray[i - 1] = OriginalArray[i];
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;
        return true;

    }
    bool Deletefirst()
    {
        return DeleteItemAt(0);
   }
    bool DeleteLast()
    {
        return DeleteItemAt(_Size-1);
    }
    int Find(int Value)
    {
        for (int i = 0; i <_Size; i++)
        {
            if (OriginalArray[i]==Value)
            
                return i;
            
        }
        return -1;

    }
    bool Deletebyval(int value)
    {
        int index = Find(value);
        if (index==-1)
        {
            return false;
        }
        DeleteItemAt(index);
        return true;
   }
    bool InsertAt(T index, T value) {

        if (index > _Size || index < 0)
        {
            return false;
        }

        _Size++;

        _TempArray = new T[_Size];

        //copy all before index
        for (int i = 0; i < index; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        _TempArray[index] = value;

        //copy all after index
        for (int i = index; i < _Size - 1; i++)
        {
            _TempArray[i + 1] = OriginalArray[i];
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;
        return true;

    }
    void IsnertAtBigianning(T value)
    {
        InsertAt(0, value);
    }
    void IsnertAtEnd(T value)
    {
        InsertAt(_Size, value);
    }
    void InsertBefor(int index,T value)
    {
        InsertAt(index-1,value);
    }
    void InsertAfter(int index, T value)
    {
        InsertAt(index+1, value);
    }
};

