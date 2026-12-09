/*
 * Postfix expression evaluation using a linked-list stack.
 *
 * Input formats:
 *   - Without spaces, every digit is a separate operand:      23*5+    -> 11
 *   - With spaces, tokens may be multi-digit numbers:         12 3 * 5 +  -> 41
 * Operators: + - * / ^   (integer arithmetic; '/' truncates toward zero)
 */

#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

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

bool isOperator(const string& t) {
    return t.size() == 1 && (t[0] == '+' || t[0] == '-' || t[0] == '*' || t[0] == '/' || t[0] == '^');
}

bool isNumber(const string& t) {
    if (t.empty()) return false;
    for (char c : t)
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

vector<string> tokenize(const string& expr) {
    vector<string> tokens;
    if (expr.find(' ') != string::npos) {
        istringstream in(expr);
        string tok;
        while (in >> tok) tokens.push_back(tok);
    } else {
        for (char c : expr)
            if (!isspace(static_cast<unsigned char>(c))) tokens.push_back(string(1, c));
    }
    return tokens;
}

long long power(long long base, long long exp) {
    if (exp < 0) throw runtime_error("negative exponents are not supported in integer mode");
    long long result = 1;
    while (exp-- > 0) result *= base;
    return result;
}

long long evaluatePostfix(const string& expr) {
    Stack<long long> st;
    for (const string& tok : tokenize(expr)) {
        if (isNumber(tok)) {
            st.push(stoll(tok));
        } else if (isOperator(tok)) {
            long long op1 = st.pop();  // right operand
            long long op2 = st.pop();  // left operand
            switch (tok[0]) {
                case '+': st.push(op2 + op1); break;
                case '-': st.push(op2 - op1); break;
                case '*': st.push(op2 * op1); break;
                case '/':
                    if (op1 == 0) throw runtime_error("division by zero");
                    st.push(op2 / op1);
                    break;
                case '^': st.push(power(op2, op1)); break;
            }
        } else {
            throw runtime_error("invalid token '" + tok + "'");
        }
    }
    long long result = st.pop();
    if (!st.isEmpty()) throw runtime_error("malformed expression (too many operands)");
    return result;
}

int main() {
    string line;
    while (true) {
        cout << "Enter a postfix expression, e.g. 23*5+ or 12 3 * 5 + (blank line to quit): ";
        if (!getline(cin, line) || line.find_first_not_of(" \t\r") == string::npos) break;
        try {
            cout << "Evaluated postfix result is: " << evaluatePostfix(line) << "\n\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n\n";
        }
    }
    return 0;
}
