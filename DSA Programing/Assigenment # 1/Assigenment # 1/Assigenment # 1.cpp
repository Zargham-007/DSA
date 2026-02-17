#include <iostream>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* next;
    Node* prev;
    Node(int val) : data(val), next(NULL), prev(NULL) {}
};

// Doubly Linked List Class
class List {
private:
    Node* head;
    Node* tail;
    Node* current; // "current" pointer marker
    int size;

public:
    // Constructor
    List() {
        head = tail = current = NULL;
        size = 0;
    }

    // createList(): initializes a new list (already done in constructor)
    void createList() {
        clear();
        cout << "List created successfully (empty list)." << endl;
    }

    // copy(): copy one list to another
    void copy(List& other) {
        clear();
        Node* temp = other.head;
        while (temp) {
            insert(temp->data, size); // insert at end
            temp = temp->next;
        }
        cout << "List copied successfully." << endl;
    }

    // clear(): remove all elements
    void clear() {
        Node* temp;
        while (head) {
            temp = head;
            head = head->next;
            delete temp;
        }
        tail = current = NULL;
        size = 0;
        cout << "List cleared." << endl;
    }

    // insert(X, pos): insert element at position
    void insert(int X, int pos) {
        if (pos < 0 || pos > size) {
            cout << "Invalid position!" << endl;
            return;
        }
        Node* newNode = new Node(X);
        if (pos == 0) { // insert at head
            newNode->next = head;
            if (head) head->prev = newNode;
            head = newNode;
            if (!tail) tail = head;
        }
        else if (pos == size) { // insert at tail
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        else { // insert in middle
            Node* temp = head;
            for (int i = 0; i < pos - 1; i++)
                temp = temp->next;
            newNode->next = temp->next;
            newNode->prev = temp;
            temp->next->prev = newNode;
            temp->next = newNode;
        }
        size++;
        cout << "Inserted " << X << " at position " << pos << endl;
    }

    // remove(pos): remove element at position
    void remove(int pos) {
        if (pos < 0 || pos >= size) {
            cout << "Invalid position!" << endl;
            return;
        }
        Node* temp = head;
        if (pos == 0) {
            head = head->next;
            if (head) head->prev = NULL;
            else tail = NULL;
        }
        else {
            for (int i = 0; i < pos; i++) temp = temp->next;
            temp->prev->next = temp->next;
            if (temp->next)
                temp->next->prev = temp->prev;
            else
                tail = temp->prev;
        }
        delete temp;
        size--;
        cout << "Element removed from position " << pos << endl;
    }

    // get(pos): get element at position
    int get(int pos) {
        if (pos < 0 || pos >= size) {
            cout << "Invalid position!" << endl;
            return -1;
        }
        Node* temp = head;
        for (int i = 0; i < pos; i++)
            temp = temp->next;
        return temp->data;
    }

    // update(X, pos): replace element at pos with X
    void update(int X, int pos) {
        if (pos < 0 || pos >= size) {
            cout << "Invalid position!" << endl;
            return;
        }
        Node* temp = head;
        for (int i = 0; i < pos; i++)
            temp = temp->next;
        temp->data = X;
        cout << "Updated position " << pos << " with value " << X << endl;
    }

    // find(X): check if element exists
    bool find(int X) {
        Node* temp = head;
        int pos = 0;
        while (temp) {
            if (temp->data == X) {
                cout << "Element " << X << " found at position " << pos << endl;
                return true;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Element " << X << " not found." << endl;
        return false;
    }

    // length(): return size
    int length() {
        return size;
    }

    // print list
    void print() {
        Node* temp = head;
        cout << "List: ";
        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // ----- Operations for "current" pointer -----

    // start(): move current to first element
    void start() {
        current = head;
        cout << "Current moved to start." << endl;
    }

    // tail(): move current to last element
    void tailPos() {
        current = tail;
        cout << "Current moved to end." << endl;
    }

    // next(): move current one step forward
    void next() {
        if (current && current->next) {
            current = current->next;
            cout << "Moved current to next element." << endl;
        }
        else {
            cout << "Already at the end or list empty." << endl;
        }
    }

    // back(): move current one step backward
    void back() {
        if (current && current->prev) {
            current = current->prev;
            cout << "Moved current back one element." << endl;
        }
        else {
            cout << "Already at start or list empty." << endl;
        }
    }

    // show current element
    void showCurrent() {
        if (current)
            cout << "Current element: " << current->data << endl;
        else
            cout << "Current is NULL (not set)." << endl;
    }
};

// Main Function
int main() {
    List list1;
    list1.createList();

    list1.insert(10, 0);
    list1.insert(20, 1);
    list1.insert(30, 2);
    list1.print();

    list1.start();
    list1.showCurrent();
    list1.next();
    list1.showCurrent();

    list1.find(20);
    list1.update(25, 1);
    list1.print();

    cout << "Element at position 2: " << list1.get(2) << endl;
    cout << "Length: " << list1.length() << endl;

    list1.remove(1);
    list1.print();

    list1.tailPos();
    list1.showCurrent();
    list1.back();
    list1.showCurrent();

    return 0;
}