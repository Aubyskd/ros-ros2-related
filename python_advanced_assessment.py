"""
python_advanced_assessment.py
学生作业文件
"""

# ========== 题目 1 ==========
def manage_scores(file_path: str) -> dict:
    """
    实现学生成绩管理系统。
    可自行设计交互或内部逻辑。
    """
    # TODO: 请在此处实现你的完整代码
    
    pass


# ========== 题目 2 ==========
def solve_maze(maze: list[list[int]]) -> list[tuple[int, int]]:
    """
    自动求解迷宫路径。
    """
    # TODO: 请在此处实现你的完整代码
    pass

# ========== 示例测试 ==========
if __name__ == "__main__":
    # --- 题目 1 测试 ---
    import tempfile, os
    test_file = os.path.join(tempfile.gettempdir(), "scores.txt")
    with open(test_file, "w", encoding="utf-8") as f:
        f.write("Alice,90,85,95\nBob,80,70,88\nCharlie,100,90,98\n")

    print("题目1结果：")
    print(manage_scores(test_file))

    # --- 题目 2 测试 ---
    print("\n题目2结果：")
    maze = [
        [0, 1, 0, 0, 0],
        [0, 1, 0, 1, 0],
        [0, 0, 0, 1, 0],
        [1, 1, 0, 0, 0],
        [0, 0, 0, 1, 0],
    ]
    print(solve_maze(maze))