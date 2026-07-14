/**
 * @file own_navigation.hpp
 * @brief 导航规划器具体实现
 */
#ifndef OWN_NAVIGATION_HPP
#define OWN_NAVIGATION_HPP

#include "navigation_planner.hpp"
#include <vector>

namespace navigation {

/**
 * @class OwnNavigation
 * @brief 实现导航规划功能
 * @details 继承自NavigationPlanner抽象基类，实现了基于BFS的路径规划
 */
class OwnNavigation : public NavigationPlanner {
public:
    /**
     * @brief 构造函数
     */
    OwnNavigation() = default;

    /**
     * @brief 析构函数
     */
    ~OwnNavigation() override = default;

    /**
     * @brief 配置地图信息
     * @param map 二维向量表示的地图，0表示障碍物，1表示可通行，3表示受困者
     * @return 成功返回true，否则返回false
     */
    bool configureMap(const std::vector<std::vector<int>>& map) override;

    /**
     * @brief 展示当前地图信息
     */
    void displayMap() const override;

    /**
     * @brief 深度优先搜索规划路径
     * @param start 起始位置
     * @param goal 目标位置
     * @return 找到路径返回true，否则返回false
     */
    bool planPathDFS(const Pose2D& start, const Pose2D& goal) override;

    /**
     * @brief 广度优先搜索规划路径
     * @param start 起始位置
     * @param goal 目标位置
     * @return 找到路径返回true，否则返回false
     */
    bool planPathBFS(const Pose2D& start, const Pose2D& goal) override;

    /**
     * @brief 检验位置是否合法
     * @param pose 待检验的位置
     * @return 位置合法返回true，否则返回false
     */
    bool isValidPose(const Pose2D& pose) const override;

    /**
     * @brief 前往受困者位置
     * @return 成功返回true，否则返回false
     */
    bool move2Victim() const override;

    /**
     * @brief 在地图上标记受困者位置
     * @param x 受困者的x坐标
     * @param y 受困者的y坐标
     * @return 标记成功返回true，否则返回false
     */
    bool victimMark(int x, int y);

private:
    /**
     * @brief 获取相邻位置
     * @param pose 当前位置
     * @return 相邻的有效位置列表
     */
    std::vector<Pose2D> getNeighbors(const Pose2D& pose) const;

    /**
     * @brief 设置移动方向
     * @param from 起始位置
     * @param to 目标位置
     * @return 对应的移动方向
     */
    Heading determineHeading(const Pose2D& from, const Pose2D& to) const;
};

}  // namespace navigation

#endif  // OWN_NAVIGATION_HPP