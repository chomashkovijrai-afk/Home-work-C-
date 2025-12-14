#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <stack>
#include <stdexcept>

using namespace std;

int applyOperation(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) {
                throw runtime_error("Деление на ноль");
            }
            return a / b;
        default: 
            throw runtime_error("Неизвестная операция: " + string(1, op));
    }
}

int evaluateRPN(const string& expr) {
    stack<int> st;
    stringstream ss(expr);
    string token;

    while (ss >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (st.size() < 2) {
                throw runtime_error("Недостаточно операндов для операции " + token);
            }
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            st.push(applyOperation(a, b, token[0]));
        } else {
            try {
                st.push(stoi(token));
            } catch (const invalid_argument&) {
                throw runtime_error("Некорректный токен: " + token);
            }
        }
    }

    if (st.size() != 1) {
        throw runtime_error("Некорректное выражение: в стеке осталось " + to_string(st.size()) + " элементов");
    }

    return st.top();
}

int main() {
    ifstream inputFile("input.txt");
    ofstream outputFile("output.txt");

    if (!inputFile.is_open()) {
        cerr << "Ошибка: не удалось открыть input.txt" << endl;
        return 1;
    }

    if (!outputFile.is_open()) {
        cerr << "Ошибка: не удалось открыть output.txt" << endl;
        return 1;
    }

    string line;
    while (getline(inputFile, line)) {
        try {
            int result = evaluateRPN(line);
            outputFile << line << " = " << result << endl;
        } catch (const exception& e) {
            outputFile << line << " = ОШИБКА: " << e.what() << endl;
        }
    }

    inputFile.close();
    outputFile.close();

    return 0;
}