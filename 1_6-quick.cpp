//快速——排序——呼呼呼
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

void quickSort(std::vector<double>& arr, int low, int high);
int partition(std::vector<double>& arr, int low, int high);

int main() 
{
    std::cout << "叭叭啦吧吧，欢迎使用排序工具~" << std::endl;
    //获取数列长度
    int n;
    std::cout << "请输入你希望排列的数字的个数："<<std::endl;
    std::cin >> n;

    std::vector<double> numbers(n);
    //获取输入数字
    std::cout << "请输入" << n << "个-100.0~100.0之间的数（空格隔开）: " << std::endl;
    for (int i = 0; i < n; i++) 
    {
        std::cin >> numbers[i];
        // 验证输入范围
        if (numbers[i] < -100.0 || numbers[i] > 100.0) 
        {
            std::cout << "输入的数必须在-100.0~100.0之间，请重新输入第" << i + 1 << "个数: ";
            i--;
        }
    }

    // 使用快速排序
    quickSort(numbers, 0, n - 1);

    // 输出排序后的结果
    std::cout << "快速排序结果: ";
    for (int i = 0; i < n; i++) 
    {
        std::cout << std::fixed << std::setprecision(1) << numbers[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}

// 分区函数
int partition(std::vector<double>& arr, int low, int high) 
{
    double pivot = arr[high]; // 选择最后一个元素作为基准
    int i = low - 1; // 小于基准的元素的最后位置

    for (int j = low; j < high; j++) 
    {
        // 如果当前元素小于等于基准
        if (arr[j] <= pivot) 
        {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

// 递归实现
void quickSort(std::vector<double>& arr, int low, int high) 
{
    if (low < high) 
    {
        // 获取分区点
        int pa = partition(arr, low, high);

        // 递归排序分区点左右两侧的子数组
        quickSort(arr, low, pa - 1);
        quickSort(arr, pa + 1, high);
    }
}