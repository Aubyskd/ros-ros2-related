/**
 * @file devil_simple.hpp
 * @brief Devil类的实现，用于封装Robot类并执行任务
 */
#pragma once
#ifndef DEVIL_SIMPLE_HPP
#define DEVIL_SIMPLE_HPP

#include <string>
#include <memory>
#include <unordered_map>
#include <vector>
#include "robot.hpp"

/**
 * @namespace details_
 * @brief 内部实现的命名空间
 */
namespace details_ {

/**
 * @enum ItemType
 * @brief 物品类型
 */
enum class ItemType {
    SMALL,    ///< 小物品
    BIG,      ///< 大物品
    CONTAINER ///< 容器
};

/**
 * @enum TaskType
 * @brief 任务类型
 */
enum class TaskType {
    GIVEME,   ///< 把物品拿给人
    PUTON,    ///< 把小物品放到大物品或容器上
    PUTIN,    ///< 把小物品放到容器内
    TAKEOUT,  ///< 把小物品从容器中拿出
    OPEN,     ///< 打开容器
    CLOSE     ///< 关闭容器
};

/**
 * @struct ItemInfo
 * @brief 物品信息结构
 */
struct ItemInfo {
    std::size_t id;              ///< 物品ID
    std::string name;            ///< 物品名称
    ItemType type;               ///< 物品类型
    std::size_t location;        ///< 物品位置
    std::string color;           ///< 小物品颜色
    bool is_open;                ///< 容器是否打开
    bool is_inside;              ///< 是否在容器内
    std::size_t inside_container;///< 所在容器ID
    /**
     * @brief 构造函数
     */
    ItemInfo(std::size_t item_id, const std::string& item_name, ItemType item_type)
        : id(item_id), name(item_name), type(item_type), location(0), 
          is_open(false), is_inside(false), inside_container(0) {}
};

/**
 * @struct Task
 * @brief 任务结构
 */
struct Task {
    std::size_t id;              ///< 任务ID
    TaskType type;               ///< 任务类型
    std::size_t item_x_id;       ///< 第一个物品ID
    std::size_t item_y_id;       ///< 第二个物品ID
    bool is_completed;           ///< 任务是否已完成
    /**
     * @brief 构造函数
     */
    Task(std::size_t task_id, TaskType task_type)
        : id(task_id), type(task_type), item_x_id(0), item_y_id(0), is_completed(false) {}
};
} // namespace details_

/**
 * @class Devil
 * @brief 机器人封装类，用于接收环境和任务信息，并执行任务
 */
class Devil {
public:
    /**
     * @brief 构造函数
     * @param env_str 环境信息
     */
    explicit Devil(const std::string& env_str);
    
    /**
     * @brief 析构函数
     */
    ~Devil() = default;
    
    /**
     * @brief 接收任务信息
     * @param task_str 任务信息
     */
    void readTask(const std::string& task_str);
    
    /**
     * @brief 按照顺序完成所有任务
     */
    void Complete();
    
    /**
     * @brief 完成指定编号的任务
     * @param id 任务id
     */
    void Complete(std::size_t id);

private:
    std::unique_ptr<Robot> m_robot;                    ///< Robot类指针
    std::unordered_map<std::size_t, details_::ItemInfo> m_items; ///< 所有物品的映射表
    std::vector<details_::Task> m_tasks;               ///< 任务列表
    std::size_t m_holding_item;                        ///< 当前持有的物品ID，0表示未持有
    std::size_t m_current_location;                    ///< 机器人当前位置
    std::size_t m_human_id;                            ///< 人类ID
    
    /**
     * @brief 解析环境信息
     * @param env_str 环境信息
     */
    void parseEnvironment(const std::string& env_str);
    
    /**
     * @brief 解析任务信息
     * @param task_str 任务信息
     */
    void parseTask(const std::string& task_str);
    
    /**
     * @brief 检查任务是否已完成
     * @param task 任务对象
     * @return true表示任务已完成，false表示未完成
     */
    bool isTaskCompleted(const details_::Task& task) const;
    
    /**
     * @brief 执行指定任务
     * @param task 任务对象
     */
    void executeTask(details_::Task& task);
    
    /**
     * @brief 移动到指定位置
     * @param location 目标位置
     * @return true表示移动成功，false表示移动失败
     */
    bool moveToLocation(std::size_t location);
};

#endif // DEVIL_SIMPLE_HPP