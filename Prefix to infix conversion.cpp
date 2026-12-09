/*
 * Prefix to infix conversion using a linked-list stack of strings.
 *
 * The prefix expression is scanned from right to left: operands are pushed,
 * and each operator combines the top two entries (top = left operand).
 *
 * Operands: single letters or digits (a-z, A-Z, 0-9)
 * Operators: + - * / ^
 *
 * Example:  *-A/BC-/AKL   ->   ((A-(B/C))*((A/K)-L))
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
        if (!head) throw runtime_error("malformed expression (not enough operands)");
        Node* n = head;
        T val = n->val;
        head = n->next;
        delete n;
        return val;
    }

    bool isEmpty() const { return head == nullptr; }
};

bool isOperand(char c) { return isalnum(static_cast<unsigned char>(c)) != 0; }
bool isOperator(char c) { return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; }

string prefixToInfix(const string& expr) {
    Stack<string> st;
    for (auto it = expr.rbegin(); it != expr.rend(); ++it) {
        char c = *it;
        if (isspace(static_cast<unsigned char>(c))) continue;
        if (isOperand(c)) {
            st.push(string(1, c));
        } else if (isOperator(c)) {
            string left = st.pop();
            string right = st.pop();
            st.push("(" + left + c + right + ")");
        } else {
            throw runtime_error(string("invalid character '") + c + "'");
        }
    }
    string result = st.pop();
    if (!st.isEmpty()) throw runtime_error("malformed expression (too many operands)");
    return result;
}

int main() {
    string line;
    while (true) {
        cout << "Enter a prefix expression (blank line to quit): ";
        if (!getline(cin, line) || line.find_first_not_of(" \t\r") == string::npos) break;
        try {
            cout << "The infix expression is: " << prefixToInfix(line) << "\n\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n\n";
        }
    }
    return 0;
}
