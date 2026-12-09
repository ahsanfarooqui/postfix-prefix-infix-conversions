/*
 * Infix to prefix conversion using a linked-list stack.
 *
 * Method: reverse the expression (swapping '(' and ')'), convert it to a
 * postfix-like form with the associativity rule mirrored, then reverse the result.
 *
 * Operands: single letters or digits (a-z, A-Z, 0-9)
 * Operators: + - * / ^   ('^' is right-associative)
 *
 * Example:  (a-b/c)*(a/k-l)   ->   *-a/bc-/akl
 */

#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class Stack {
    struct Node {
        T val;
        Node* next;
    };
    Node* head = nullptr;

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack() {
        while (head) {
            Node* n = head;
            head = head->next;
            delete n;
        }
    }

    void push(const T& val) { head = new Node{val, head}; }

    T pop() {
        if (!head) throw runtime_error("malformed expression (stack underflow)");
        Node* n = head;
        T val = n->val;
        head = n->next;
        delete n;
        return val;
    }

    const T& peek() const {
        if (!head) throw runtime_error("malformed expression (stack is empty)");
        return head->val;
    }

    bool isEmpty() const { return head == nullptr; }
};

bool isOperand(char c) { return isalnum(static_cast<unsigned char>(c)) != 0; }
bool isOperator(char c) { return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; }
bool isRightAssociative(char c) { return c == '^'; }

int precedence(char op) {
    switch (op) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '^': return 3;
        default: return -1;
    }
}

string infixToPrefix(const string& expr) {
    // 1. Reverse and swap parentheses.
    string rev;
    for (auto it = expr.rbegin(); it != expr.rend(); ++it) {
        char c = *it;
        if (isspace(static_cast<unsigned char>(c))) continue;
        if (c == '(') c = ')';
        else if (c == ')') c = '(';
        rev += c;
    }

    // 2. Shunting-yard with mirrored associativity.
    Stack<char> ops;
    string out;
    for (char c : rev) {
        if (isOperand(c)) {
            out += c;
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.isEmpty() && ops.peek() != '(') out += ops.pop();
            if (ops.isEmpty()) throw runtime_error("mismatched parentheses");
            ops.pop();
        } else if (isOperator(c)) {
            while (!ops.isEmpty() && ops.peek() != '(' &&
                   (precedence(ops.peek()) > precedence(c) ||
                    (precedence(ops.peek()) == precedence(c) && isRightAssociative(c)))) {
                out += ops.pop();
            }
            ops.push(c);
        } else {
            throw runtime_error(string("invalid character '") + c + "'");
        }
    }
    while (!ops.isEmpty()) {
        char top = ops.pop();
        if (top == '(') throw runtime_error("mismatched parentheses");
        out += top;
    }

    // 3. Reverse to obtain the prefix expression.
    reverse(out.begin(), out.end());
    return out;
}

int main() {
    string line;
    while (true) {
        cout << "Enter an infix expression (blank line to quit): ";
        if (!getline(cin, line) || line.find_first_not_of(" \t\r") == string::npos) break;
        try {
            cout << "The prefix expression is: " << infixToPrefix(line) << "\n\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n\n";
        }
    }
    return 0;
}
