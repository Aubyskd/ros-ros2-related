/**
 * @file main.cpp
 * @brief 导航系统主程序
 */
#include "own_navigation.hpp"
#include <iostream>
#include <vector>

/**
 * @brief 主函数
 * @return 程序执行状态
 */
int main() {
    // 创建一个测试地图
    // 0: 障碍物, 1: 可通行, 3: 受困者
    std::vector<std::vector<int>> test_map = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1},
        {1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    // 创建导航规划器实例
    navigation::OwnNavigation navigator;

    // 配置地图
    if (!navigator.configureMap(test_map)) {
        std::cerr << "Failed to configure map!" << std::endl;
        return 1;
    }

    std::cout << "环境地图生成成功！" << std::endl;

    // 使用victimMark函数设置受困者位置为(8,8)
    if (navigator.victimMark(8, 8)) {
        std::cout << "被困者位置标记成功 (8, 8)" << std::endl;

        // 显示地图
        navigator.displayMap();

        std::cout << "被困者位置设置成功！" << std::endl;

        // 设置起点(0,0)和终点(受困者的位置)
        navigation::Pose2D start(0, 0);
        navigation::Pose2D goal(8, 8);  // 受困者在(8,8)

        // 使用BFS规划路径
        if (navigator.planPathBFS(start, goal)) {
            std::cout << "规划成功！" << std::endl;

            // 前往受困者
            std::cout << "执行导航命令 ";
            navigator.move2Victim();
        } else {
            std::cerr << "Path planning failed!" << std::endl;
        }
    }

    return 0;
}