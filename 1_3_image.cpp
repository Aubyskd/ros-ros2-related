#include <iostream>
#include <vector>

using namespace std;

int main() {
    // 使用矩阵表示一个8x8的笑脸图案
    // 1表示黑色方块，0表示白色方块
    vector<vector<int>> pattern = {
        {0, 1, 1, 1, 1, 1, 1, 0},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 1, 1, 0, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 1, 1, 0, 1, 1},
        {1, 1, 1, 0, 0, 1, 1, 1},
        {0, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 1, 1, 1, 1, 0, 0}
    };

    cout << "输出一个8x8的笑脸图案：" << endl;
    cout << "========================" << endl;

    // 遍历矩阵并输出图案
    for (int i = 0; i < pattern.size(); i++) {
        for (int j = 0; j < pattern[i].size(); j++) {
            if (pattern[i][j] == 1) {
                cout << "\u2588\u2588";  // 输出实心baise方块
            }
            else {
                cout << "  ";            // 输出两个空格作为heise方块
            }
        }
        cout << endl;  // 每行结束后换行
    }

    cout << "\n========================" << endl;
    cout << "图案说明：" << endl;
    cout << "黑色方块 = 笑脸" << endl;
    cout << "白色方块 = 背景，眼睛、嘴巴" << endl;

    return 0;
}