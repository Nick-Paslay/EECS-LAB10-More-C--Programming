//Strings in c++ are not my cup of tea so i used ChatGPT and stackoverflow a lot to help me create variables, and the finding out of a valid double. 

#include "StringCalc.h"
#include <cctype>

bool isValidDouble(const string& str) {
    if (str.empty()) return false;//string check for empty string 
    int i = 0, n = str.size();//variables for size and index

    // Optional sign
    if (str[i] == '+' || str[i] == '-') i++; //skip sign 
    if (i == n) return false; // sign only, invalid

    bool hasDigit = false, hasDot = false;
    bool leftDigit = false, rightDigit = false;

    for (; i < n; ++i) { //move through the string, find the digits and decimal points 
        if (isdigit(str[i])) { 
            hasDigit = true;
            if (!hasDot) leftDigit = true;//if before decimal, set leftDigit to true
            else rightDigit = true;
        }
        else if (str[i] == '.') {
            if (hasDot) return false; // more than one decimal point
            hasDot = true;// see decimal point
        }
        else return false; // invalid char
    }

    if (!hasDigit) return false;
    if (hasDot && (!leftDigit || !rightDigit)) return false;
    return true;
}
string addStrings(string num1, string num2) {
    bool neg1 = (num1[0] == '-');//check for negative sign
    bool neg2 = (num2[0] == '-');//same but for num2
    if (neg1 || neg2) return "Signed addition not implemented yet.";//error message

    if (num1[0] == '+') num1.erase(0, 1);//these remove positive signs for addition
    if (num2[0] == '+') num2.erase(0, 1);

    size_t dot1 = num1.find('.');//find decimal poitns of num1 and num2
    size_t dot2 = num2.find('.');

    int frac1 = (dot1 == string::npos) ? 0 : num1.size() - dot1 - 1;//find number of digits after decimal
    int frac2 = (dot2 == string::npos) ? 0 : num2.size() - dot2 - 1;
    int fracMax = max(frac1, frac2);

    if (dot1 == string::npos) num1 += '.';//if no decimal, add one to the end
    if (dot2 == string::npos) num2 += '.';
    while ((int)(num1.size() - num1.find('.') - 1) < fracMax) num1 += '0';
    while ((int)(num2.size() - num2.find('.') - 1) < fracMax) num2 += '0';

    num1.erase(num1.find('.'), 1);//remove for addition
    num2.erase(num2.find('.'), 1);

    while (num1.size() < num2.size()) num1.insert(0, "0");//give some zeroes to make same saize for easy addition
    while (num2.size() < num1.size()) num2.insert(0, "0");

    string result = "";//empty string called result
    int carry = 0;//carry varibale for addition
    for (int i = num1.size() - 1; i >= 0; --i) {//move through and add numbers
        int sum = (num1[i] - '0') + (num2[i] - '0') + carry;
        carry = sum / 10;
        result.insert(result.begin(), (sum % 10) + '0');//insert sum at the beginning of result
    }
    if (carry) result.insert(result.begin(), carry + '0');//if carry is left, insert at beginning

    if (fracMax > 0)
        result.insert(result.end() - fracMax, '.');// reinsert decimal point 

    while (result.back() == '0' && result.find('.') != string::npos)//remove trailing zeroes
        result.pop_back();
    if (result.back() == '.') result.pop_back();

    return result;//return result string!
}//end program
