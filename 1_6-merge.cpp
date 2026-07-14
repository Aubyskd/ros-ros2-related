//归并排序
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

void mergeSort(std::vector<double>& arr, int left, int right);
void merge(std::vector<double>& arr, int left, int mid, int right);

int main() 
{
    std::cout << "哒哒哒欢迎使用排序 ：-）" << std::endl;
    //获取数列长度
    int n;
    std::cout << "请输入需要排序的数字个数n: ";
    std::cin >> n;

    std::vector<double> numbers(n);
    //获取输入数字
    std::cout << "请输入" << n << "个-100.0~100.0之间的数: " << std::endl;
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

    // 使用归并排序
    mergeSort(numbers, 0, n - 1);

    // 输出排序后的结果
    std::cout << "归并排序结果: ";
    for (int i = 0; i < n; i++) {
        std::cout << std::fixed << std::setprecision(1) << numbers[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}


// 归并已排序的子数组
void merge(std::vector<double>& arr, int left, int mid, int right) 
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // 创建临时数组
    std::vector<double> L(n1), R(n2);

    // 复制数据到临时数组
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // 合并临时数组
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) 
    {
        if (L[i] <= R[j]) 
        {
            arr[k] = L[i];
            i++;
        }
        else 
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // 复制L[]的剩余元素
    while (i < n1) 
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    // 复制R[]的剩余元素
    while (j < n2) 
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// 递归实现
void mergeSort(std::vector<double>& arr, int left, int right) 
{
    if (left < right) 
    {
        // 找到中点
        int mid = left + (right - left) / 2;

        // 递归排序左右两半
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        // 合并已排序的两半
        merge(arr, left, mid, right);
    }
}