#include <iostream>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

struct Student {
    string surname;
    string initials;
    int grades[5];
};

struct Node {
    Student data;
    Node* next;
};

// ---------- INPUT SAFETY ----------
int readInt(int minV, int maxV) {
    int x;
    while (true) {
        cin >> x;
        if (!cin.fail() && x >= minV && x <= maxV) return x;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Try again: ";
    }
}

string readStr() {
    string s;
    cin >> s;
    return s;
}

// ---------- CREATE ----------
Student createStudent() {
    Student s;

    cout << "Surname: ";
    s.surname = readStr();

    cout << "Initials: ";
    s.initials = readStr();

    cout << "Enter 5 grades:\n";
    for (int i = 0; i < 5; i++) {
        cout << "Grade " << i + 1 << ": ";
        s.grades[i] = readInt(2, 5);
    }
    return s;
}

// ---------- LIST OPS ----------
Node* add(Node* head, Student s) {
    return new Node{ s, head };
}

void printStudent(Student s) {
    cout << s.surname << " " << s.initials << " | ";
    for (int i = 0; i < 5; i++) cout << s.grades[i] << " ";
    cout << endl;
}

void printList(Node* head) {
    while (head) {
        printStudent(head->data);
        head = head->next;
    }
}

bool onlyFives(Student s) {
    for (int i = 0; i < 5; i++)
        if (s.grades[i] != 5) return false;
    return true;
}

bool hasThree(Student s) {
    for (int i = 0; i < 5; i++)
        if (s.grades[i] == 3) return true;
    return false;
}

bool hasTwo(Student s) {
    for (int i = 0; i < 5; i++)
        if (s.grades[i] == 2) return true;
    return false;
}

// ---------- DELETE ----------
Node* deleteTwos(Node* head) {
    Node* cur = head;
    Node* prev = nullptr;

    while (cur) {
        if (hasTwo(cur->data)) {
            Node* del = cur;

            if (prev) prev->next = cur->next;
            else head = cur->next;

            cur = cur->next;
            delete del;
        }
        else {
            prev = cur;
            cur = cur->next;
        }
    }
    return head;
}

// ---------- FILE ----------
void save(Node* head, string file) {
    ofstream f(file);

    while (head) {
        f << head->data.surname << " "
            << head->data.initials << " ";
        for (int i = 0; i < 5; i++)
            f << head->data.grades[i] << " ";
        f << endl;

        head = head->next;
    }
}

Node* load(string file) {
    ifstream f(file);
    Node* head = nullptr;

    while (true) {
        Student s;
        f >> s.surname >> s.initials;
        if (f.fail()) break;

        for (int i = 0; i < 5; i++)
            f >> s.grades[i];

        head = add(head, s);
    }
    return head;
}

// ---------- MAIN ----------
int main() {
    Node* head = nullptr;
    int choice;
    string file;

    do {
        cout << "\n1 Add\n2 Show\n3 Only 5\n4 Has 3\n5 Delete 2\n6 Save\n7 Load\n0 Exit\n";
        cin >> choice;

        if (choice == 1) head = add(head, createStudent());

        else if (choice == 2) printList(head);

        else if (choice == 3) {
            Node* t = head;
            while (t) {
                if (onlyFives(t->data)) printStudent(t->data);
                t = t->next;
            }
        }

        else if (choice == 4) {
            Node* t = head;
            while (t) {
                if (hasThree(t->data)) printStudent(t->data);
                t = t->next;
            }
        }

        else if (choice == 5) head = deleteTwos(head);

        else if (choice == 6) {
            cout << "file: ";
            cin >> file;
            save(head, file);
        }

        else if (choice == 7) {
            cout << "file: ";
            cin >> file;
            head = load(file);
        }

    } while (choice != 0);
}