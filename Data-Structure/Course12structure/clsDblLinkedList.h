#pragma once
#include <iostream>
using namespace std;

template <class T>
class clsDblLinkedList
{
protected:
    int _Size = 0;

public:
    class Node
    {
    public:
        T value;
        Node* next;
        Node* prev;
    };

    Node* head = NULL;

    void insertatbigining(T val)
    {
        Node* newNode = new Node();
        newNode->value = val;
        newNode->next = head;
        newNode->prev = NULL;

        if (head != NULL)
        {
            head->prev = newNode;
        }
        head = newNode;
        _Size++;
    }

    void DeleteFirst()
    {
        if (head == NULL) return;

        Node* temp = head;
        head = head->next;

        if (head != NULL)
        {
            head->prev = NULL;
        }

        delete temp;
        _Size--;
    }

    void InsertFirst(T Value)
    {
        Node* new_node = new Node;
        Node* Current = head;
        new_node->next = head;
        new_node->prev = NULL;
        if (head!=NULL)
        {
            head->prev = new_node;
        }
        head = new_node;


    }

    void InsertLast(T Value)
    {
        Node* new_node = new Node;
        new_node->next = NULL;
        new_node->prev = NULL;
        if (head != NULL)
        {
            head->prev = new_node;
        }
        head = new_node;


    }
    void DeleteLast()
    {
        if (head == NULL) return;

        if (head->next == NULL)
        {
            delete head;
            head = NULL;
            _Size--;
            return;
        }

        Node* current = head;
        while (current->next != NULL)
        {
            current = current->next;
        }

        current->prev->next = NULL;
        delete current;
        _Size--;
    }

    void insertatlast(T val)
    {
        Node* newNode = new Node();
        newNode->value = val;
        newNode->next = NULL;

        if (head == NULL)
        {
            newNode->prev = NULL;
            head = newNode;
        }
        else
        {
            Node* current = head;
            while (current->next != NULL)
            {
                current = current->next;
            }
            current->next = newNode;
            newNode->prev = current;
        }
        _Size++;
    }

    // ÍÐÝ ÚÞÏÉ ãÚíäÉ Úä ØÑíÞ ÇáãÄÔÑ (Pointer)
    void DeleteNode(Node* nodeToDelete)
    {
        if (head == NULL || nodeToDelete == NULL) return;

        if (head == nodeToDelete)
        {
            head = nodeToDelete->next;
        }

        if (nodeToDelete->next != NULL)
        {
            nodeToDelete->next->prev = nodeToDelete->prev;
        }

        if (nodeToDelete->prev != NULL)
        {
            nodeToDelete->prev->next = nodeToDelete->next;
        }

        delete nodeToDelete;
        _Size--;
    }

    Node* Find(T val)
    {
        Node* current = head;
        while (current != NULL)
        {
            if (current->value == val)
                return current;
            current = current->next;
        }
        return NULL;
    }

    
    T FindLast()
    {
        Node* current = head;
        while (current != NULL)
        {
            if (current->next==NULL)
                return current->value;
            current = current->next;
        }
        return NULL;
    }
    void Reverse()
    {
        Node* current = head;
        Node* temp = NULL;

        while (current != NULL)
        {
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev; // ääÊÞá áÜ "ÇáÎáÝ" (ÇáÐí ÃÕÈÍ Next ÇáÂä)
        }

        if (temp != NULL)
        {
            head = temp->prev;
        }
    }

    Node* GetNode(int index) // ÇáÜ index íÌÈ Ãä íßæä int
    {
        if (index >= _Size || index < 0)
            return NULL;

        Node* current = head;
        int counter = 0;

        while (current != NULL)
        {
            if (counter == index)
                return current;
            current = current->next;
            counter++;
        }
        return NULL;
    }

    T GetItem(int index)
    {
        Node* item = GetNode(index);
        if (item != NULL)
            return item->value;
        return T(); // ÅÑÌÇÚ ÞíãÉ ÇÝÊÑÇÖíÉ ááäæÚ T
    }

    void Clear()
    {
        while (_Size > 0)
        {
            DeleteFirst();
        }
    }

    void printnode()
    {
        Node* current = head;
        cout << "NULL <->";
        while (current != NULL)
        {
            cout << current->value << " <-> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }
    void update(int index, T Value)
    {
      Node*  NewVal = GetNode(index);
      if (NewVal != NULL)
      {
          NewVal->value = Value;
      }
     
    }
    int Size() { return _Size; }
    bool isEmpty() { return (_Size == 0); }
};