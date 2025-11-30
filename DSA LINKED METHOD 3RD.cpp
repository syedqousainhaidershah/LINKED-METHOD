#include <iostream>
using namespace std;

struct Node {
    int patientID;
    Node* next;
};

class Hospital {
    Node* head;
public:
    Hospital() { head = NULL; }

    void insert(int id, bool atBeginning) {
        Node* n = new Node();
        n->patientID = id;
        n->next = atBeginning ? head : NULL;
        if (atBeginning) head = n;
        else {
            if (!head) head = n;
            else {
                Node* t = head;
                while (t->next) t = t->next;
                t->next = n;
            }
        }
        cout << "Patient added.\n";
    }

    void display() {
        if (!head) { cout << "No patients.\n"; return; }
        Node* t = head;
        while (t) { cout << t->patientID << " "; t = t->next; }
        cout << "\n";
    }

    void search(int id) {
        Node* t = head; int pos = 0;
        while (t) { if (t->patientID == id) { cout << "Found at " << pos << "\n"; return; } t=t->next; pos++; }
        cout << "Not found\n";
    }

    void remove(int id) {
        if (!head) { cout << "No patients.\n"; return; }
        if (head->patientID == id) { Node* t = head; head=head->next; delete t; cout<<"Removed\n"; return; }
        Node* t=head;
        while (t->next && t->next->patientID != id) t=t->next;
        if (!t->next) cout<<"Not found\n";
        else { Node* del=t->next; t->next=t->next->next; delete del; cout<<"Removed\n"; }
    }
};
int main() {
    Hospital h;
    int choice, id;
    while (true) {
        cout << "\n1. Add patient end 2. Add emergency 3. Display 4. Search 5. Remove 6. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) { 
            cout << "Enter Patient ID: ";
            cin >> id; 
            h.insert(id, false); 
        }
        else if (choice == 2) { 
            cout << "Enter Emergency Patient ID: ";
            cin >> id; 
            h.insert(id, true); 
        }
        else if (choice == 3) {
            h.display();
        }
        else if (choice == 4) { 
            cout << "Enter Patient ID to search: ";
            cin >> id; 
            h.search(id); 
        }
        else if (choice == 5) { 
            cout << "Enter Patient ID to remove: ";
            cin >> id; 
            h.remove(id); 
        }
        else if (choice == 6) { 
            cout << "Exiting program.\n"; 
            break; 
        }
        else {
            cout << "Invalid choice!\n";
        }
    }
}
