#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <algorithm>
#include <iomanip>

// 优先级枚举
enum Priority { LOW, MID, HIGH };

// 任务结构体
struct Task
{
    std::string title;       // 标题
    std::string deadline;    // 截止日期
    Priority priority;       // 优先级
    bool finished;           // 是否完成
};

// 优先级转字符串
std::string prioToString(Priority p)
{
    if (p == HIGH) return "高";
    if (p == MID) return "中";
    return "低";
}

// 字符串转优先级
Priority stringToPrio(const std::string& s)
{
    if (s == "高") return HIGH;
    if (s == "中") return MID;
    return LOW;
}

// 排序规则：高优先级在前
bool compareTask(const Task& a, const Task& b)
{
    return a.priority > b.priority;
}

// 保存任务到文件
void saveTasks(const std::vector<Task>& tasks, const std::string& filename)
{
    std::ofstream out(filename);
    if (!out.is_open())
    {
        std::cout << "文件打开失败，无法保存！\n";
        return;
    }
    for (const auto& t : tasks)
    {
        out << t.title << "|"
            << t.deadline << "|"
            << prioToString(t.priority) << "|"
            << (t.finished ? "1" : "0") << "\n";
    }
    out.close();
}

// 从文件加载任务
void loadTasks(std::vector<Task>& tasks, const std::string& filename)
{
    std::ifstream in(filename);
    if (!in.is_open())
    {
        std::cout << "未找到历史任务文件，新建任务列表\n";
        return;
    }
    tasks.clear();
    std::string line;
    while (getline(in, line))
    {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);

        Task t;
        t.title = line.substr(0, pos1);
        t.deadline = line.substr(pos1 + 1, pos2 - pos1 - 1);
        std::string prioStr = line.substr(pos2 + 1, pos3 - pos2 - 1);
        t.priority = stringToPrio(prioStr);
        t.finished = (line.substr(pos3 + 1) == "1");
        tasks.push_back(t);
    }
    in.close();
}

// 展示所有任务
void showTasks(std::vector<Task>& tasks)
{
    if (tasks.empty())
    {
        std::cout << "暂无任务\n";
        return;
    }
    // 按优先级排序
    sort(tasks.begin(), tasks.end(), compareTask);

    std::cout << "\n===== 任务列表（按优先级排序）=====\n";
    for (size_t i = 0; i < tasks.size(); ++i)
    {
        const auto& t = tasks[i];
        std::cout << "[" << i << "] "
                  << "标题：" << t.title
                  << " | 截止日期：" << t.deadline
                  << " | 优先级：" << prioToString(t.priority)
                  << " | 状态：" << (t.finished ? "已完成" : "未完成")
                  << "\n";
    }
    std::cout << "====================================\n";
    system("pause");
    system("cls");
}

// 添加任务
void addTask(std::vector<Task>& tasks)
{
    Task t;
    std::string prioStr;
    std::cin.ignore();
    std::cout << "输入任务标题：";
    getline(std::cin, t.title);
    std::cout << "输入截止日期(例：2026-12-31)：";
    getline(std::cin, t.deadline);

    while (true)
    {
        std::cout << "输入优先级(高/中/低)：";
        std::cin >> prioStr;
        if (prioStr == "高" || prioStr == "中" || prioStr == "低") break;
        std::cout << "输入错误，请重新输入！\n";
    }
    t.priority = stringToPrio(prioStr);
    t.finished = false;
    tasks.push_back(t);
    std::cout << "任务添加成功！\n";
    system("pause");
    system("cls");
}

// 标记完成
void markFinished(std::vector<Task>& tasks)
{
    showTasks(tasks);
    int idx;
    std::cout << "输入要标记完成的任务编号：";
    std::cin >> idx;
    if (idx >= 0 && idx < (int)tasks.size())
    {
        tasks[idx].finished = true;
        std::cout << "标记成功！\n";
    }
    else
    {
        std::cout << "编号无效！\n";
    }
    system("pause");
    system("cls");
}

// 删除任务
void deleteTask(std::vector<Task>& tasks)
{
    showTasks(tasks);
    int idx;
    std::cout << "输入要删除的任务编号：";
    std::cin >> idx;
    if (idx >= 0 && idx < (int)tasks.size())
    {
        tasks.erase(tasks.begin() + idx);
        std::cout << "任务已删除！\n";
    }
    else
    {
        std::cout << "编号无效！\n";
    }
    system("pause");
    system("cls");
}

int main()
{
    const std::string FILE_NAME = "C:/Users/25054/Documents/tasks.txt";
    std::vector<Task> tasks;
    loadTasks(tasks, FILE_NAME);

    int op;
    while (true)
    {
        std::cout << "\n========简易任务管理器========\n";
        std::cout << "1. 添加任务\n";
        std::cout << "2. 查看所有任务\n";
        std::cout << "3. 标记任务为已完成\n";
        std::cout << "4. 删除任务\n";
        std::cout << "0. 退出程序\n";
        std::cout << "请输入操作：";
        std::cin >> op;

        switch (op)
        {
            case 1:
                addTask(tasks);
                break;
            case 2:
                showTasks(tasks);
                break;
            case 3:
                markFinished(tasks);
                break;
            case 4:
                deleteTask(tasks);
                break;
            case 0:
                saveTasks(tasks, FILE_NAME);
                std::cout << "数据已保存，程序退出\n";
                return 0;
            default:
                std::cout << "无效选项！\n";
        }
        // 每次操作自动保存
        saveTasks(tasks, FILE_NAME);
    }
}
