#include <iostream>
#include <regex>
#include <string>
#include <iomanip>


double calculate(const std::string& expression);
int main() 
{
    while(true)
    {
        std::string expression;

        std::cout << "请输入计算式(输入q退出）：";
        std::getline(std::cin, expression);
        if (expression == "q")
        {
            std::cout << "已退出,感谢使用~" << std::endl;
            break;
        }
        else
        {
            // 移除空格
            expression.erase(std::remove_if(expression.begin(), expression.end(), ::isspace), expression.end());

            // 正则表达式匹配数字和运算符
            std::regex pattern("([+-]?\\d+\\.?\\d*)([+\\-*/])([+-]?\\d+\\.?\\d*)");
            std::smatch matches;

            if (std::regex_search(expression, matches, pattern)) 
            {
                double num1 = std::stod(matches[1]);
                std::string oder = matches[2];
                double num2 = std::stod(matches[3]);
                double result = calculate(expression);

                // 格式化输出结果
                std::cout << std::fixed << std::setprecision(1);
                std::cout << num1 << " " << oder << " " << num2 << " = " << result << std::endl;
                if (oder == "/" && num2 == 0.0) 
                {
                    std::cout << "error" << std::endl;
                }

            }
            else 
            {
                std::cout << "输入错误，请再次输入~" << std::endl;
            }
        }
    }

    return 0;
}

// 计算函数
double calculate(const std::string& expression)
{
    // 正则表达式匹配数字和运算符
    std::regex pattern("([+-]?\\d+\\.?\\d*)([+\\-*/])([+-]?\\d+\\.?\\d*)");
    std::smatch matches;

    if (std::regex_search(expression, matches, pattern)) 
    {
        // 提取输入的数字和运算符
        double num1 = std::stod(matches[1]);
        std::string oder = matches[2];
        double num2 = std::stod(matches[3]);


        // 根据运算符进行计算
        if (oder == "+") 
        {
            return num1 + num2;
        }
        else if (oder == "-") 
        {
            return num1 - num2;
        }
        else if (oder == "*") 
        {
            return num1 * num2;
        }
        else if (oder == "/") 
        {
            if (num2 == 0) 
            {
                std::cout << "错误：除数不能为零" << std::endl;
                return 0.0;
            }
            return num1 / num2;
        }
    }

    std::cout << "错误：无效的表达式格式" << std::endl;
    return 0.0;
}