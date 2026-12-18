#include <iostream>
#include <limits>
using namespace std;

// Module 1: Array-based Stack ADT (LIFO)
class Stack {
private:
    static const int MAX = 100;
    unsigned long long data[MAX];
    int top;

public:
    Stack() : top(-1) {}

    bool isEmpty() const {
        return top == -1;
    }

    bool isFull() const {
        return top == MAX - 1;
    }

    bool push(unsigned long long value) {
        if (isFull()) {
            cout << "Stack Overflow! Cannot push " << value << endl;
            return false;
        }
        data[++top] = value;
        return true;
    }

    unsigned long long pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! Cannot pop from empty stack." << endl;
            return 0;
        }
        return data[top--];
    }

    unsigned long long peek() const {
        if (isEmpty()) {
            cout << "Stack is empty!" << endl;
            return 0;
        }
        return data[top];
    }

    void displayBottomToTop() const {
        if (isEmpty()) {
            cout << "[]" << endl;
            return;
        }
        cout << "[";
        for (int i = 0; i <= top; i++) {
            cout << data[i];
            if (i < top) cout << ", ";
        }
        cout << "]  (top = " << data[top] << ")" << endl;
    }
};

// Module 2: Input validation (handles non-integers, negatives, and overflow)
int getValidInput() {
    int n;
    while (true) {
        cout << "Enter a non-negative integer n (0 - 20): ";
        if (!(cin >> n)) {
            cout << "Invalid input. Please enter an integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (n < 0) {
            cout << "Factorial is undefined for negative numbers.\n";
            continue;
        }
        if (n > 20) {
            cout << "Value exceeds 64-bit limit (max 20!). Enter 0 to 20.\n";
            continue;
        }
        return n;
    }
}

// Module 3: Forward Stack (builds bottom-up: 1! -> 2! -> ... -> n!)
unsigned long long factorialForwardStack(int n) {
    Stack s;
    cout << "\n--- Forward Stack (Ascending: 1! to " << n << "!) ---\n";

    if (n == 0) {
        s.push(1);
        cout << "0! = 1\n";
        cout << "Stack (bottom -> top): ";
        s.displayBottomToTop();
        return s.peek();
    }

    s.push(1);
    cout << "1! = 1\n";

    for (int i = 2; i <= n; i++) {
        unsigned long long prev = s.peek();
        unsigned long long curr = prev * static_cast<unsigned long long>(i);
        s.push(curr);
        cout << i << "! = " << (i - 1) << "! x " << i << " = " << curr << "\n";
    }

    cout << "Stack (bottom -> top): ";
    s.displayBottomToTop();

    return s.peek();
}

// Module 4: Backward Stack (pushes n down to 1, then pops 1 up to n)
unsigned long long factorialBackwardStack(int n) {
    Stack s;
    cout << "\n--- Backward Stack (Descending push: " << n << " down to 1, then pop) ---\n";

    if (n == 0) {
        s.push(1);
        cout << "0! = 1\n";
        cout << "Stack (bottom -> top): ";
        s.displayBottomToTop();
        return s.pop();
    }

    // Phase 1: Push backward (simulates descending recursive calls)
    for (int i = n; i >= 1; i--) {
        s.push(static_cast<unsigned long long>(i));
    }
    cout << "After push phase (bottom -> top): ";
    s.displayBottomToTop();

    // Phase 2: Pop and multiply (simulates stack unwinding)
    unsigned long long result = 1;
    while (!s.isEmpty()) {
        unsigned long long val = s.pop();
        if (val == 1) {
            result = 1;
            cout << "1! = 1\n";
        } else {
            result *= val;
            cout << val << "! = " << (val - 1) << "! x " << val << " = " << result << "\n";
        }
    }

    return result;
}

// Module 5: Main Driver
int main() {
    char choice;
    do {
        int n = getValidInput();

        unsigned long long forwardResult = factorialForwardStack(n);
        cout << "Forward Stack Final Answer:  " << n << "! = " << forwardResult << "\n";

        unsigned long long backwardResult = factorialBackwardStack(n);
        cout << "Backward Stack Final Answer: " << n << "! = " << backwardResult << "\n";

        cout << "\nCompute factorial for another number? (y/n): ";
        cin >> choice;
        cout << "\n";
    } while (choice == 'y' || choice == 'Y');

    return 0;
}