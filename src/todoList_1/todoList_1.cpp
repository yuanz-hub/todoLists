// todoList_1.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <vector>
#include <string>
#include <limits> // 用于处理输入缓冲,给 std::numeric_limits 提供支持的头文件

//考虑函数的声明；函数的返回值；函数的传参；函数的作用

// 函数声明
void printMenu();
void addTask(std::vector<std::string>& tasks);
void viewTasks(const std::vector<std::string>& tasks);
void deleteTask(std::vector<std::string>& tasks);

int main() {
    std::vector<std::string> tasks; // 存储任务的向量;vector是C++ 标准库中的动态数组容器，会自动管理内存，支持动态增删元素
    int choice = 0;

    std::cout << "=== 简易待办事项列表 ===" << std::endl;

    do {
        printMenu();
        std::cin >> choice;

        // 清除输入缓冲区，防止后续getline读取到换行符
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            addTask(tasks);
            break;
        case 2:
            viewTasks(tasks);
            break;
        case 3:
            deleteTask(tasks);
            break;
        case 4:
            std::cout << "感谢使用待办事项列表，再见！" << std::endl;
            break;
        default:
            std::cout << "无效选择，请重试。" << std::endl;
        }
    } while (choice != 4);

    return 0;
}

// 打印主菜单
void printMenu() {
    std::cout << "\n--- 主菜单 ---" << std::endl;
    std::cout << "1. 添加任务" << std::endl;
    std::cout << "2. 查看所有任务" << std::endl;
    std::cout << "3. 删除任务" << std::endl;
    std::cout << "4. 退出程序" << std::endl;
    std::cout << "请选择操作 (1-4): ";
}

// 添加新任务
void addTask(std::vector<std::string>& tasks) {//不加 &：函数会复制一份清单，改的是副本，外面的清单不变加& ：直接用原来的清单，改了之后外面也生效
    std::string task;
    std::cout << "请输入新任务: ";
    std::getline(std::cin, task);// getline是C++ 读取整行字符串的函数，专门解决 cin >> 只能读取 “空格分隔的字符串” 的问题

    if (!task.empty()) {//task.empty()：std::string 的成员函数，判断字符串是否为空（长度为 0），返回 bool 类型（空返回 true，非空返回 false）
        tasks.push_back(task); //push_back = 往列表的最后面，添加一个元素,是输入流自带的成员函数
        std::cout << "任务添加成功！" << std::endl;
    }
    else {
        std::cout << "任务内容不能为空！" << std::endl;
    }
}

// 查看所有任务
void viewTasks(const std::vector<std::string>& tasks) {
    if (tasks.empty()) {
        std::cout << "当前没有待办任务。" << std::endl;
        return;
    }

    std::cout << "\n--- 当前待办事项 ---" << std::endl;
    for (size_t i = 0; i < tasks.size(); ++i) {//size_t是无符号整数（只能≥0）,size() 是 C++ 容器（比如 vector、string）自带的函数
        std::cout << i + 1 << ". " << tasks[i] << std::endl;//因为 i 从 0 开始，所以 +1 让序号从 1、2、3... 显示（更符合习惯）
    }
    std::cout << "总计: " << tasks.size() << " 个任务" << std::endl;
}

// 删除任务
void deleteTask(std::vector<std::string>& tasks) {
    if (tasks.empty()) {
        std::cout << "当前没有可删除的任务。" << std::endl;
        return;
    }

    viewTasks(tasks); // 先显示所有任务

    int taskNumber;
    std::cout << "请输入要删除的任务编号: ";
    std::cin >> taskNumber;

    // 检查输入是否为数字且有效
    if (std::cin.fail()) {//检查输入流是否处于 “失败状态”：比如要求读 int 却输入了字符串（如 "abc"）、符号（如 "@"），会返回 true
        std::cin.clear(); // 清除错误状态;重置输入流的错误状态（如果不清除，后续所有输入操作都会直接失败）
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "请输入有效的数字！" << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 清除缓冲区

    if (taskNumber >= 1 && taskNumber <= static_cast<int>(tasks.size())) {//static_cast是静态类型转换运算符，把 size_t 类型的 size() 转为 int，和 taskNumber（int 类型）匹配，消除类型警告；
        std::string removedTask = tasks[taskNumber - 1];// 1. 先保存要删除的任务内容（用于提示用户）
        tasks.erase(tasks.begin() + taskNumber - 1);//erase() 是 vector 的删除函数，参数是迭代器（不是下标）；tasks.begin()：指向第一个元素的迭代器；erase 不认识 0、1、2、3 这种数字！它只认识 begin() + 偏移量 这种 “位置指针”
        std::cout << "任务 \"" << removedTask << "\" 已删除！" << std::endl;
    }
    else {
        std::cout << "无效的任务编号！" << std::endl;
    }
}



