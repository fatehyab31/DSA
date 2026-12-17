#include <iostream>
#include <string>
using namespace std;
class EmptyQueue {};
class Ticket {
public:
	int id;
	string description;
	Ticket() {
		id = 0;
		description = "";
	}
	Ticket(int i, string d) {
		id = i;
		description = d;
	}
	void printTicket() {
		cout << "Ticket #" << id << " - " << description << endl;
	}
};
struct NodeType {
	Ticket t;
	NodeType* nextptr;
};
class QueType
{
public:
	QueType();
	~QueType();
	bool IsEmpty() const;
	bool IsFull() const;
	void Submitticket(Ticket t);
	void ResolveTickets(Ticket& t);
	void requestudent();
	void peeknext();
	void DisplaypendingTickets() const;
private:
	NodeType* rear;
	int length;
};
QueType::QueType()
{
	rear = NULL;
	length = 0;
}
QueType::~QueType()
{
	Ticket t;
	while (!IsEmpty()) {
		ResolveTickets(t);
	}
}
bool QueType::IsEmpty() const
{
	return rear == NULL;
}
bool QueType::IsFull() const
{
	NodeType* temp;
	try {
		temp = new NodeType;
		delete temp;
		return false;
	}
	catch (bad_alloc&) {
		return true;
	}
}
void QueType::Submitticket(Ticket t)
{
	NodeType* node = new NodeType;
	node->t = t;
	if (rear == NULL) {
		rear = node;
		rear->nextptr = node;
	}
	else {
		node->nextptr = rear->nextptr;
		rear->nextptr = node;
		rear = node;
	}
	length++;
}
void QueType::ResolveTickets(Ticket& t)
{
	if (IsEmpty()) {
		throw EmptyQueue();
	}
	NodeType* templocation;
	templocation = rear->nextptr;
	t = templocation->t;
	if (rear == templocation) {
		rear = NULL;
	}
	else {
		rear->nextptr = templocation->nextptr;
	}
	delete templocation;
	length--;
}
void QueType::DisplaypendingTickets() const
{
	if (IsEmpty()) {
		cout << "No pending tickets." << endl;
		return;
	}
	NodeType* location = rear->nextptr;
	do {
		location->t.printTicket();
		location = location->nextptr;
	} while (location != rear->nextptr);
}
void QueType::peeknext()
{
	if (IsEmpty()) {
		cout << "Queue is empty" << endl;
		return;
	}
	NodeType* peek;
	peek = rear->nextptr;
	cout << "The next ticket is: ";
	peek->t.printTicket();
}
void QueType::requestudent()
{
	if (IsEmpty()) {
		cout << "Queue is empty" << endl;
		return;
	}
	Ticket temp;
	ResolveTickets(temp);
	Submitticket(temp);
}
int main()
{
	QueType q;
	int choice;
	do {
		cout << "1. Submit a new ticket" << endl;
		cout << "2. Resolve next ticket" << endl;
		cout << "3. Peek at next ticket" << endl;
		cout << "4. Re-queue current front ticket" << endl;
		cout << "5. Show all pending tickets" << endl;
		cout << "6. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
		case 1: {
			int id;
			string desc;
			cout << "Enter ticket ID: ";
			cin >> id;
			cin.ignore();
			cout << "Enter ticket description: ";
			getline(cin, desc);
			Ticket newTicket(id, desc);
			q.Submitticket(newTicket);
			cout << "Ticket submitted." << endl;
			break;
		}
		case 2: {
			if (q.IsEmpty()) {
				cout << "No tickets to resolve." << endl;
			}
			else {
				Ticket resolved;
				q.ResolveTickets(resolved);
				cout << "Resolved: ";
				resolved.printTicket();
			}
			break;
		}
		case 3:
			q.peeknext();
			break;
		case 4:
			q.requestudent();
			cout << "Front ticket re-queued." << endl;
			break;
		case 5:
			q.DisplaypendingTickets();
			break;
		case 6:
			cout << "Exiting Help Desk system." << endl;
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
		}
	} while (choice != 6);
	return 0;
}