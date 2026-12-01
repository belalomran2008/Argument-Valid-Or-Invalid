
#include <iostream>
#include <cmath>
#include <string>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return tolower(c);
    });
    return s;
}

void replaceAll(string& s, const string& from, const string& to) {
    size_t position = 0;

    while ((position = s.find(from, position)) != string::npos) {
        s.replace(position, from.length(), to);
        position += to.length();
    }
}

int getVariableValue(char variable, char variables[], int values[], int no_variables) {
    for (int i = 0; i < no_variables; i++) {
        if (toupper(static_cast<unsigned char>(variable)) ==
            toupper(static_cast<unsigned char>(variables[i]))) {
            return values[i];
        }
    }

    return -1;
}

int evaluateExpression(string expression, char variables[], int values[], int no_variables) {
    string normalized = toLower(expression);

    replaceAll(normalized, "¬", " not ");
    replaceAll(normalized, "∧", " and ");
    replaceAll(normalized, "∨", " or ");
    replaceAll(normalized, "↔", " <-> ");
    replaceAll(normalized, "→", " -> ");

    replaceAll(normalized, "->", " -> ");
    replaceAll(normalized, "<->", " <-> ");

    stringstream input(normalized);

    string first, op, second;

    input >> first;

    if (first == "not") {
        input >> second;
        return !getVariableValue(second[0], variables, values, no_variables);
    }

    input >> op >> second;

    int first_value = getVariableValue(first[0], variables, values, no_variables);
    int second_value = getVariableValue(second[0], variables, values, no_variables);

    if (op == "and") {
        return first_value && second_value;
    }
    else if (op == "or") {
        return first_value || second_value;
    }
    else if (op == "->") {
        return !first_value || second_value;
    }
    else if (op == "<->") {
        return first_value == second_value;
    }

    return first_value;
}

void runTruthTable(char variables[], int no_variables, string premises[], int no_premises, string conclusion) {
    int values[1000];

    cout << "Number of variables: " << no_variables << endl;
    cout << "Variable names: ";

    for (int i = 0; i < no_variables; i++) {
        cout << variables[i] << " ";
    }

    cout << endl;
    cout << "Truth Table:" << endl;

    int rows = pow(2, no_variables);
    bool premisesSatisfiable = false;
    bool isValid = true;

    for (int j = 0; j < no_variables; j++) {
        cout << left << setw(12) << variables[j];
    }

    for (int k = 0; k < no_premises; k++) {
        cout << left << setw(12) << premises[k];
    }

    cout << left << setw(12) << conclusion << endl;

    for (int i = 0; i < rows; i++) {
        bool allPremisesTrue = true;

        for (int j = 0; j < no_variables; j++) {
            values[j] = (i / static_cast<int>(pow(2, no_variables - j - 1))) % 2;
            cout << left << setw(12) << values[j];
        }

        for (int k = 0; k < no_premises; k++) {
            int result = evaluateExpression(premises[k], variables, values, no_variables);

            if (result == 0) {
                allPremisesTrue = false;
            }

            cout << left << setw(12) << result;
        }

        if (allPremisesTrue) {
            premisesSatisfiable = true;
        }

        int conclusion_result = evaluateExpression(conclusion, variables, values, no_variables);

        if (allPremisesTrue && conclusion_result == 0) {
            isValid = false;
        }

        cout << left << setw(12) << conclusion_result << endl;
    }

    if (premisesSatisfiable) {
        cout << "The premises are satisfiable." << endl;
    }
    else {
        cout << "The premises are not satisfiable." << endl;
    }

    if (isValid) {
        cout << "The argument is valid." << endl;
    }
    else {
        cout << "The argument is invalid." << endl;
    }
}

int main() {
    int mode;

    cout << "Choose a mode:" << endl;
    cout << "1. Assignment Mode" << endl;
    cout << "2. Sandbox Mode" << endl;
    cout << "Enter mode: ";
    cin >> mode;

    if (mode == 1) {
        char variables[] = {'P', 'Q', 'R', 'S'};
        int no_variables = 4;

        string premises[] = {
            "P OR Q",
            "Q OR R",
            "Q -> S"
        };

        int no_premises = 3;
        string conclusion = "S OR P";

        cout << endl << "Assignment Mode" << endl;
        cout << "P = I played football" << endl;
        cout << "Q = I ate breakfast" << endl;
        cout << "R = I played basketball" << endl;
        cout << "S = I am happy" << endl << endl;

        runTruthTable(variables, no_variables, premises, no_premises, conclusion);
    }
    else if (mode == 2) {
        int no_variables;
        char variables[1000];

        cout << endl << "Sandbox Mode" << endl;

        cout << "Enter number of variables: ";
        cin >> no_variables;

        for (int i = 0; i < no_variables; i++) {
            cout << "Enter letter of variable " << i + 1 << ": ";
            cin >> variables[i];
        }

        string premises[1000];
        int no_premises;

        cout << "Enter Number of premises: ";
        cin >> no_premises;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < no_premises; i++) {
            cout << "Enter Premise " << i + 1 << ": ";
            getline(cin, premises[i]);
        }

        string conclusion;

        cout << "Enter conclusion: ";
        getline(cin, conclusion);

        runTruthTable(variables, no_variables, premises, no_premises, conclusion);
    }
    else {
        cout << "Invalid mode." << endl;
    }

    return 0;
}
