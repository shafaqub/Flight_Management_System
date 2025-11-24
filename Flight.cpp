#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <vector>
#include <sstream>
#include <map>
#include <cmath>
using namespace std;

class Flight{
public:
    int flightID; // make a function to check if it's unique
    string destination;
    string departureTime; // HH:MM
    float duration; //in hours
    string status; //Departed, Landed, Delayed

    //BST pointers
    Flight* left;
    Flight* right;
    Flight* parent;

    Flight() {
        flightID = 0;
        destination = "";
        departureTime = "";
        duration = 0.0;
        status = "";
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }

    Flight(int id, string dest, string time, float dur, string stat) {
        flightID = id;
        destination = dest;
        departureTime = time;
        duration = dur;
        status = stat;
        left = right = parent = nullptr;
    }

    string toString() const {
        stringstream ss;
        ss << flightID << "," << destination << "," << departureTime
           << "," << duration << "," << status;
        return ss.str();
    }

    void display() const {
        cout << setw(6) << flightID << "  |  "
             << setw(12) << destination << "  |  "
             << setw(8) << departureTime << "  |  "
             << setw(6) << fixed << setprecision(1) << duration << "h  |  "
             << setw(10) << status << endl;
    }
    
};


class BST{
private:
    Flight* root;


    //helper functions

    void clearRec(Flight* node) {
        if (!node) return;
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }

    void transplant(Flight*& r, Flight* u, Flight* v) {
        if (!u->parent){
            r = v;
        }
        else if (u == u->parent->left){
            u->parent->left = v;
        }
        else{
            u->parent->right = v;
        }
        if (v){
            v->parent = u->parent;
        }
    } 

    Flight* minValueNode(Flight* node){
        Flight* cur = node;
        while (cur && cur->left) cur = cur->left;
        return cur;
    
    }

    void inorder(Flight* node){
        if (node != nullptr) {
            inorder(node->left);
            node->display();
            inorder(node->right);
        }
    }

public: 

    BST(){
        root = nullptr;
    }

    Flight* getRoot(){
        return root;
    }

    void clear() { 
        clearRec(root);
        root = nullptr; 
    }

    void buildBSTFromVector(const vector<Flight>& vec) {
        clear();

        for (int i = 0; i < (int)vec.size(); i++) {
            const Flight& f = vec[i];

            Flight* node = new Flight(f.flightID, f.destination, f.departureTime, f.duration, f.status);
            node->left = node->right = node->parent = nullptr;

            Flight* y = nullptr;
            Flight* x = root;

            while (x != nullptr) {
                y = x;
                if (node->flightID < x->flightID)
                    x = x->left;
                else
                    x = x->right;
            }


            node->parent = y;
            if (y == nullptr)
                root = node;
            else if (node->flightID < y->flightID)
                y->left = node;
            else
                y->right = node;
        }
    }


    void Insert(const Flight& data) {
        Flight* z = new Flight(data.flightID, data.destination, data.departureTime, data.duration, data.status);
        z->left = z->right = z->parent = nullptr;
        Flight* y = nullptr;
        Flight* x = root;
        while (x != nullptr) {
            y = x;
            if (z->flightID < x->flightID) x = x->left;
            else x = x->right;
        }
        z->parent = y;
        if (y == nullptr) root = z;
        else if (z->flightID < y->flightID) y->left = z;
        else y->right = z;
    }

    Flight* Search(int id) {
        Flight* x = root;
        while (x != nullptr) {
            if (id == x->flightID) return x;
            else if (id < x->flightID) x = x->left;
            else x = x->right;
        }
        return nullptr;
    }

    void Delete(int id) {
        Flight* z = Search(id);
        
        if (z == nullptr) {
            cout << "Flight with ID " << id << " not found." << endl;
            return;
        }

        if (z->left == nullptr){
            transplant(root, z, z->right);
        }
        else if (z->right == nullptr){
            transplant(root, z, z->left);
        }
        else {
            Flight* y = minValueNode(z->right);
            if (y->parent != z) {

                transplant(root, y, y->right);
                y->right = z->right;

                if (y->right){
                    y->right->parent = y;
                }
            }
            transplant(root, z, y);
            y->left = z->left;

            if (y->left){
                y->left->parent = y;
            }
        }
        delete z;
        cout << "Flight deleted successfully!" << endl;
    }

    void ByID() {
        if (root == nullptr) {
            cout << "No flights in BST." << endl;
            return;
        }
        cout << "\nFlightID | Destination | Time | Dur | Status\n";
        cout << "-----------------------------------------------\n";
        inorder(root);
    }
};

class FlightRepository{
private: 
    vector<Flight> flights;
    string filename = "flights.txt";
public: 

    void LoadFromFile(){
        flights.clear();
        ifstream file(filename);

        if(!file.is_open()){

            throw runtime_error("FlightRepository::LoadFromFile(): Unable to open file.");

        }
        string line;
        while(getline(file,line)){
            stringstream ss(line);
            string token;
            Flight f;

            getline(ss, token, ',');
            f.flightID = stoi(token);

            getline(ss, f.destination, ',');

            getline(ss, f.departureTime, ',');

            getline(ss, token, ',');
            f.duration = stof(token);

            getline(ss, f.status, ',');

            flights.push_back(f);

        }
        file.close();
    }

    void WriteToFile(){
        ofstream file(filename, ios::trunc);
        if(!file.is_open()){
            throw runtime_error("FlightRepository::WriteToFile(): Unable to open file.");
            return;
        }

        for(int i = 0; i < flights.size(); i++){
            file << flights[i].toString() << endl;

        }
        file.close();

    }

    vector<Flight>& getAll() {
         return flights; 
    }

    int findIndexByID(int id) {

        for (int i = 0; i < (int)flights.size(); ++i){

            if (flights[i].flightID == id){
                return i;
            }
        }
        return -1;
    }

    bool insertFlight(const Flight& f) {

        if (findIndexByID(f.flightID) != -1){ // if it's not equal to -1 it means that flight do exist...we have already checked it ...we r checking here for second time
            return false;
        }

        flights.push_back(f);
        return true;
    }

    bool deleteFlightByID(int id) {
        int flightIndex = findIndexByID(id);

        if (flightIndex == -1){
            return false;
        }

        flights.erase(flights.begin() + flightIndex);

        return true;
    }

    bool updateFlight(int id, const string& newTime, const string& newStatus) {
        int flightIndex = findIndexByID(id);

        if (flightIndex == -1){
            return false;
        }
        flights[flightIndex].departureTime = newTime;
        flights[flightIndex].status = newStatus;
        return true;
    } 


    void displayGroupedByDestination() {
        if (flights.empty()) { 
            cout << "No flights." << endl;
            return; 
        }
        map<string, vector<Flight>> groups;

        for (const auto& f : flights) groups[f.destination].push_back(f);

        for (auto &p : groups) {
            cout << "\nDestination: " << p.first << "\n";
            cout << "-------------------------------------------\n";
            for (const auto& fl : p.second) fl.display();
        }
    }

    void displayGroupedByStatus() {

        if (flights.empty()) { 
            cout << "No flights." << endl;
            return; 
        }

        map<string, vector<Flight>> groups;

        for (const auto& f : flights) groups[f.status].push_back(f);

        for (auto &p : groups) {
            cout << "\nStatus: " << p.first << "\n";
            cout << "-------------------------------------------\n";
            for (const auto& fl : p.second) fl.display();
        }
    } 

    void displayETAandPunctuality() {

        if (flights.empty()) { 
            cout << "No flights." << endl;
            return; 
        }
        cout << "\nFlightID | Departure | Duration | ETA   | Punctuality\n";
        cout << "----------------------------------------------------\n";

        for (const auto& f : flights) {

            int h=0,m=0; 
            char c;
            stringstream ss(f.departureTime);
            ss >> h >> c >> m;

            if (c != ':' ) {
                 h = 0; 
                 m = 0; 
            }
            

            int totalMin = h*60 + m + (int)round(f.duration * 60.0f);
            totalMin %= 1440;
            int eh = totalMin/60; int em = totalMin%60;
            char buf[6];
            sprintf(buf, "%02d:%02d", eh, em);
            string eta(buf);

            string punctuality;
            if (f.status == "Delayed"){

                punctuality = "Delayed";
            }
            else if (f.status == "Landed"){

                punctuality = "On-Time";
            }
            else{

                punctuality = "Scheduled";
            }

            cout << setw(6) << f.flightID << "   | "
                 << setw(8) << f.departureTime << " | "
                 << setw(6) << fixed << setprecision(1) << f.duration << " | "
                 << setw(5) << eta << " | "
                 << setw(10) << punctuality << '\n';
        }
    }
};

class Screen{
public: 
    void start(){
        BST tree;
        FlightRepository flightrepository;

        flightrepository.LoadFromFile();
        tree.buildBSTFromVector(flightrepository.getAll());

        int choice = 0;

        do{
            cout<<"Flight Management System"<< endl;
            cout<<"1. Insert new flight record"<< endl;
            cout<<"2. Delete a flight record"<< endl;
            cout<<"3. Search for a flight"<< endl;
            cout<<"4. Display flights (sorted by Flight ID)"<< endl;
            cout<<"5. Display flights (grouped by destination)"<< endl;
            cout<<"6. Display flights (grouped by status)"<< endl;
            cout<<"7. Display flights (ETA & Puntuality Status)"<< endl;
            cout<<"8. Reschedule a flight"<< endl;
            cout<<"9. Exit"<< endl;

            cin>>choice;

            //for inserting a flight
            if (choice == 1) {
                int id; 
                string dest, time, status; 
                float dur;

                cout << "Enter Flight ID: "; 
                cin >> id;

                //to check if flight with given ID already exists
                if (flightrepository.findIndexByID(id) != -1) {
                    cout << "Flight ID already exists." << endl;
                    continue;
                }

                cout << "Enter Destination: "; 
                cin >> dest;
                cout << "Enter Departure Time (HH:MM): "; 
                cin >> time;
                cout << "Enter Duration (hours): "; 
                cin >> dur;
                cout << "Enter Status: "; 
                cin >> status;

                Flight f(id, dest, time, dur, status);

                if (flightrepository.insertFlight(f)) {
                    tree.Insert(f);
                }
                else{
                    cout << "Insert Failed." << endl;
                }
            }

            //for deleting a flight
            else if (choice == 2) {

                int id; cout << "Enter Flight ID to delete: "; 
                cin >> id;

                if (flightrepository.deleteFlightByID(id)) {
                    tree.Delete(id);
                    cout << "Flight deleted successfully!" << endl;
                }

                else{
                     cout << "Flight ID not found." << endl;
                }
            }

            // for searching a flight
            else if (choice == 3) {
                int id; cout << "Enter Flight ID to search: "; 
                cin >> id;

                int flightIndex = flightrepository.findIndexByID(id);

                if (flightIndex  != -1) {
                    cout << "Flight found:" << endl;
                    flightrepository.getAll()[flightIndex ].display();
                } 
                else{
                    cout << "Flight not found." << endl;
                }
            }

            //for displaying all flight records by indorder
            else if (choice == 4) {
                tree.buildBSTFromVector(flightrepository.getAll());
                tree.ByID();
            }

            else if (choice == 5) {
                flightrepository.displayGroupedByDestination();
            }

            else if (choice == 6) {
                flightrepository.displayGroupedByStatus();
            }

            else if (choice == 7) {
                flightrepository.displayETAandPunctuality();
            }

            //RESCEDULING FLIGHTS
            else if (choice == 8) {

                int id; cout << "Enter Flight ID to reschedule: "; 
                cin >> id;

                int flightIndex = flightrepository.findIndexByID(id);

                if (flightIndex == -1) {
                    cout << "Flight not found.\n";
                } 
                else {

                    Flight& f = flightrepository.getAll()[flightIndex];

                    cout << "Current details:" << endl;
                    f.display();

                    char ans; 
                    cout << "Do you want to update? (Y/N): ";
                    cin >> ans;

                    if (ans == 'Y' || ans == 'y') {
                        string newTime, newStatus;
                        cout << "Enter new Departure Time (HH:MM): "; 
                        cin >> newTime;
                        cout << "Enter new Status: "; 
                        cin >> newStatus;

                        flightrepository.updateFlight(id, newTime, newStatus);
                        tree.buildBSTFromVector(flightrepository.getAll());
                    } 
                    else {
                        cout << "No changes made." << endl;
                    }

                }
            }

            else if (choice == 9) {
                flightrepository.WriteToFile();
                cout << "Data saved in File." << endl;
                break;
            }

            else {
                cout << "Invalid choice." << endl;
            }

        }while(true);
    }
};

int main() {
    Screen s;
    s.start();
    return 0;
}