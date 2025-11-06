#include <iostream>
#include <fstream>
#include "StringCalc.h"
using namespace std;

int main() {// our main function
    string filename;//create string variable named filename
    cout << "Enter input filename: ";//ask for filename
    cin >> filename;//get filename from user

    ifstream file(filename);//if filename is invalid, we return an error message(optional check but wnat it included)
    if (!file) {
        cerr << "Error: Cannot open file.\n";
        return 1;
    }

    string num1, num2;//create string variables num1, and num2
    while (file >> num1 >> num2) {//while reading strings
        cout << num1 << " + " << num2 << " = ";//format a print statement that will include the adddition

        if (!isValidDouble(num1)) {//check if num1 is a valid double
            cout << "Invalid number: " << num1 << endl;//if not, print an error message
            continue;
        }
        if (!isValidDouble(num2)) {//same thing but with num2
            cout << "Invalid number: " << num2 << endl;
            continue;
        }

        cout << addStrings(num1, num2) << endl;//if both are vaild, add and print result
    }

    file.close();//close file
    return 0;
}// end program
