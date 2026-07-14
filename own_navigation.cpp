/**
 * @file own_navigation.cpp
 * @brief 导航规划器具体实现
 * @details 实现了OwnNavigation类的所有成员函数
 */
#include "own_navigation.hpp"
#include <iostream>
#include <unordered_map>

namespace navigation {

/**
 * @brief 配置地图信息
 * @param map 二维向量表示的地图，0表示障碍物，1表示可通行，3表示受困者
 * @return 配置成功返回true，否则返回false
 */
bool OwnNavigation::configureMap(const std::vector<std::vector<int>>& map) {
    if (map.empty() || map[0].empty()) {
        std::cerr << "Error: Empty map provided" << std::endl;
        return false;
    }
    _map.height = map.size();
    _map.width = map[0].size();
    _map.map = map;
    nav_path.clear();
    std::cout << "地图配置成功：宽=" << _map.width << ", 高=" << _map.height
              << std::endl;
    // 显示地图
    displayMap();
    return true;
}

/**
 * @brief 展示当前地图信息
 */
void OwnNavigation::displayMap() const {
    for (int row = 0; row < _map.height; ++row) {
        for (int col = 0; col < _map.width; ++col) {
            std::cout << _map.map[row][col] << " ";
        }
        std::cout << std::endl;
    }
}

/**
 * @brief 检验位置是否合法
 * @param pose 待检验的位置
 * @return 位置合法返回true，否则返回false
 */
bool OwnNavigation::isValidPose(const Pose2D& pose) const {
    // 检查坐标是否在地图范围内
    int x = static_cast<int>(pose.x);
    int y = static_cast<int>(pose.y);
    if (x < 0 || x >= _map.width || y < 0 || y >= _map.height) {
        return false;
    }
    // 检查位置是否为障碍物（0表示障碍物）
    return _map.map[y][x] != 0;
}

/**
 * @brief 获取相邻位置
 * @param pose 当前位置
 * @return 相邻的有效位置
 */
std::vector<Pose2D> OwnNavigation::getNeighbors(const Pose2D& pose) const {
    std::vector<Pose2D> neighbors;
    int x = static_cast<int>(pose.x);
    int y = static_cast<int>(pose.y);
    std::vector<std::pair<int, int>> directions = {
        {-1, 0},  // 左
        {1, 0},   // 右
        {0, -1},  // 上
        {0, 1}    // 下
    };
    for (const auto& dir : directions) {
        Pose2D neighbor(x + dir.first, y + dir.second);
        if (isValidPose(neighbor)) {
            neighbors.push_back(neighbor);
        }
    }
    return neighbors;
}

/**
 * @brief 设置移动方向
 * @param from 起始位置
 * @param to 目标位置
 * @return 对应的移动方向
 */
Heading OwnNavigation::determineHeading(const Pose2D& from, const Pose2D& to)
    const {
    int dx = static_cast<int>(to.x) - static_cast<int>(from.x);
    int dy = static_cast<int>(to.y) - static_cast<int>(from.y);
    if (dx == 1) return Heading::RIGHT;
    if (dx == -1) return Heading::LEFT;
    if (dy == 1) return Heading::DOWN;
    if (dy == -1) return Heading::UP;
    return Heading::STOP;  // 默认停止
}

/**
 * @brief 使用广度优先搜索规划路径
 * @param start 起始位置
 * @param goal 目标位置
 * @return 找到路径返回true，否则返回false
 */
bool OwnNavigation::planPathBFS(const Pose2D& start, const Pose2D& goal) {
    // 检查起点和终点是否有效
    if (!isValidPose(start) || !isValidPose(goal)) {
        std::cerr << "Error: Invalid start or goal position" << std::endl;
        return false;
    }
    nav_path.clear();
    if (static_cast<int>(start.x) == static_cast<int>(goal.x) &&
        static_cast<int>(start.y) == static_cast<int>(goal.y)) {
        nav_path.push_back(start);
        return true;
    }
    // 用于记录访问过的位置
    std::vector<std::vector<bool>> visited(
        _map.height, std::vector<bool>(_map.width, false)
    );
    // 用于记录路径，key是当前位置，value是前一个位置
    std::unordered_map<int, Pose2D> parent;
    std::vector<Pose2D> search_queue;
    size_t queue_front = 0;
    // 开始BFS
    search_queue.push_back(start);
    visited[static_cast<int>(start.y)][static_cast<int>(start.x)] = true;
    bool found = false;
    while (queue_front < search_queue.size() && !found) {
        Pose2D current = search_queue[queue_front];
        queue_front++;
        // 获取相邻位置
        std::vector<Pose2D> neighbors = getNeighbors(current);
        for (const auto& neighbor : neighbors) {
            int nx = static_cast<int>(neighbor.x);
            int ny = static_cast<int>(neighbor.y);
            if (!visited[ny][nx]) {
                visited[ny][nx] = true;
                parent[ny * _map.width + nx] = current;
                if (nx == static_cast<int>(goal.x) &&
                    ny == static_cast<int>(goal.y)) {
                    found = true;
                    break;
                }
                search_queue.push_back(neighbor);
            }
        }
    }
    // 如果找到路径，重构路径
    if (found) {
        // 从终点回溯到起点
        Pose2D current(goal);
        std::vector<Pose2D> path_stack;
        while (!(current.x == start.x && current.y == start.y)) {
            path_stack.push_back(current);
            int key = static_cast<int>(current.y) * _map.width +
                      static_cast<int>(current.x);
            current = parent[key];
        }
        // 添加起点
        current.heading = Heading::STOP;
        nav_path.push_back(current);
        // 添加路径的其他点，并设置方向
        while (!path_stack.empty()) {
            Pose2D next = path_stack.back();
            path_stack.erase(path_stack.end() - 1);
            next.heading = determineHeading(nav_path.back(), next);
            nav_path.push_back(next);
        }
        return true;
    }
    std::cerr << "Error: No path found from (" << start.x << ", " << start.y
              << ") to (" << goal.x << ", " << goal.y << ")" << std::endl;
    return false;
}

/**
 * @brief 在地图上标记受困者位置
 * @param x 受困者的x坐标
 * @param y 受困者的y坐标
 * @return 标记成功返回true，否则返回false
 */
bool OwnNavigation::victimMark(int x, int y) {
    if (x < 0 || x >= _map.width || y < 0 || y >= _map.height) {
        return false;
    }
    if (_map.map[y][x] == 0) {
        return false;
    }
    // 将位置标记为受困者（值为3）
    _map.map[y][x] = 3;
    return true;
}

/**
 * @brief 前往受困者位置
 * @return 成功到达返回true，否则返回false
 */
bool OwnNavigation::move2Victim() const {
    if (!nav_path.empty()) {
        // 打印移动步骤，直接显示当前位置
        for (size_t i = 1; i < nav_path.size(); ++i) {
            const auto& pose = nav_path[i];
            std::cout << "当前位置 (" << pose.x << ", " << pose.y << ") ";
        }
        std::cout << "导航执行完毕！" << std::endl;
        // 检查终点是否为受困者位置
        int end_x = static_cast<int>(nav_path.back().x);
        int end_y = static_cast<int>(nav_path.back().y);

        if (_map.map[end_y][end_x] == 3) {
            return true;
        }
    } else {
        std::cerr << "Error: No path has been planned yet" << std::endl;
    }
    return false;
}
}  // namespace navigation