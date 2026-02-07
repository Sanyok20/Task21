#include <iostream>
#include <string>   
using namespace std;

struct Document
{
    string filename;
    string position;
};

template<typename T_Queue>
class Queue
{
    struct Element
    {
        T_Queue value;
        int priority;
    };
    Element* arr;
    int size;
public:
    Queue() : arr(nullptr), size(0) {}
    ~Queue()
    {
        if (arr != nullptr) delete[]arr;
    }
    bool IsEmpty()
    {
        return size == 0;
    }
    void Enqueue(T_Queue value, int priority)
    {
        int index = 0;

        while (index < size && arr[index].priority >= priority)
            index++;

        Element* temp = new Element[size + 1];

        for (int i = 0; i < index; i++)
            temp[i] = arr[i];

        temp[index] = { value, priority };

        for (int i = index; i < size; i++)
            temp[i + 1] = arr[i];

        delete[] arr;
        arr = temp;
        size++;
    }

    T_Queue Dequeue()
    {
        if (IsEmpty())
            cout << "Queue empty" << endl;

        T_Queue first = arr[0].value;

        for (int i = 0; i < size - 1; i++)
            arr[i] = arr[i + 1];

        size--;
        return first;
    }

    void Print()
    {
        cout << "------------ Queue --------------" << endl;
        for (size_t i = 0; i < size; i++)
        {
            cout << arr[i].value.filename << " " << arr[i].value.position << " " << arr[i].priority << endl;
        }
        cout << "---------------------------------";
    }
    int GetPriority(int choice)
    {
        switch (choice)
        {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 4;
        default:
            return 1;
        }
    }
    string GetPositionName(int choice)
    {
        switch (choice)
        {
        case 1:
            return "Guest";
        case 2:
            return "Admin";
        case 3:
            return "Manager";
        case 4:
            return "Director";
        default:
            return "Guest";
        }
    }
};

int main()
{
    Queue<Document> q;
    int choice;

    do
    {
        cout << "Add document - 1" << endl;
        cout << "Print document - 2" << endl;
        cout << "Show queue - 3" << endl;
        cout << "Exit - 0" << endl;
        cout << "Your choice : ";
        cin >> choice;

        if (choice == 1)
        {
            Document d;
            int position;
            cout << "Enter file name : ";
            cin >> d.filename;
            cout << "Guest - 1" << endl;
            cout << "Admin - 2" << endl;
            cout << "Manager - 3" << endl;
            cout << "Director - 4" << endl;
            cout << "Choose position : ";
            cin >> position;

            d.position = q.GetPositionName(position);
            int priority = q.GetPriority(position);
            q.Enqueue(d, priority);
        }
        else if (choice == 2)
        {
            if (!q.IsEmpty())
            {
                Document print = q.Dequeue();
                cout << "Document is printing : " << print.filename << " " << print.position << endl;
            }
            else
            {
                cout << "Queue is empty";
            }
        }
        else if (choice == 3)
        {
            q.Print();
        }
    } while (choice != 0);
}
