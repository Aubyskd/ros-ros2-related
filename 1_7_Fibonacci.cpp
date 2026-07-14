#include <iostream>

long long fib(int n);

int main() 
{
    std::cout << "请输入你想查阅到的行数：" ;
    int n;
    std::cin >> n;

    // 验证输入范围
    if (n <= 0 || n >= 40) 
    {
        std::cout << "请输入一个小于40的正整数。" << std::endl;
        std::cout << "请输入你想查阅到的行数：";
        std::cin >> n;
    }

    // 分行输出斐波那契数列的前n项
    for (int i = 0; i < n; ++i) 
    {
        std::cout << fib(i) << std::endl;
    }

    return 0;
}

long long fib(int n) 
{
    if (n <= 0) return 0;
    if (n == 1) return 1;

    long long a = 0 ;
    long long b = 1;
    long long result = 0;
    for (int i = 2; i <= n; ++i) 
    {
        result = a + b;
        a = b;
        b = result;
    }
    return result;
}