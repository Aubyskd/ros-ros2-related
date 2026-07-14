/**
 * @file big_int.cpp
 * @brief 大整数类的实现
 *
 * 该文件实现了BigInt类的所有方法，包括构造函数、赋值运算符、算术运算符等。
 */

#include "big_int.hpp"
#include <cctype>
#include <stdexcept>
#include <algorithm>

/**
 * @brief 默认构造函数
 * 创建一个值为"0"的大整数对象。
 */
BigInt::BigInt() : value_(std::make_shared<std::string>("0")) {
}

/**
 * @brief 字符串构造函数
 * @param num_str 表示整数的字符串
 */
BigInt::BigInt(const std::string& num_str) {
    // 验证输入字符串是否有效
    if (!num_str.empty() && isValidIntegerString(num_str)) {
        value_ = std::make_shared<std::string>(num_str);
    } else {
        throw std::invalid_argument("Invalid integer string format");
    }
}

/**
 * @brief 复制构造函数实现
 * @param other 要复制的BigInt对象
 */
BigInt::BigInt(const BigInt& other) : value_(other.value_) {}

/**
 * @brief 移动构造函数实现
 * @param other 要移动的BigInt对象
 */
BigInt::BigInt(BigInt&& other) noexcept : value_(std::move(other.value_)) {}

/**
 * @brief 复制赋值运算符实现
 * @param other 要复制的BigInt对象
 * @return 返回当前对象的引用
 */
BigInt& BigInt::operator=(const BigInt& other) {
    // 避免自我赋值
    if (this != &other) {
        value_ = other.value_;
    }
    return *this;
}

/**
 * @brief 移动赋值运算符实现
 * @param other 要移动的BigInt对象
 * @return 返回当前对象的引用
 */
BigInt& BigInt::operator=(BigInt&& other) noexcept {
    if (this != &other) {
        value_ = std::move(other.value_);
    }
    return *this;
}
/**
 * @brief 加法复合赋值运算符实现
 * @param other 要相加的BigInt对象
 * @return 返回当前对象的引用
 */
BigInt& BigInt::operator+=(const BigInt& other) {
    if (!value_.unique()) {
        value_ = std::make_shared<std::string>(*value_);
    }

    const std::string& num1 = *value_;
    const std::string& num2 = *other.value_;
    std::string result;
    int carry = 0;
    int i = num1.length() - 1;
    int j = num2.length() - 1;

    while (i >= 0 || j >= 0 || carry > 0) {
        int sum = carry;
        if (i >= 0) sum += num1[i--] - '0';
        if (j >= 0) sum += num2[j--] - '0';
        
        carry = sum / 10;
        result.push_back(sum % 10 + '0');
    }

    std::reverse(result.begin(), result.end());
    *value_ = result;
    return *this;
}

/**
 * @brief 减法复合赋值运算符实现
 * @param other 要相减的BigInt对象
 * @return 返回当前对象的引用，支持链式赋值
 * @throw std::invalid_argument 如果结果为负数
 */
BigInt& BigInt::operator-=(const BigInt& other) {
    if (!value_.unique()) {
        value_ = std::make_shared<std::string>(*value_);
    }
    const std::string& num1 = *value_;
    const std::string& num2 = *other.value_;
    // 检查被减数是否小于减数
    if (num1.length() < num2.length() || 
        (num1.length() == num2.length() && num1 < num2)) {
        throw std::invalid_argument("Subtraction would result in negative number");
    }
    std::string result;
    int borrow = 0;
    int i = num1.length() - 1;
    int j = num2.length() - 1;
    // 从个位开始相减
    while (i >= 0) {
        int diff = (num1[i--] - '0') - borrow;
        if (j >= 0) diff -= (num2[j--] - '0');
        
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.push_back(diff + '0');
    }
    std::reverse(result.begin(), result.end());
    size_t start_pos = result.find_first_not_of('0');
    if (start_pos != std::string::npos) {
        result = result.substr(start_pos);
    } else {
        result = "0";
    }
    *value_ = result;
    return *this;
}

/**
 * @brief 获取数字字符串的成员函数实现
 * @return 返回大整数的字符串表示
 */
std::string BigInt::getValue() const {
    return *value_;
}

/**
 * @brief 布尔类型转换运算符实现
 * @return 如果不为零则返回true，否则返回false
 */
BigInt::operator bool() const {
    return *value_ != "0";
}

/**
 * @brief 加法运算符重载实现
 * @param lhs 左操作数
 * @param rhs 右操作数
 * @return 返回两个大整数的和
 */
BigInt operator+(const BigInt& lhs, const BigInt& rhs) {
    BigInt result = lhs; 
    result += rhs;      
    return result;      
}

/**
 * @brief 减法运算符重载实现
 * @param lhs 左操作数
 * @param rhs 右操作数
 * @return 返回两个大整数的差
 */
BigInt operator-(const BigInt& lhs, const BigInt& rhs) {
    BigInt result = lhs; 
    result -= rhs;
    return result;
}

/**
 * @brief 验证输入字符串是否为有效的整数字符串
 * @param num_str 要验证的字符串
 * @return 如果字符串是有效的则返回true，否则返回false
 */
bool BigInt::isValidIntegerString(const std::string& num_str) const {
    if (num_str.empty()) {
        return false;
    }
    for (char c : num_str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}