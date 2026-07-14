/**
 * @file bigint.hpp
 * @brief 大整数类的接口定义
 */
#ifndef BIG_INT_HPP
#define BIG_INT_HPP
#include <string>
#include <memory>

 /**
  * @class BigInt
  * @brief 大整数类
  */
class BigInt {
public:
    /**
     * @brief 默认构造函数
     */
    BigInt();

    /**
     * @brief 字符串构造函数
     * @param num_str 表示整数的字符串
     * @throw std::invalid_argument 如果输入字符串不是有效的整数字符串
     */
    explicit BigInt(const std::string& num_str);

    /**
     * @brief 复制构造函数
     * @param other 要复制的对象
     */
    BigInt(const BigInt& other);

    /**
     * @brief 移动构造函数
     * @param other 要移动的对象
     */
    BigInt(BigInt&& other) noexcept;

    /**
     * @brief 析构函数
     */
    ~BigInt() = default;

    /**
     * @brief 复制赋值运算符
     * @param other 要复制的对象
     * @return 返回当前对象的引用
     */
    BigInt& operator=(const BigInt& other);

    /**
     * @brief 移动赋值运算符
     * @param other 要移动的对象
     * @return 返回当前对象的引用
     */
    BigInt& operator=(BigInt&& other) noexcept;

    /**
     * @brief 加法复合赋值运算符
     * @param other 要相加的对象
     * @return 返回当前对象的引用
     */
    BigInt& operator+=(const BigInt& other);

    /**
     * @brief 减法复合赋值运算符
     * @param other 要相减的对象
     * @return 返回当前对象的引用
     * @throw std::invalid_argument 如果结果为负数
     */
    BigInt& operator-=(const BigInt& other);

    /**
     * @brief 获取数字字符串的成员函数
     * @return 返回字符串表示
     */
    std::string getValue() const;

    /**
     * @brief 布尔类型转换运算符
     * @return 如果不为零则返回true，否则返回false
     */
    explicit operator bool() const;

    // 友元声明，非成员函数的运算符重载
    friend BigInt operator+(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator-(const BigInt& lhs, const BigInt& rhs);

private:
    /**
     * @brief 存储大整数的内部字符串
     */
    std::shared_ptr<std::string> value_;

    /**
     * @brief 验证输入字符串是否为有效的整数字符串
     * @param num_str 要验证的字符串
     * @return 如果是有效则返回true，否则返回false
     * @note 有效的整数字符串只包含数字字符
     */
    bool isValidIntegerString(const std::string& num_str) const;
};

/**
 * @brief 加法运算符重载
 * @param lhs 左操作数
 * @param rhs 右操作数
 * @return 返回两个大整数的和
 */
BigInt operator+(const BigInt& lhs, const BigInt& rhs);

/**
 * @brief 减法运算符重载
 * @param lhs 左操作数
 * @param rhs 右操作数
 * @return 返回两个大整数的差
 * @throw std::invalid_argument 如果结果为负数
 */
BigInt operator-(const BigInt& lhs, const BigInt& rhs);

#endif // BIG_INT_HPP