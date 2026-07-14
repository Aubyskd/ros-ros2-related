#include <iostream>
class Complex
{
private:
	// 实部
	double real;
	// 虚部
	double imag;

public:
	// 构造函数
	Complex(double r = 0.0, double i = 0.0) : real(r), imag(i) {}
	// 重载输入运算符 >>
	friend std::istream& operator>>(std::istream& is, Complex& c) {
		char plus, i_char;
		is >> c.real >> plus >> c.imag >> i_char;
		// 处理虚部为负数的情况
		if (plus == '-') 
		{
			c.imag = -c.imag;
		}
		return is;
	}
	// 重载输出运算符 <<
	friend std::ostream& operator<<(std::ostream& os, const Complex& c) 
	{
		os << c.real;
		if (c.imag >= 0) 
		{
			os << "+" << c.imag << "i";
		}
		else 
		{
			os << c.imag << "i";
		}
		return os;
	}
	// 加法
	Complex operator+(const Complex& other) const
	{
		return Complex(real + other.real, imag + other.imag);
	}
	// 减法
	Complex operator-(const Complex& other) const
	{
		return Complex(real - other.real, imag - other.imag);
	}

	// 乘法：

	Complex operator*(const Complex& other) const
	{
		return Complex(real * other.real - imag * other.imag,
			real * other.imag + imag * other.real);
	}

	// 除法：
	// oh my god shuxue wo zhen d yao hen si ni le zai zhe li yizhi suancuo wo mei zhao le
	Complex operator/(const Complex& other) const
	{
		double denominator = other.real * other.real + other.imag * other.imag;
		return Complex((real * other.real + imag * other.imag) / denominator,
			(imag * other.real - real * other.imag) / denominator);
	}
	// 复数——组装——我来组成头部——我来组成屁股——
	void print() const
	{
		std::cout << real;
		if (imag >= 0)
		{
			std::cout << "+" << imag << "i";
		}
		else
		{
			std::cout << imag << "i";
		}
	}
};

int main()
{
	Complex c1;
	Complex c2;
	//获取输入
	std::cout << "请输入第1个复数: ";
	std::cin >> c1;
	std::cout << "请输入第2个复数: ";
	std::cin >> c2;

	std::cout << "\n计算结果：" << std::endl;
	std::cout << (c1 + c2) << std::endl;
	std::cout << (c1 - c2) << std::endl;
	std::cout << (c1 * c2) << std::endl;
	std::cout << (c1 / c2) << std::endl;

	return 0;
}