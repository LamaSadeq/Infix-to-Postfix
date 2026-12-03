#include <iostream>
#include <string>
using namespace std;

class Stack {
    static const int MAX = 1000;
    char arr[MAX];
    int topIdx;

    bool isnum(char ch) const {
        return ch >= '0' && ch <= '9';
    }

    int precedence(char op) const {
        if (op == '^') return 3;
        if (op == '*' || op == '/') return 2;
        if (op == '+' || op == '-') return 1;
        return 0;
    }

    bool isoperator(char ch) const {
        return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
    }

    bool isRightAss(char op) const {
        return op == '^';
    }

public:
    Stack() {
        topIdx = -1;
    }

    bool empty() const {
        return topIdx == -1;
    }

    bool isFull() const {
        return topIdx == MAX - 1;
    }

    void push(char ch) {
        if (!isFull()) {
            arr[++topIdx] = ch;
        }
    }

    void pop() {
        if (!empty()) {
            topIdx--;
        }
    }

    char top() const {
        if (!empty()) {
            return arr[topIdx];
        }
        return '\0';
    }
    string infix_to_postfix(string infix);
};

string Stack :: infix_to_postfix(string infix) {
    Stack temp;
    string postfix = "";

    for (char ch : infix) {
        if (ch == ' ') {
            continue;
        }

        if (isnum(ch)) {
            postfix += ch;
        }
        else if (ch == '('){
            temp.push(ch);
        }
        else if (ch == ')') {
            while (!temp.empty() && temp.top() != '(') {
                postfix += temp.top();
                temp.pop();
            }
            if (!temp.empty() && temp.top() == '(') {
                temp.pop();
            }
        }
        else if (isoperator(ch)){
            while (!temp.empty() && temp.top() != '(' && !isnum(ch)) {
                char top = temp.top();
                int ptop = precedence(top);
                int pcurr = precedence(ch);

                if (ptop > pcurr || (ptop == pcurr && !isRightAss(ch))) {
                    postfix += top;
                    temp.pop();
                }
                else {
                    break;
                }
            }
            temp.push(ch);
        }
        else {
            postfix += ch;
        }
    }

    while (!temp.empty()) {
        if (temp.top() != '(') {
            postfix += temp.top();
        }
        temp.pop();
    }

    return postfix;
}


int main() {
    Stack st;
    string infix = "a + b * c - (a + v / c) ^ h";
    cout<<st.infix_to_postfix(infix)<<endl;
}
