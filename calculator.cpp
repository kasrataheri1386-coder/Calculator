#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

// stack khodemoon
class EmptyStackException {};
class FullStackException {};

template <class T>
class Stack {
public:
    int size = 100;
    int top = -1;
    T *elements;

    Stack() {
        elements = new T[size];
    }

    Stack(int len) {
        size = len;
        elements = new T[size];
    }

    T peek() {
        if (top == -1)
            throw EmptyStackException();
        return elements[top];
    }

    void push(T obj) {
        if (top == size - 1)
            throw FullStackException();
        elements[++top] = obj;
    }

    T pop() {
        T obj = peek();
        top--;
        return obj;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == size - 1;
    }
};

bool isop(string s) {
    return s == "+" || s == "-" || s == "*" || s == "/" || s == "^";
}

int prec(string s) {
    if (s == "^") return 3;
    if (s == "*" || s == "/") return 2;
    if (s == "+" || s == "-") return 1;
    return 0;
}

// adad bood ya na
bool isnum(string s) {
    if (s[0] >= '0' && s[0] <= '9') return true;
    if (s[0] == '.') return true;
    if (s[0] == '-' && s.length() > 1) return true;
    return false;
}

// tike tike kardan
vector<string> split(string line) {
    vector<string> t;
    int i = 0;
    while (i < line.length()) {
        char c = line[i];
        if (c == ' ') {
            i++;
        }
        else if ((c >= '0' && c <= '9') || c == '.') {
            string s = "";
            while (i < line.length() && ((line[i] >= '0' && line[i] <= '9') || line[i] == '.')) {
                s += line[i];
                i++;
            }
            t.push_back(s);
        }
        else if (c == '-' && (t.empty() || t.back() == "(" || isop(t.back()))) {
            // adad manfi
            string s = "-";
            i++;
            while (i < line.length() && ((line[i] >= '0' && line[i] <= '9') || line[i] == '.')) {
                s += line[i];
                i++;
            }
            t.push_back(s);
        }
        else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            string s = "";
            while (i < line.length() && ((line[i] >= 'a' && line[i] <= 'z') || (line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= '0' && line[i] <= '9'))) {
                s += line[i];
                i++;
            }
            t.push_back(s);
        }
        else {
            // baghie: + - * / ^ ( )
            string s = "";
            s += c;
            t.push_back(s);
            i++;
        }
    }
    return t;
}

vector<string> topost(vector<string> t) {
    vector<string> res;
    Stack<string> s(100);

    for (int i = 0; i < t.size(); i++) {
        string x = t[i];
        if (x == "(") {
            s.push(x);
        }
        else if (x == ")") {
            while (s.peek() != "(") {
                res.push_back(s.pop());
            }
            s.pop();
        }
        else if (isop(x)) {
            while (!s.isEmpty() && s.peek() != "(" && (prec(s.peek()) > prec(x) || (prec(s.peek()) == prec(x) && x != "^"))) {
                res.push_back(s.pop());
            }
            s.push(x);
        }
        else {
            res.push_back(x);
        }
    }
    while (!s.isEmpty()) {
        string x = s.pop();
        if (x == "(") throw EmptyStackException(); // parantez bashe
        res.push_back(x);
    }
    return res;
}

// az postfix prefix misazim
string topre(vector<string> p) {
    Stack<string> s(100);
    for (int i = 0; i < p.size(); i++) {
        if (isop(p[i])) {
            string b = s.pop();
            string a = s.pop();
            s.push(p[i] + " " + a + " " + b);
        }
        else {
            s.push(p[i]);
        }
    }
    string r = s.pop();
    if (!s.isEmpty()) throw EmptyStackException();
    return r;
}

double calc(vector<string> p) {
    Stack<double> s(100);
    for (int i = 0; i < p.size(); i++) {
        if (isop(p[i])) {
            double b = s.pop();
            double a = s.pop();
            if (p[i] == "+") s.push(a + b);
            if (p[i] == "-") s.push(a - b);
            if (p[i] == "*") s.push(a * b);
            if (p[i] == "/") {
                if (b == 0)
                    throw "taghsim bar sefr!";
                s.push(a / b);
            }
            if (p[i] == "^") s.push(pow(a, b));
        }
        else {
            s.push(stod(p[i]));
        }
    }
    return s.pop();
}

int main() {
    string line;
    cout << "Calculator - infix to postfix & prefix" << endl;
    cout << "(baraye khorooj exit bezan)" << endl;

    while (true) {
        cout << endl << "infix: ";
        getline(cin, line);
        if (line == "exit") break;
        if (line == "") continue;

        try {
            vector<string> t = split(line);
            vector<string> post = topost(t);
            string pre = topre(post);

            cout << "postfix: ";
            for (int i = 0; i < post.size(); i++)
                cout << post[i] << " ";
            cout << endl;
            cout << "prefix: " << pre << endl;

            // hame adad hastan?
            bool num = true;
            for (int i = 0; i < post.size(); i++) {
                if (!isop(post[i]) && !isnum(post[i]))
                    num = false;
            }

            if (num) {
                double r = calc(post);
                cout << "javab: " << r << endl;
            }
            else
                cout << "(symbolic hast, faghat tabdil kardam)" << endl;
        }
        catch (EmptyStackException) {
            cout << "expression eshtebahe" << endl;
        }
        catch (const char *msg) {
            cout << msg << endl;
        }
        catch (FullStackException) {
            cout << "stack por shod" << endl;
        }
    }
    return 0;
}
