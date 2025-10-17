#include <iostream>
#include <fstream>
#include <string>

using namespace std;
const string VALID_OPERATORS = {'+', '-', '*', '/'};

class binop {
    private:
        double operand1;
        double operand2;
        char operator_;

    public:
        binop(double operand1, double operand2, char op) {
            this->operator_ = op;
            this->operand1 = operand1;
            this->operand2 = operand2;
        }

        double getOperand1(){
            return this->operand1;
        }
        
        double getOperand2(){
            return this->operand2;
        }
        
        char getOperator_(){
            return this->operator_;
        }

        double evaluate (){
            switch (operator_) {
                case '+':
                    return operand1 + operand2;
                case '-':
                    return operand1 - operand2;
                case '*':
                    return operand1 * operand2;
                case '/':
                    if (operand2 == 0) throw runtime_error("Division by 0");
                    
                    return operand1 / operand2;
                defualt:
                    return 0;
            }
        }
};

double stodWithError(const string& str){
    try { 
        // check if the passed string is a valid floating point number
        for(char c : str){
            if(!(isdigit(c) || c == ' ' || c == '.')) {
                throw invalid_argument("");
            }
        }

        double x = stod(str);

        return x;
    } catch (const exception& e ){
        throw invalid_argument(str + " is not a valid number");
    }
}


int main(int, char**){
    const int ARR_LENGTH = 4;

    binop *arr[ARR_LENGTH];
    ofstream outputFile("test.txt");

    for(int i = 0; i < ARR_LENGTH; i++){
        while (true) {
            try {
                cout << "Input an expression (" << i << "/" << ARR_LENGTH << "): ";
                string str;
                getline(cin, str);
                
                int operatorIndex = -1;
                for (int j = 0; j < str.length(); j++){
                    char c = str[j];

                    for (char op : VALID_OPERATORS) {
                        if (c == op) {
                            operatorIndex = j;
                            break;
                        }
                    }

                    if (operatorIndex != -1) break;
                }

                if (operatorIndex == -1) throw invalid_argument("Malformed expression");

                char operator_ = str[operatorIndex];
                double operand1 = stodWithError(str.substr(0, operatorIndex));
                double operand2 = stodWithError(str.substr(operatorIndex+1));


                arr[i] = new binop(operand1, operand2, operator_);
                break;
            } catch(const exception& e) {
                cerr << e.what() << '\n';
            } 
        }
    }

    for (auto i: arr){
        try {
            outputFile << i->getOperand1() << ' ' 
                       << i->getOperator_() << ' ' 
                       << i->getOperand2() << ' ' 
                       << '=' << ' ' 
                       << i->evaluate() << endl;
        } catch (const exception& e ){ 
            // set output to undefined (division by 0)
            outputFile << "undefined" << endl;
        }
        delete i;
    }

    outputFile.close();
    return 0;
}