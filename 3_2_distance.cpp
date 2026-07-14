#include <iostream>

// 加法模板
template <typename T1, typename T2, typename R = double>
R add(const T1& a, const T2& b) 
{
    return (R)a + (R)b;
}

// 减法模板
template <typename T1, typename T2, typename R = double>
R subtract(const T1& a, const T2& b) 
{
    return (R)a - (R)b;
}

// 乘法模板
template <typename T1, typename T2, typename R = double>
R multiply(const T1& a, const T2& b) 
{
    return (R)a * (R)b;
}

// 除法模板
template <typename T1, typename T2, typename R = double>
R divide(const T1& a, const T2& b) 
{
    // 判断除数是否为0
    if (b == 0.0) 
    {
        std::cerr << "错误: 除数不能为零!" << std::endl;
        return 0;
    }
    return (R)a / (R)b;
}


int main() 
{
    double num1, num2;
    char order;
    const double MAX_VAL = 10000.0;

    std::cout << "请输入表达式 (输入q退出): " ;

    // 循环获取输入
    while (std::cin >> num1 >> order >> num2) {
        double result = 0.0;

        //范围检查
        if (num1 < -MAX_VAL || num1 > MAX_VAL || num2 < -MAX_VAL || num2 > MAX_VAL) {
            std::cerr << "错误: 输入的数字必须在 +-10000.0 范围内。" << std::endl;
            std::cout << "请输入表达式 (输入q退出): ";
            continue;
        }

        //运算
        if (order == '+') 
        {
            result = add(num1, num2);
        }
        else if (order == '-') 
        {
            result = subtract(num1, num2);
        }
        else if (order == '*') 
        {
            result = multiply(num1, num2);
        }
        else if (order == '/') 
        {
            result = divide(num1, num2);
            if (num2 == 0.0) 
            {
               
                std::cout << "请输入表达式 (输入q退出): ";
                continue;
            }
        }
        else {
            std::cerr << "错误: 无效的运算符 '" << order << "'。只支持 +, -, *, /" << std::endl;
            std::cout << "请输入表达式 (输入q退出): ";
            continue;
        }

        std::cout << num1 << " " << order << " " << num2 << " = " << result << std::endl;

        std::cout << "请输入表达式 (输入q退出): " ;
    }

    std::cout << "程序结束。" << std::endl;
    return 0;
}