#include <iostream>
#include <stdexcept>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class Stack {
private:
    Node* top;

public:
    Stack() : top(nullptr) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool isEmpty() const {
        return top == nullptr;
    }

    void push(int value) {
        Node* newNode = new Node{value, top};
        top = newNode;
    }

    int pop() {
        if (isEmpty()) {
            throw underflow_error("Stack is empty, cannot pop.");
        }
        Node* temp = top;
        int value = temp->data;
        top = top->next;
        delete temp;
        return value;
    }

    int peek() const {
        if (isEmpty()) {
            throw underflow_error("Stack is empty, cannot peek.");
        }
        return top->data;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return;
        }
        cout << "Stack (top -> bottom): ";
        for (Node* current = top; current != nullptr; current = current->next) {
            cout << current->data << " ";
        }
        cout << endl;
    }
};

int main() {
    Stack s;

    s.display();
    try {
        s.pop();
    } catch (const underflow_error& e) {
        cout << "Error: " << e.what() << endl;
    }

    s.push(10);
    s.push(-5);
    s.push(0);
    s.push(42);
    s.display();

    cout << "Peek: " << s.peek() << endl;
    cout << "Popped: " << s.pop() << endl;
    cout << "Popped: " << s.pop() << endl;
    s.display();

    while (!s.isEmpty()) {
        cout << "Popped: " << s.pop() << endl;
    }
    s.display();
    try {
        s.peek();
    } catch (const underflow_error& e) {
        cout << "Error: " << e.what() << endl;
    }

    s.push(7);
    s.push(8);
    s.display();

    return 0;
}