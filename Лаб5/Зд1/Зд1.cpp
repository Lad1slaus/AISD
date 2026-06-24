#include <iostream>
#include <stack>
#include <string>

using namespace std;

bool isValid(const string& s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;

            char top = st.top();
            st.pop();

            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) {
                return false;
            }
        }
    }

    return st.empty();
}

int main() {
    setlocale(LC_ALL, "ru");
    string input;
    cout << "Введите строку: ";
    getline(cin, input);

    if (isValid(input)) {
        cout << "скобки расставлены верно" << endl;
    }
    else {
        cout << "скобки расставлены не верно" << endl;
    }

    return 0;
}