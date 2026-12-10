#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <cmath>

class Solution
{
public:
    int calc(const char op, int num1, int num2)
    {
        switch (op)
        {
        case '+':
            return num2 + num1;
            break;
        case '-':
            return num2 - num1;
            break;
        case '*':
            return num2 * num1;
            break;
        case '/':
            return num2 / num1;
            break;
        case '^':
            return std::pow(num1, num2);
            break;
        case '%':
            return num2 % num1;
            break;
        default:
            throw std::invalid_argument("The givern operator isnt an option!");
            break;
        }
    }    

    int priority(const char op)
    {
        
        if (op == '+' || op == '-') return 1;
        else if (op == '*' || op == '/') return 2;
        else if (op == '%' || op == '^') return 3;
        else return 0;
    }

    int calculate(std::string& str)
    {

    };
};

int main()
{
    std::string str = "n(10 a 20) d 15 a (20 D 10 D 5)";
    std::string n = "1 - 50 l";
    std::string a = "2 + 20 l";
    std::string d = "2 / 30 l";
    std::string D = "2 / 32 r";



    return 0;
}