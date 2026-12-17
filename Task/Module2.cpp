#include <iostream>
#include <fstream> 
#include <sstream>
#include <string>
using namespace std;
int const Max = 100;
enum RelationType { LESS, GREATER, EQUAL };
class Flight
{
private:
	string source;
	string destination;
	string airline;
	string status;
	string departure;
	string arrival;
	float duration;
	int id;
	int price;
	int delayMinutes;
	int score;
public:
	Flight();
	RelationType ComparedTo(const Flight& o) const;
	void Initialize(int number);
	void updatedscore();


	int getId() const { return id; }
	string getSource() const { return source; }
	string getDestination() const { return destination; }
	string getAirline() const { return airline; }
	string getStatus() const { return status; }
	string getDeparture() const { return departure; }
	string getArrival() const { return arrival; }
	float getDuration() const { return duration; }
	int getPrice() const { return price; }
	int getDelayMinutes() const { return delayMinutes; }
	int getScore() const { return score; }


	void setId(int v) { id = v; }
	void setSource(const string& v) { source = v; }
	void setDestination(const string& v) { destination = v; }
	void setAirline(const string& v) { airline = v; }
	void setStatus(const string& v) { status = v; }
	void setDeparture(const string& v) { departure = v; }
	void setArrival(const string& v) { arrival = v; }
	void setDuration(float v) { duration = v; }
	void setPrice(int v) { price = v; }
	void setDelayMinutes(int v) { delayMinutes = v; }
};
Flight::Flight()
{
	id = 0;
	price = 0;
	delayMinutes = 0;
	score = 100;
	status = "Scheduled";
	duration = 0;
}
void Flight::Initialize(int number)
{
	score = number;
}
RelationType Flight::ComparedTo(const Flight& o)const
{
	if (score > o.score)
		return GREATER;
	if (score < o.score)
		return LESS;

	if (departure < o.departure)
		return GREATER;
	if (departure > o.departure)
		return LESS;

	if (id < o.id)
		return GREATER;
	if (id > o.id)
		return LESS;

	return EQUAL;

}
void Flight::updatedscore() {
	int base;
	if (status == "Emergency")
		base = 300;
	else if (status == "Delayed")
		base = 200;
	else
		base = 100;

	score = base + delayMinutes;

}
class maxheap {
private:
	Flight A[Max];
	int lenght;
public:
	maxheap();
	bool isFull();
	bool isEmpty();
	void maxheapify(int i);
	int left(int i);
	int right(int i);
	int parent(int i);
	void swap(int a, int b);
	void buildmaxheap();
	Flight heapmax();
	Flight  extractmax();
	void increasekey(int i, Flight  key);
	void insertheap(Flight key);
	int findindexbyid(int id);
	void display();
	void reportdelay(int id, int minutes);
	void declareemergency(int id);
	void saveToFile();
	void loadFromFile();

};
maxheap::maxheap() {
	lenght = 0;
}
int  maxheap::left(int i) {
	return 2 * i + 1;
}
int  maxheap::right(int i) {
	return 2 * i + 2;
}
int  maxheap::parent(int i) {
	return (i - 1) / 2;
}
void  maxheap::swap(int a, int b) {
	Flight temp;
	temp = A[a];
	A[a] = A[b];
	A[b] = temp;
}

void  maxheap::maxheapify(int i) {
	int largest;
	int l = left(i);
	int r = right(i);
	if (l < lenght && A[l].ComparedTo(A[i]) == GREATER) {
		largest = l;
	}
	else {
		largest = i;
	}
	if (r < lenght && A[r].ComparedTo(A[largest]) == GREATER) {
		largest = r;
	}
	if (largest != i) {
		swap(i, largest);
		maxheapify(largest);
	}
}


void  maxheap::buildmaxheap() {
	for (int i = (lenght / 2) - 1; i >= 0; i--) {
		maxheapify(i);
	}
}

Flight  maxheap::heapmax() {
	return A[0];
}
Flight  maxheap::extractmax() {
	Flight maxFlight = A[0];
	if (lenght == 0)
		return maxFlight;
	int i = lenght - 1;
	swap(0, i);
	lenght--;
	maxheapify(0);
	return maxFlight;
}
void maxheap::increasekey(int i, Flight key) {
	if (key.ComparedTo(A[i]) == LESS) {
		cout << "Priority cannot decrease" << endl;
		return;
	}
	A[i] = key;
	int Parent = parent(i);
	while (i >= 1 && A[i].ComparedTo(A[Parent]) == GREATER) {
		swap(i, Parent);
		i = Parent;
		Parent = parent(i);
	}
}

void maxheap::insertheap(Flight key) {
	if (isFull()) {
		cout << "Heap is full." << endl;
		return;
	}
	lenght = lenght + 1;
	int i = lenght - 1;
	A[i].Initialize(-999999);
	increasekey(i, key);
}
int maxheap::findindexbyid(int id) {
	for (int i = 0; i < lenght; i++) {
		if (A[i].getId() == id)
			return i;
	}
	return -1;
}
bool maxheap::isEmpty() {
	return lenght == 0;
}
bool maxheap::isFull() {
	return lenght == Max;
}

void maxheap::display() {
	if (lenght == 0) {
		cout << "No flights are waiting." << endl;
		return;
	}

	maxheap h;
	for (int i = 0; i < lenght; i++)
		h.A[i] = A[i];
	h.lenght = lenght;

	int pos = 1;
	while (!h.isEmpty()) {
		Flight f = h.extractmax();
		cout << pos << ". "
			<< f.getId() << " "
			<< f.getDestination() << " "
			<< f.getAirline() << " "
			<< f.getStatus() << " "
			<< f.getScore() << endl;
		pos++;
	}
}
void maxheap::reportdelay(int id, int minutes) {
	int idx = findindexbyid(id);
	if (idx == -1) {
		cout << "Flight not found." << endl;
		return;
	}
	if (minutes < 1) {
		cout << "Delay must be at least 1 minute." << endl;
		return;
	}
	Flight f = A[idx];
	if (f.getDelayMinutes() + minutes > 99) {
		cout << "Total delay cannot go above 99." << endl;
		return;
	}
	f.setDelayMinutes(f.getDelayMinutes() + minutes);
	if (f.getStatus() == "Scheduled")
		f.setStatus("Delayed");
	f.updatedscore();
	increasekey(idx, f);
	cout << "Delay recorded. New score: " << f.getScore() << endl;
}

void maxheap::declareemergency(int id) {
	int idx = findindexbyid(id);
	if (idx == -1) {
		cout << "Flight not found." << endl;
		return;
	}
	Flight f = A[idx];
	if (f.getStatus() == "Emergency") {
		cout << "Flight is already an Emergency." << endl;
		return;
	}
	f.setStatus("Emergency");
	f.updatedscore();
	increasekey(idx, f);
	cout << "Emergency declared. New score: " << f.getScore() << endl;
}
void maxheap::saveToFile() {
	ofstream out("priority_flights.txt", ios::out);

	for (int i = 0; i < lenght; i++) {
		out << A[i].getId() << ","
			<< A[i].getSource() << ","
			<< A[i].getDestination() << ","
			<< A[i].getAirline() << ","
			<< A[i].getDeparture() << ","
			<< A[i].getArrival() << ","
			<< A[i].getDuration() << ","
			<< A[i].getPrice() << ","
			<< A[i].getStatus() << ","
			<< A[i].getDelayMinutes() << ","
			<< A[i].getScore() << endl;
	}

	out.close();
	cout << "Data saved successfully." << endl;
}

void maxheap::loadFromFile() {
	ifstream in("priority_flights.txt");
	if (!in) {
		cout << "No saved file found." << endl;
		return;
	}

	int loaded = 0;
	int skipped = 0;
	string idText, src, dest, air, dep, arr, durText, priceText, st, delayText, scoreText;

	while (getline(in, idText, ',')) {
		getline(in, src, ',');
		getline(in, dest, ',');
		getline(in, air, ',');
		getline(in, dep, ',');
		getline(in, arr, ',');
		getline(in, durText, ',');
		getline(in, priceText, ',');
		getline(in, st, ',');
		getline(in, delayText, ',');
		getline(in, scoreText);

		Flight f;
		try {
			f.setId(stoi(idText));
			f.setSource(src);
			f.setDestination(dest);
			f.setAirline(air);
			f.setDeparture(dep);
			f.setArrival(arr);
			f.setDuration(stof(durText));
			f.setPrice(stoi(priceText));
			f.setStatus(st);
			f.setDelayMinutes(stoi(delayText));
			f.updatedscore();
		}
		catch (...) {
			skipped++;
			continue;
		}

		if (findindexbyid(f.getId()) != -1) {
			skipped++;
		}
		else if (isFull()) {
			skipped++;
		}
		else {
			insertheap(f);
			loaded++;
		}
	}

	in.close();
	cout << loaded << " flights loaded, " << skipped << " skipped." << endl;
}
int main() {
	maxheap heap;
	heap.loadFromFile();
	int choice = -1;

	while (choice != 0) {
		cout << "\n============== RUNWAY COMMAND ==============" << endl;
		cout << "1. Register Flight" << endl;
		cout << "2. View Next Flight" << endl;
		cout << "3. Clear Flight for Takeoff" << endl;
		cout << "4. Declare Emergency" << endl;
		cout << "5. Report Flight Delay" << endl;
		cout << "6. Display Departure Board" << endl;
		cout << "0. Exit" << endl;
		cout << "=============================================" << endl;
		cout << "Enter your choice: ";

		cin >> choice;

		if (choice == 1) {
			if (heap.isFull()) {
				cout << "Queue is full." << endl;
			}
			else {
				Flight f;
				cout << "Flight ID: ";
				int id;
				cin >> id;
				f.setId(id);
				if (heap.findindexbyid(f.getId()) != -1) {
					cout << "Duplicate Flight ID. Rejected." << endl;
				}
				else {
					string source, destination, airline, departure, arrival;
					float duration;
					int price, delayMinutes;

					cout << "Source: ";
					cin >> source;
					f.setSource(source);
					cout << "Destination: ";
					cin >> destination;
					f.setDestination(destination);
					cout << "Airline: ";
					cin >> airline;
					f.setAirline(airline);
					cout << "Departure (HH:MM): ";
					cin >> departure;
					f.setDeparture(departure);
					cout << "Arrival (HH:MM): ";
					cin >> arrival;
					f.setArrival(arrival);
					cout << "Duration (hours): ";
					cin >> duration;
					f.setDuration(duration);
					cout << "Ticket price: ";
					cin >> price;
					f.setPrice(price);
					cout << "Delay minutes (0-99): ";
					cin >> delayMinutes;
					f.setDelayMinutes(delayMinutes);

					if (f.getDelayMinutes() < 0 || f.getDelayMinutes() > 99) {
						cout << "Delay must be 0 to 99. Rejected." << endl;
					}
					else {
						if (f.getDelayMinutes() > 0)
							f.setStatus("Delayed");
						else
							f.setStatus("Scheduled");
						f.updatedscore();
						heap.insertheap(f);
						cout << "Flight registered. Score: " << f.getScore() << endl;
					}
				}
			}
		}
		else if (choice == 2) {
			if (heap.isEmpty()) {
				cout << "Sorry, no flights are waiting." << endl;
			}
			else {
				Flight f = heap.heapmax();
				cout << "Next flight: " << f.getId() << " " << f.getDestination()
					<< " " << f.getAirline() << " " << f.getStatus()
					<< " Score: " << f.getScore() << endl;
			}
		}
		else if (choice == 3) {
			if (heap.isEmpty()) {
				cout << "No flights to clear." << endl;
			}
			else {
				Flight f = heap.extractmax();
				cout << "Flight " << f.getId() << " to " << f.getDestination()
					<< " cleared for takeoff." << endl;
			}
		}
		else if (choice == 4) {
			cout << "Flight ID: ";
			int id;
			cin >> id;
			heap.declareemergency(id);
		}
		else if (choice == 5) {
			cout << "Flight ID: ";
			int id;
			cin >> id;
			cout << "Delay minutes: ";
			int minutes;
			cin >> minutes;
			heap.reportdelay(id, minutes);
		}
		else if (choice == 6) {
			heap.display();
		}
		else if (choice == 0) {
			heap.saveToFile();
			cout << "Goodbye." << endl;
		}
		else {
			cout << "Invalid choice. Try again." << endl;
		}
	}
	return 0;
}
