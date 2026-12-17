#include <fstream>
#include <iostream>
#include <new>
using namespace std;

const int MAX_ITEMS = 5;

enum RelationType { LESS, GREATER, EQUAL };

class ItemType
{
public:
    ItemType();

    RelationType ComparedTo(ItemType) const;

    void Print() const;

    void Initialize(int id, string name, string issue, string priority);

private:
    int id;
    string name;
    string issue;
    string priority;
};

ItemType::ItemType()
{
    id = 0;
    name = "";
    issue = "";
    priority = "";

}

void ItemType::Initialize(int id, string name, string issue, string priority)
{
    this->id = id;

}

RelationType ItemType::ComparedTo(ItemType other) const
{
    if (id < other.id)
        return LESS;
    else if (id > other.id)
        return GREATER;
    else
        return EQUAL;
}

void ItemType::Print() const
{
    cout << id << " " << name << " " << issue << " " << priority;
}

struct NodeType
{
    ItemType info;
    NodeType* next;
};


class UnsortedType
{
public:
    UnsortedType();
    ~UnsortedType();

    bool IsFull() const;
    int LengthIs() const;
    void MakeEmpty();

    void RetrieveItem(ItemType& item, bool& found);
    void InsertItem(ItemType item);
    void DeleteItem(ItemType item);

    void ResetList();
    void GetNextItem(ItemType& item);
    void display();

private:
    NodeType* listData;
    int length;
    NodeType* currentPos;
};


UnsortedType::UnsortedType()
{
    length = 0;
    listData = NULL;
    currentPos = NULL;
}



UnsortedType::~UnsortedType()
{
    MakeEmpty();
}


bool UnsortedType::IsFull() const
{
    NodeType* location;

    try
    {
        location = new NodeType;
        delete location;
        return false;
    }
    catch (bad_alloc)
    {
        return true;
    }
}


int UnsortedType::LengthIs() const
{
    return length;
}


void UnsortedType::MakeEmpty()
{
    NodeType* tempPtr;

    while (listData != NULL)
    {
        tempPtr = listData;
        listData = listData->next;
        delete tempPtr;
    }

    length = 0;
    currentPos = NULL;
}


void UnsortedType::RetrieveItem(ItemType& item, bool& found)
{
    NodeType* location = listData;

    found = false;

    while (location != NULL && !found)
    {
        if (item.ComparedTo(location->info) == EQUAL)
        {
            found = true;
            item = location->info;
        }
        else
        {
            location = location->next;
        }
    }
}


void UnsortedType::InsertItem(ItemType item)
{
    NodeType* location;

    location = new NodeType;

    location->info = item;
    location->next = listData;

    listData = location;

    length++;
}



void UnsortedType::DeleteItem(ItemType item)
{
    NodeType* location = listData;
    NodeType* tempLocation;

    if (listData == NULL)
        return;

    if (item.ComparedTo(listData->info) == EQUAL)
    {
        tempLocation = listData;
        listData = listData->next;

        delete tempLocation;
        length--;

        return;
    }


    while (location->next != NULL)
    {
        if (item.ComparedTo(location->next->info) == EQUAL)
        {
            tempLocation = location->next;
            location->next = location->next->next;

            delete tempLocation;
            length--;

            return;
        }

        location = location->next;
    }
}


void UnsortedType::ResetList()
{
    currentPos = NULL;
}

void UnsortedType::GetNextItem(ItemType& item)
{
    if (currentPos == NULL)
        currentPos = listData;
    else
        currentPos = currentPos->next;

    if (currentPos != NULL)
        item = currentPos->info;
}
void UnsortedType::display()
{
    NodeType* current = listData;
    while (current != NULL)
    {
        current->info.Print();
        cout << endl;
        current = current->next;
    }
}

class FullStack
{
};
class EmptyStack
{
};

bool IsOpen(char symbol);
bool IsClosed(char symbol);
bool Matches(char symbol, char openSymbol);


class StackType
{
public:
    StackType();
    bool IsEmpty() const;
    bool IsFull() const;
    void Push(char item);
    void Pop();
    int Top() const;
private:
    int top;
    char items[MAX_ITEMS];
};

StackType::StackType()
{
    top = -1;
}


bool StackType::IsEmpty() const
{
    return (top == -1);
}

bool StackType::IsFull() const
{
    return (top == MAX_ITEMS - 1);
}


void StackType::Push(char newItem)
{
    if (IsFull())
        throw FullStack();
    top++;
    items[top] = newItem;
}


void StackType::Pop()
{
    int temp = top;
    if (IsEmpty())
        throw EmptyStack();
    top--;
}

int StackType::Top() const
{
    if (IsEmpty())
        throw EmptyStack();
    return items[top];
}





int main() {
    bool l;
    if (l)
    {
        cout << "Found" << endl;
    }
    else
    {
        cout << "Not Found" << endl;
    }


    UnsortedType Pendingtickets;
    StackType resolvedTickets;

    int key;

    ItemType a, b, c, d, e;
    cout << "welcome to the ticketing system" << endl;
    cout << "1. Add a ticket" << endl;
    cout << "2. search a ticket" << endl;
    cout << "3. cancel delete the ticket" << endl;
    cout << "4.display pending tickets" << endl;
    cout << "5.resolve a ticket" << endl;
    cout << "6. view the last ticket" << endl;
    cout << "7. display resolve tickets" << endl;
    cout << "8. Exit" << endl;

    int choice;
    if (choice == 1) {
        a.Initialize(101, "Ayesha", "wifi is not working", "High");
        b.Initialize(102, "Hira", "portal not working", "medium");
        c.Initialize(103, "maham", "software installation", "low");
        int i;
        cout << "Enter the id of the tickets ";
        cin >> i;
        string n;
        cout << "Enter the name of the tickets ";
        cin >> n;
        string iss;
        cout << "Enter the issue of the tickets ";
        cin >> iss;
        string p;
        cout << "Enter the priority of the tickets ";
        cin >> p;
        d.Initialize(i, n, iss, p);

    }
    else if (choice == 2) {

        cout << "Enter the ticket ID to search: ";
        cin >> key;
        Pendingtickets.RetrieveItem(a, l);


    }
    else if (choice == 3) {
        cout << "Enter the ticket ID to delete: ";
        cin >> key;
        Pendingtickets.DeleteItem(a);
    }
    else if (choice == 4) {
        cout << "Pending tickets are: " << endl;
        Pendingtickets.display();
    }
    else if (choice == 5) {
        cout << "Enter the ticket ID to resolve: ";
        cin >> key;
        Pendingtickets.RetrieveItem(a, l);
        int temp = a.ComparedTo(a);
        resolvedTickets.Pop();
        cout << "Ticket resolved successfully." << endl;
    }
    else if (choice == 6) {

    }
    else if (choice == 7) {

    }
    else if (choice == 8) {
        cout << "the programme has exited" << endl;
        // break;
    }
    else {
        cout << "Invalid choice. Please try again." << endl;
    }
    return 0;
}