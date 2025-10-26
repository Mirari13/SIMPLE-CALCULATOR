#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>

using namespace std;

double applyOp(double a, double b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
    }
    return 0;
}

double evaluatePostfix(const string& expression) {
    stack<double> values;
    stringstream ss(expression);
    string token;

    while (ss >> token) {
        if (isdigit(token[0]) || (token.length() > 1 && token[0] == '-')) {
            values.push(stod(token));
        } else if (token.length() == 1) {

            double val2 = values.top();
            values.pop();

            double val1 = values.top();
            values.pop();

            values.push(applyOp(val1, val2, token[0]));
        }
    }

    return values.top();
}

int main() {
    string user_expression;

    cout << "     Postfix Stack Calculator     " << endl;
    cout << "Enter expression (e.g., 3 4 + 2 *): ";

    getline(cin, user_expression);

    if (!user_expression.empty()) {
        double result = evaluatePostfix(user_expression);
        cout << "\nResult: " << result << endl;
    } else {
        cout << "No expression entered." << endl;
    }

    return 0;
}
