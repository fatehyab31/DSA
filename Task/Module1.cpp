#include<fstream>
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
class itemType {
private:
	int flightId;
	string source;
	string destination;
	string airline;
	int departureHours;
	int departureMinutes;
	int arrivalHours;
	int arrivalMinutes;
	int actualArrH;
	int actualArrM;
	int duration;
	int ticketPrice;
	string status;
public:
	itemType() {
		flightId = 0;
		source = "";
		destination = "";
		airline = "";
		departureHours = 0;
		departureMinutes = 0;
		arrivalHours = 0;
		arrivalMinutes = 0;
		actualArrH = 0;
		actualArrM = 0;
		duration = 0;
		ticketPrice = 0;
		status = "";
	}
	itemType(int fi, string s, string d, string a, int dh, int dm, int ah, int am, int aah, int aam, int tp) {
		flightId = fi;
		source = s;
		destination = d;
		airline = a;
		departureHours = dh;
		departureMinutes = dm;
		arrivalHours = ah;
		arrivalMinutes = am;
		actualArrH = aah;
		actualArrM = aam;
		ticketPrice = tp;
		duration = 0;
		status = "";
	}
	bool operator<(const itemType& other) const {
		return flightId < other.flightId;
	}
	bool operator>(const itemType& other) const {
		return flightId > other.flightId;
	}
	bool operator==(const itemType& other) const {
		return flightId == other.flightId;
	}
	void display() {
		cout << "Flight Id:" << flightId << endl;
		cout << "Source:" << source << endl;
		cout << "Destination:" << destination << endl;
		cout << "Airline:" << airline << endl;
		cout << "Departure Time:" << departureHours << ":" << departureMinutes << endl;
		cout << "Arrival Time:" << arrivalHours << ":" << arrivalMinutes << endl;
		cout << "Ticket Price:" << ticketPrice << endl;
		cout << "Status:" << status << endl;
	}
	void setStatus(string s) {
		status = s;
	}
	void calculateETA() {
		int depTime;
		depTime = (departureHours * 60) + departureMinutes;
		int arrivalTime;
		arrivalTime = (arrivalHours * 60) + arrivalMinutes;
		duration = arrivalTime - depTime;
		if (duration < 0) {
			duration = duration + 1440;
		}
		int dh;
		dh = duration / 60;
		int dm;
		dm = duration % 60;
		cout << "Duration:" << dh << " hours" << " and" << dm << " minutes" << endl;
		int eta;
		eta = (depTime + duration) % 1440;
		int etaMin;
		etaMin = eta % 60;
		int etaH;
		etaH = eta / 60;
		cout << "ETA:" << etaH << ":" << etaMin << endl;
	}
	void stausCheck() {
		int depTime;
		depTime = (departureHours * 60) + departureMinutes;
		int schArr;
		schArr = (arrivalHours * 60) + arrivalMinutes;
		int actualArr;
		actualArr = (actualArrH * 60) + actualArrM;
		int schDuration;
		schDuration = schArr - depTime;
		if (schDuration < 0) {
			schDuration = schDuration + 1440;
		}
		int actualDuration;
		actualDuration = actualArr - depTime;
		if (actualDuration < 0) {
			actualDuration = actualDuration + 1440;
		}
		if (schDuration > actualDuration) {
			status = "Early";
		}
		else if (schDuration == actualDuration) {
			status = "On-Time";
		}
		else {
			status = "Delayed";
		}
	}
	void writeToFile(ofstream& out) {
		int dep = (departureHours * 60) + departureMinutes;
		int arr = (arrivalHours * 60) + arrivalMinutes;
		int dur = arr - dep;
		if (dur < 0) {
			dur = dur + 1440;
		}
		out << flightId << "," << source << "," << destination << "," << airline << ",";
		out << departureHours / 10 << departureHours % 10 << ":" << departureMinutes / 10 <<
			departureMinutes % 10 << ",";
		out << arrivalHours / 10 << arrivalHours % 10 << ":" << arrivalMinutes / 10 <<
			arrivalMinutes % 10 << ",";
		out << dur / 60 << ":" << (dur % 60) / 10 << (dur % 60) % 10 << "/" << dur / 60.0 << ","; out << ticketPrice << "," << status << endl;
	}
	void flightAlert(int& count, int currH, int currM) {
		int currTime;
		currTime = (currH * 60) + currM;
		int totalDep;
		totalDep = (departureHours * 60) + departureMinutes;
		int remTime;
		remTime = totalDep - currTime;
		if (remTime < 0) {
			remTime = remTime + 1440;
		}
		if (remTime > 0 && remTime <= 60) {
			cout << "Flight Id:" << flightId << endl;
			cout << "Destination:" << destination << endl;
			cout << "Remaining Time:" << remTime << endl;
			count = count + 1;
		}
	}
};
class node {
public:
	node* left;
	node* right;
	node* parent;
	itemType info;
	node(itemType i) {
		left = NULL;
		right = NULL;
		parent = NULL;
		info = i;
	}
};
class bst {
private:
	node* root;
public:
	bst() {
		root = NULL;
	}
	node* findMin(node* r) {
		node* p = r;
		while (p->left != NULL) {
			p = p->left;
		}
		return p;
	}
	node* findMax(node* r) {
		node* p = r;
		while (p->right != NULL) {
			p = p->right;
		}
		return p;
	}
	void insert(itemType i) {
		node* newNode = new node(i);
		node* p = NULL;
		node* r = root;
		while (r != NULL) {
			p = r;
			if (newNode->info < r->info) {
				r = r->left;
			}
			else {
				r = r->right;
			}
		}
		if (p == NULL) {
			root = newNode;
		}
		else if (newNode->info < p->info) {
			p->left = newNode;
		}
		else {
			p->right = newNode;
		}
	}
	node* deleteNode(node* r, itemType i) {
		node* temp;
		if (r == NULL) {
			return NULL;
		}
		if (i < r->info) {
			r->left = deleteNode(r->left, i);
		}
		else if (i > r->info) {
			r->right = deleteNode(r->right, i);
		}
		else {
			if (r->left == NULL) {
				node* temp = r->right;
				delete r;
				return temp;
			}
			else if (r->right == NULL) {
				temp = r->left;
				delete r;
				return temp;
			}
			else {
				node* temp = findMin(r->right);
				r->info = temp->info;
				r->right = deleteNode(r->right, temp->info);
			}
		}
		return r;
	}
	node* search(node* r, itemType i) {
		if (r == NULL || r->info == i) {
			return r;
		}
		if (i < r->info) {
			return search(r->left, i);
		}
		if (i > r->info) {
			return search(r->right, i);
		}
		return NULL;
	}
	void inorder(node* x) {
		if (x != NULL) {
			inorder(x->left);
			x->info.display();
			inorder(x->right);
		}
	}
	void inSurprise(int& count, int cuH, int cuM, node* x) {
		if (x != NULL) {
			inSurprise(count, cuH, cuM, x->left);
			x->info.flightAlert(count, cuH, cuM);
			inSurprise(count, cuH, cuM, x->right);
		}
	}
	void callInorder(int& count, int cuH, int cuM) {
		inSurprise(count, cuH, cuM, root);
	}
	void displayin() {
		inorder(root);
	}
	void displayETA(itemType i) {
		node* es;
		es = search(root, i);
		if (es != NULL) {
			es->info.calculateETA();
		}
		else {
			cout << "Id does not exist" << endl;
		}
	}
	void deleteItem(itemType i) {
		node* ds = search(root, i);
		if (ds != NULL) {
			root = deleteNode(root, i);
		}
		else {
			cout << "Id does not exit" << endl;
		}
	}
	void displaySearch(itemType i) {
		node* r;
		r = search(root, i);
		if (r != NULL) {
			cout << "Flight found" << endl;
			r->info.display();
		}
		else {
			cout << "Flight does not exist" << endl;
		}
	}
	bool checkDuplicate(itemType i) {
		node* r;
		r = search(root, i);
		if (r != NULL) {
			return true;
		}
		else {
			return false;
		}
	}
	void saveFlights(node* r, ofstream& out) {
		if (r == NULL) {
			return;
		}
		saveFlights(r->left, out);
		r->info.writeToFile(out);
		saveFlights(r->right, out);
	}
	void saveToFile() {
		ofstream out("flights.txt", ios::out);
		saveFlights(root, out);
		out.close();
		cout << "Data saved successfully." << endl;
	}
	void loadFromFile() {
		ifstream in("flights.txt");
		if (!in) {
			cout << "No saved file found." << endl;
			return;
		}
		int loaded = 0;
		int skipped = 0;
		string idText, src, dest, air, depText, arrText, durText, priceText, st;
		while (getline(in, idText, ',')) {
			if (idText == "\n") {
				break;
			}
			getline(in, src, ',');
			getline(in, dest, ',');
			getline(in, air, ',');
			getline(in, depText, ',');
			getline(in, arrText, ',');
			getline(in, durText, ',');
			getline(in, priceText, ',');
			getline(in, st);
			int id = stoi(idText);
			int depH = stoi(depText.substr(0, 2));
			int depM = stoi(depText.substr(3, 2));
			int arrH = stoi(arrText.substr(0, 2));
			int arrM = stoi(arrText.substr(3, 2));
			int price = stoi(priceText);
			itemType i(id, src, dest, air, depH, depM, arrH, arrM, arrH, arrM, price);
			i.setStatus(st);
			if (checkDuplicate(i)) {
				skipped++;
			}
			else {
				insert(i);
				loaded++;
			}
		}
		in.close();
		cout << loaded << " flights loaded, " << skipped << " duplicates skipped." << endl;
	}
};
int main()
{
	int choice;
	bst b;
	b.loadFromFile();
	do {
		cout << "*******Flight Management System********\n" << endl;
		cout << "1.Add New Flight\n";
		cout << "2.Search Flight By Id\n";
		cout << "3.Delete Flight By Id\n";
		cout << "4.Display All Flights\n";
		cout << "5.Calculate ETA\n";
		cout << "6.Surprise Feature\n";
		cout << "7.Save Data in File\n";
		cout << "8.Load Data from File\n";
		cout << "0.Exit\n";
		cout << "Enter your Choice:";
		cin >> choice;
		if (choice == 1) {
			int id;
			string so;
			string d;
			string a;
			int dh;
			int dm;
			int ah;
			int am;
			int aah;
			int aam;
			int tp;
			cout << "Enter Flight Id:";
			cin >> id;
			itemType i1(id, "", "", "", 0, 0, 0, 0, 0, 0, 0);
			if (b.checkDuplicate(i1)) {
				cout << "The id already exists" << endl;
			}
			else {
				cout << "Enter Source:";
				cin >> so;
				cout << "Enter Destination:";
				cin >> d;
				cout << "Enter the Airline:";
				cin >> a;
				cout << "Enter departure Time:" << endl;
				cout << "Hours (0-23):";
				cin >> dh;
				cout << "Minutes:";
				cin >> dm;
				cout << "Enter Arrival Time:" << endl;
				cout << "Hours: (0-23)";
				cin >> ah;
				cout << "Minutes:";
				cin >> am;
				cout << "Enter the Actual Arrival Time:" << endl;
				cout << "Hours (0-23):";
				cin >> aah;
				cout << "Minutes:";
				cin >> aam;
				cout << "Enter Ticket Price:";
				cin >> tp;
				itemType i(id, so, d, a, dh, dm, ah, am, aah, aam, tp);
				i.stausCheck();
				b.insert(i);
				cout << "Flight Added Successfully" << endl;
			}
		}
		else if (choice == 2) {
			int si;
			cout << "Enter the id you are looking for:";
			cin >> si;
			itemType i2(si, "", "", "", 0, 0, 0, 0, 0, 0, 0);
			b.displaySearch(i2);
		}
		else if (choice == 3) {
			int di;
			cout << "Enter the id you want to delete:";
			cin >> di;
			itemType i3(di, "", "", "", 0, 0, 0, 0, 0, 0, 0);
			b.deleteItem(i3);
		}
		else if (choice == 4) {
			cout << "All the Flights" << endl;
			b.displayin();
		}
		else if (choice == 5) {
			int ei;
			cout << "Enter the flight id:";
			cin >> ei;
			itemType i4(ei, "", "", "", 0, 0, 0, 0, 0, 0, 0);
			b.displayETA(i4);
		}
		else if (choice == 7) {
			b.saveToFile();
		}
		else if (choice == 8) {
			b.loadFromFile();
		}
		else if (choice == 6) {
			cout << "Upcoming Flight Alert" << endl;
			int currH;
			int currM;
			cout << "Enter the current time:" << endl;
			cout << "Hours (0-23):";
			cin >> currH;
			cout << "Minutes:";
			cin >> currM;
			int count;
			count = 0;
			b.callInorder(count, currH, currM);
			if (count == 0) {
				cout << "No Flight is Leaving with in the next 60 minutes" << endl;
			}
			else {
				cout << "Total Upcoming Flights:" << count << endl;
			}
		}
	} while (choice != 0);
}