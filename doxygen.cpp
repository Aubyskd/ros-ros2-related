/**
 * @file doxygen.cpp
 * @brief 包含字符串类MyString内部函数
 */

#include <cstddef>
#include <stdexcept>
#include <string>

/**
 * @class MyString
 * @brief 表示一个字符串类
 */
class MyString {
public:

    /**
     * @brief 字符类型起别名Traits
     */
    using Traits = std::char_traits<char>;

     /**
     * @brief 默认构造函数
     */
    MyString() = default;

     /**
     * @brief 构造函数
     * @param str 字符串指针
     */
    MyString(const char* str) {
        len_ = Traits::length(str);
        str_ = new char[len_];
        Traits::copy(str_, str, len_);
    }

     /**
     * @brief 创建指定长度的字符串
     * @param len 要创建的字符串长度
     */
    explicit MyString(const std::size_t len) : len_(len) {
        str_ = new char[len_]{};
    }

     /**
     * @brief 析构函数
     */
    ~MyString() { delete[] str_; }

    /**
     * @brief 通过下标，访问修改类内字符数组
     * @param index 要访问的字符索引
     * @return 指定索引位置字符的引用
     */
    char& operator[](const std::size_t index) { return str_[index]; }

     /**
     * @brief 带边界检查的字符访问
     * @param index 要访问的字符索引
     * @return 指定索引位置字符的引用
     * @throws std::out_of_range 当索引超出字符串长度时抛出异常
     */
    char& at(const std::size_t index) {
        if (index >= len_) {
            throw std::out_of_range("try to get item out of range in MyString");
        }
        return str_[index];
    }

     /**
     * @brief 字符串转化为bool值
     * @return 如果字符串长度大于0则返回true，否则返回false
     */
    explicit operator bool() const { return len_ > 0; }

private:

     /**
     * @brief 指针指向字符串
     */
    char* str_ = nullptr;

     /**
     * @brief 字符串长度
     */
    std::size_t len_ = 0;
};

