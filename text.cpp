#include <iostream>
#include <cctype>   // For isdigit()
using namespace std;

// Structure of a stack node
struct Cel {
    double data;
    Cel* next;
};

// Function to push a value onto the stack (passed by reference)
void push(Cel*& top, double value) {
    Cel* newCel = new Cel;
    newCel->data = value;
    newCel->next = top;
    top = newCel;
}

// Function to pop the value from the top of the stack and return it
double pop(Cel*& top) {
    if (top == NULL) {
        cerr << "Error: Empty stack, pop impossible." << endl;
        return 0; // In case of error, return 0.
    }
    Cel* temp = top;
    double value = top->data;
    top = top->next;
    delete temp;
    return value;
}

// Function that evaluates a postfix expression by traversing a character array
// Uses a stack implemented as a linked list.
double evaluatePostfix(const char* expression) {
    Cel* stackTop = NULL; // Stack is initially empty
    int i = 0;
    
    while (expression[i] != '\0') {
        // Ignore spaces
        if (expression[i] == ' ') {
            i++;
            continue;
        }
        
        // If it's a digit, convert it to a numeric value
        if (isdigit(expression[i])) {
            double val = expression[i] - '0';
            push(stackTop, val);
        } else {  // Otherwise, the character is assumed to be an operator
            // Pop the two required operands
            if (stackTop == NULL || stackTop->next == NULL) {
                cerr << "Error: Invalid expression, not enough operands." << endl;
                return 0;
            }
            double op2 = pop(stackTop);
            double op1 = pop(stackTop);
            double result = 0;
            char op = expression[i];
            
            switch (op) {
                case '+':
                    result = op1 + op2;
                    break;
                case '-':
                    result = op1 - op2;
                    break;
                case '*':
                    result = op1 * op2;
                    break;
                case '/':
                    if (op2 == 0) {
                        cerr << "Error: Division by zero." << endl;
                        return 0;
                    }
                    result = op1 / op2;
                    break;
                default:
                    cerr << "Error: Unknown operator (" << op << ")." << endl;
                    return 0;
            }
            push(stackTop, result);
        }
        i++;
    }
    
    // At the end, there must be exactly one element left in the stack: the final result
    if (stackTop == NULL || stackTop->next != NULL) {
        cerr << "Error: Invalid expression (stack not empty at the end)." << endl;
        return 0;
    }
    
    double res = pop(stackTop);
    return res;
}

int main() {
    // Example of a postfix expression as a character string
    // Example: "3 2 7 * 4 - +"
    // Corresponds to the arithmetic expression: 3 + (2*7 - 4) = 3 + (14 - 4) = 13.
    const char* expression = "3 2 7 * 4 - +";
    double result = evaluatePostfix(expression);
    
    cout << "The result of the expression is: " << result << endl;
    
    return 0;
}