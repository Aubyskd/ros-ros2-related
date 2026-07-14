/**
 * @file devil_simple.cpp
 * @brief Devil类，提供机器人任务执行功能
 */
#include "devil_simple.hpp"
#include <sstream>
#include <regex>
#include <iostream>

/**
 * @brief 构造函数，
 * @param env_str 环境描述
 */
Devil::Devil(const std::string& env_str) 
    : m_robot(std::make_unique<Robot>(env_str)),  
      m_holding_item(0),  
      m_current_location(0),  
    parseEnvironment(env_str);  // 解析环境信息
}
/**
 * @brief 读取并解析任务信息
 * @param task_str 任务描述
 */
void Devil::readTask(const std::string& task_str) {
    parseTask(task_str);  // 解析任务信息
}

/**
 * @brief 执行任务
 */
void Devil::Complete() {
    for (auto& task : m_tasks) {  // 遍历所有任务
        std::cout << "<<<<<<<< Start Complete Task " << task.id << " >>>>>>>>" << std::endl;  
        
        if (isTaskCompleted(task)) {  // 检查任务是否已完成
            std::cout << "<<<<<<<< Task " << task.id << " has completed before. >>>>>>>>" << std::endl; 
        } else {  // 任务未完成
            executeTask(task);  // 执行任务
            task.is_completed = true;  // 标记任务为已完成
        }
        std::cout << "<<<<<<<< End Complete Task " << task.id << " >>>>>>>>" << std::endl;  
    }
}
/**
 * @brief 执行指定ID的任务
 * @param id 要执行的任务ID
 */
void Devil::Complete(std::size_t id) {
    for (auto& task : m_tasks) {  // 遍历所有任务
        if (task.id == id) {  // 找到指定ID的任务
            std::cout << "<<<<<<<< Start Complete Task " << task.id << " >>>>>>>>" << std::endl;  
            
            if (isTaskCompleted(task)) {  // 检查任务是否已完成
                std::cout << "<<<<<<<< Task " << task.id << " has completed before. >>>>>>>>" << std::endl;  
            } else {  // 任务未完成
                executeTask(task);  // 执行任务
                task.is_completed = true;  // 标记任务为已完成
            }
            std::cout << "<<<<<<<< End Complete Task " << task.id << " >>>>>>>>" << std::endl;  
            return;
        }
    }
}
/**
 * @brief 解析环境信息，提取物品信息
 * @param env_str 环境描述
 */
void Devil::parseEnvironment(const std::string& env_str) {
    std::istringstream stream(env_str); 
    std::string line;  // 存储每行内容
    
    while (std::getline(stream, line)) {  // 逐行读取
        std::regex sort_regex(R"(\(sort (\d+) ([^)]+)\))");  // 物品排序和名称
        std::regex type_regex(R"(\(type ([^)]+)\))");  // 物品类型
        std::regex color_regex(R"(\(color ([^)]+)\))");  // 物品颜色
        std::regex at_regex(R"(\(at (\d+)\))");  // 物品位置
        std::regex inside_regex(R"(\(inside (\d+)\))");  // 物品所在容器
        std::regex open_regex(R"(\(open\))");  // 容器是否打开
        
        std::smatch match;  // 用于存储结果
        std::size_t id = 0;  // 物品ID
        std::string name;  // 物品名称
        std::string type_str;  // 物品类型
        
        if (std::regex_search(line, match, sort_regex)) {  // 提取物品ID和名称
            id = std::stoul(match[1]);  // 获取物品ID
            name = match[2];  // 获取物品名称
        }
        if (std::regex_search(line, match, type_regex)) {  // 提取物品类型
            type_str = match[1];  // 获取物品类型
        }
        details_::ItemType item_type = details_::ItemType::SMALL;  // 默认物品类型为小物品
        if (type_str == "big") item_type = details_::ItemType::BIG;  // 大物品类型
        else if (type_str == "container") item_type = details_::ItemType::CONTAINER;  // 容器类型
        
        details_::ItemInfo item(id, name, item_type);  // 创建物品信息对象
        if (std::regex_search(line, match, at_regex)) {  // 提取物品位置
            item.location = std::stoul(match[1]);  // 设置物品位置
        }
        if (item_type == details_::ItemType::SMALL) {  // 如果是小物品
            if (std::regex_search(line, match, color_regex)) {  // 提取颜色信息
                item.color = match[1];  // 设置物品颜色
            }
            if (std::regex_search(line, match, inside_regex)) {  // 提取容器信息
                item.is_inside = true;  // 设置物品在容器内
                item.inside_container = std::stoul(match[1]);  // 设置所在容器ID
            }
        } 
        if (item_type == details_::ItemType::CONTAINER) {  // 如果是容器
            item.is_open = std::regex_search(line, open_regex);  // 设置容器打开状态
        }
        if (name == "human") {  // 如果是人类
            m_human_id = id;  // 记录人类ID
        }
        m_items[id] = item;  // 存储物品信息
    }
}
/**
 * @brief 解析任务信息字符串，提取任务详情
 * @param task_str 任务描述字符串
 */
void Devil::parseTask(const std::string& task_str) {
    std::istringstream stream(task_str);  // 将字符串转换为输入流
    std::string line;  // 存储每行内容
    while (std::getline(stream, line)) {  // 逐行读取
        std::regex task_id_regex(R"(\(task (\d+)\))");  // 任务ID
        std::regex task_type_regex(R"(\((giveme|puton|putin|takeout|open|close)\s*(X\s*Y|X)?\))");  // 任务类型
        std::regex item_x_regex(R"(\(item X ([^)]+)\))");  // X物品名称
        std::regex color_x_regex(R"(\(color X ([^)]+)\))");  // X物品颜色
        std::regex item_y_regex(R"(\(item Y ([^)]+)\))");  // Y物品名称
        
        std::smatch match;  // 存储结果
        std::size_t task_id = 0;  // 任务ID
        details_::TaskType task_type = details_::TaskType::GIVEME;  // 默认任务类型为giveme
        bool found_type = false;  // 是否找到任务类型
        
        if (std::regex_search(line, match, task_id_regex)) {  // 提取任务ID
            task_id = std::stoul(match[1]);  // 获取任务ID
        }
        if (std::regex_search(line, match, task_type_regex)) {  // 提取任务类型
            std::string type_str = match[1];  // 获取任务类型字符串
            if (type_str == "giveme") task_type = details_::TaskType::GIVEME;  
            else if (type_str == "puton") task_type = details_::TaskType::PUTON;
            else if (type_str == "putin") task_type = details_::TaskType::PUTIN; 
            else if (type_str == "takeout") task_type = details_::TaskType::TAKEOUT; 
            else if (type_str == "open") task_type = details_::TaskType::OPEN; 
            else if (type_str == "close") task_type = details_::TaskType::CLOSE;
            found_type = true;  // 标记已找到任务类型
        }
        
        if (!found_type) continue;  // 如果未找到任务类型，跳过当前行
        
        details_::Task task(task_id, task_type);  // 创建任务对象
        std::string item_x_name, item_x_color, item_y_name; 
        if (std::regex_search(line, match, item_x_regex)) {  
            item_x_name = match[1];  // 获取X物品名称
        }
        if (std::regex_search(line, match, color_x_regex)) { 
            item_x_color = match[1];  // 获取X物品颜色
        }
        if (std::regex_search(line, match, item_y_regex)) { 
            item_y_name = match[1];  // 获取Y物品名称
        }
        // 查找物品ID
        for (const auto& [id, item] : m_items) {  // 遍历所有物品
            if (task_type == details_::TaskType::OPEN || task_type == details_::TaskType::CLOSE) { 
                if (item.name == item_x_name && item.type == details_::ItemType::CONTAINER) {  // 查找对应容器
                    task.item_y_id = id;  // 设置任务的Y物品ID
                    break; 
                }
            } else {  // 其他任务
                if (item.name == item_x_name && item.type == details_::ItemType::SMALL && 
                    item.color == item_x_color) {  // 查找X物品（小物品）
                    task.item_x_id = id;  // 设置任务的X物品ID
                }
                if (!item_y_name.empty() && item.name == item_y_name && 
                    (item.type == details_::ItemType::BIG || item.type == details_::ItemType::CONTAINER)) {  // 查找Y物品（大物品或容器）
                    task.item_y_id = id;  // 设置任务的Y物品ID
                }
            }
        }
        m_tasks.push_back(task);  // 将任务添加到任务列表
    }
}
/**
 * @brief 检查任务是否已完成
 * @param task 要检查的任务对象
 * @return 任务是否已完成
 */
bool Devil::isTaskCompleted(const details_::Task& task) const {
    auto it_x = m_items.find(task.item_x_id);  
    auto it_y = m_items.find(task.item_y_id); 
    auto it_human = m_items.find(m_human_id);  
    
    switch (task.type) {  // 根据任务类型检查完成条件
        case details_::TaskType::GIVEME:  // giveme任务：物品在人类位置且未被持有
            if (it_x != m_items.end() && it_human != m_items.end()) {  // 确保物品和人类存在
                return it_x->second.location == it_human->second.location && 
                       m_holding_item != task.item_x_id;  // 检查位置和持有状态
            }
            break;

        case details_::TaskType::PUTON:  // puton任务：X物品在Y物品位置且不在容器内
            if (it_x != m_items.end() && it_y != m_items.end()) {  // 确保两个物品都存在
                return it_x->second.location == it_y->second.location && 
                       !it_x->second.is_inside;  // 检查位置和容器状态
            }
            break;
            
        case details_::TaskType::PUTIN:  // putin任务：X物品在Y容器内
            if (it_x != m_items.end() && it_y != m_items.end() && 
                it_y->second.type == details_::ItemType::CONTAINER) {  // 确保物品和容器存在
                return it_x->second.is_inside && it_x->second.inside_container == task.item_y_id;  // 检查容器内状态
            }
            break;
            
        case details_::TaskType::TAKEOUT:  // takeout任务：X物品不在Y容器内
            if (it_x != m_items.end() && it_y != m_items.end() && 
                it_y->second.type == details_::ItemType::CONTAINER) {  // 确保物品和容器存在
                return !it_x->second.is_inside || it_x->second.inside_container != task.item_y_id;  // 检查容器内状态
            }
            break;
            
        case details_::TaskType::OPEN:  // open任务：容器已打开
            if (it_y != m_items.end() && it_y->second.type == details_::ItemType::CONTAINER) {  // 确保容器存在
                return it_y->second.is_open;  // 检查打开状态
            }
            break;
            
        case details_::TaskType::CLOSE:  // close任务：容器已关闭
            if (it_y != m_items.end() && it_y->second.type == details_::ItemType::CONTAINER) {  // 确保容器存在
                return !it_y->second.is_open;  // 检查关闭状态
            }
            break;
    }
    return false;
}
/**
 * @brief 执行具体任务
 * @param task 要执行的任务对象
 */
void Devil::executeTask(details_::Task& task) {
    auto& item_x = m_items[task.item_x_id];  // 获取X物品引用
    auto& item_y = m_items[task.item_y_id];  // 获取Y物品引用
    switch (task.type) {  // 根据任务类型执行不同操作
        case details_::TaskType::GIVEME: {  // giveme任务：将物品交给人类
            if (m_holding_item != task.item_x_id) {  // 如果没有持有目标物品
                if (item_x.is_inside) {  // 如果物品在容器内
                    // 从容器中取出
                    auto& container = m_items[item_x.inside_container];  // 获取容器引用
                    moveToLocation(container.location);  // 移动到容器位置
                    if (!container.is_open) {  // 如果容器未打开
                        m_robot->open(container.id);  // 打开容器
                        container.is_open = true;  // 更新容器状态
                    }
                    m_robot->takeOut(task.item_x_id, container.id);  // 从容器中取出物品
                    item_x.is_inside = false;  // 更新物品状态
                    item_x.inside_container = 0;  // 清空容器ID
                    item_x.location = container.location;  // 更新物品位置
                    m_holding_item = task.item_x_id;  // 更新持有状态
                } else {  // 物品不在容器内
                    moveToLocation(item_x.location);  // 移动到物品位置
                    m_robot->pickUp(task.item_x_id);  // 拿起物品
                    m_holding_item = task.item_x_id;  // 更新持有状态
                }
            }
            // 移动到人类位置并放下
            auto& human = m_items[m_human_id];  // 获取人类引用
            moveToLocation(human.location);  // 移动到人类位置
            m_robot->putDown(task.item_x_id);  // 放下物品
            item_x.location = human.location;  // 更新物品位置
            m_holding_item = 0;  // 清空持有状态
            break;
        }
        case details_::TaskType::PUTON: {  // puton任务：将X物品放在Y物品上
            if (m_holding_item != task.item_x_id) { 
                if (item_x.is_inside) { 
                    auto& container = m_items[item_x.inside_container]; 
                    moveToLocation(container.location); 
                    if (!container.is_open) { 
                        m_robot->open(container.id); 
                        container.is_open = true; 
                    }
                    m_robot->takeOut(task.item_x_id, container.id);  
                    item_x.is_inside = false;  
                    item_x.inside_container = 0; 
                    item_x.location = container.location;  
                    m_holding_item = task.item_x_id;  
                } else {  
                    moveToLocation(item_x.location);  
                    m_robot->pickUp(task.item_x_id); 
                    m_holding_item = task.item_x_id; 
                }
            }
            // 移动到目标位置并放下
            moveToLocation(item_y.location);  // 移动到Y物品位置
            m_robot->putDown(task.item_x_id);  // 放下物品
            item_x.location = item_y.location;  // 更新物品位置
            m_holding_item = 0;  // 清空持有状态
            break;
        }
        
        case details_::TaskType::PUTIN: {  // putin任务：将X物品放入Y容器
            if (m_holding_item != task.item_x_id) {  
                if (item_x.is_inside) { 
                    if (item_x.inside_container != task.item_y_id) {  
                        auto& current_container = m_items[item_x.inside_container];  
                        moveToLocation(current_container.location); 
                        if (!current_container.is_open) { 
                            m_robot->open(current_container.id);  
                            current_container.is_open = true; 
                        }
                        m_robot->takeOut(task.item_x_id, current_container.id);  
                        item_x.is_inside = false;  
                        item_x.inside_container = 0;  
                        item_x.location = current_container.location; 
                        m_holding_item = task.item_x_id;  
                    }
                } else {  
                    moveToLocation(item_x.location);  
                    m_robot->pickUp(task.item_x_id); 
                    m_holding_item = task.item_x_id; 
                }
            }
            moveToLocation(item_y.location);  // 移动到目标容器位置
            if (!item_y.is_open) {  // 如果容器未打开
                m_robot->open(task.item_y_id);  // 打开容器
                item_y.is_open = true;  // 更新容器状态
            }
            m_robot->putIn(task.item_x_id, task.item_y_id);  // 将物品放入容器
            item_x.is_inside = true;  // 更新物品状态
            item_x.inside_container = task.item_y_id;  // 设置容器ID
            m_holding_item = 0;  // 清空持有状态
            break;
        }

        case details_::TaskType::TAKEOUT: {  // takeout任务：从Y容器中取出X物品
            moveToLocation(item_y.location);  
            if (!item_y.is_open) { 
                m_robot->open(task.item_y_id); 
                item_y.is_open = true; 
            }

            m_robot->takeOut(task.item_x_id, task.item_y_id);  // 从容器中取出物品
            item_x.is_inside = false;  // 更新物品状态
            item_x.inside_container = 0;  // 清空容器ID
            item_x.location = item_y.location;  // 更新物品位置
            m_holding_item = task.item_x_id;  // 更新持有状态
            m_robot->putDown(task.item_x_id);  // 放下物品
            m_holding_item = 0;  // 清空持有状态
            break;
        }
        
        case details_::TaskType::OPEN:  // open任务：打开容器
            moveToLocation(item_y.location);  
            m_robot->open(task.item_y_id);  
            item_y.is_open = true; 
            break;
            
        case details_::TaskType::CLOSE:  // close任务：关闭容器
            moveToLocation(item_y.location);  
            m_robot->close(task.item_y_id);  // 关闭容器
            item_y.is_open = false; 
            break;
    }
}

/**
 * @brief 移动机器人到指定位置
 * @param location 目标位置
 * @return 移动是否成功
 */
bool Devil::moveToLocation(std::size_t location) {
    if (m_current_location != location) {  // 如果不在目标位置
        bool success = m_robot->move(location);  // 执行移动操作
        if (success) {  
            m_current_location = location;  // 更新当前位置
        }
        return success;  
    }
    return true;  // 已经在目标位置
}