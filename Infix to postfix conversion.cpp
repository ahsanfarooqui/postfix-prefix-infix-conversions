/*
 * Infix to postfix conversion (shunting-yard algorithm) using a linked-list stack.
 *
 * Operands: single letters or digits (a-z, A-Z, 0-9)
 * Operators: + - * / ^   ('^' is right-associative)
 * Parentheses: ( )
 *
 * Example:  a+b*(c^d-e)^(f+g*h)-i   ->   abcd^e-fgh*+^*+i-
 */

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

string infixToPostfix(const string& expr) {
    Stack<char> ops;
    string out;

    for (char c : expr) {
        if (isspace(static_cast<unsigned char>(c))) continue;

        if (isOperand(c)) {
            out += c;
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.isEmpty() && ops.peek() != '(') out += ops.pop();
            if (ops.isEmpty()) throw runtime_error("mismatched ')'");
            ops.pop();  // discard '('
        } else if (isOperator(c)) {
            // Pop operators with higher precedence, or equal precedence when c is left-associative.
            while (!ops.isEmpty() && ops.peek() != '(' &&
                   (precedence(ops.peek()) > precedence(c) ||
                    (precedence(ops.peek()) == precedence(c) && !isRightAssociative(c)))) {
                out += ops.pop();
            }
            ops.push(c);
        } else {
            throw runtime_error(string("invalid character '") + c + "'");
        }
    }

    while (!ops.isEmpty()) {
        char top = ops.pop();
        if (top == '(') throw runtime_error("mismatched '('");
        out += top;
    }
    return out;
}

int main() {
    string line;
    while (true) {
        cout << "Enter an infix expression (blank line to quit): ";
        if (!getline(cin, line) || line.find_first_not_of(" \t\r") == string::npos) break;
        try {
            cout << "The postfix expression is: " << infixToPostfix(line) << "\n\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n\n";
        }
    }
    return 0;
}
