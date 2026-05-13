// todoList_1.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。

#include <iostream>
#include <vector>
#include <string>
#include <limits> // 用于处理输入缓冲
#include <fstream>  // 新增：文件操作

//考虑函数的声明；函数的返回值；函数的传参；函数的作用

// 函数声明
void printMenu();
void addTask(std::vector<std::string>& tasks);
void viewTasks(const std::vector<std::string>& tasks);
void deleteTask(std::vector<std::string>& tasks);
void saveTasksToFile(const std::vector<std::string>& tasks, const std::string& filename); // 新增：保存到文件
void loadTasksFromFile(std::vector<std::string>& tasks, const std::string& filename);    // 新增：从文件加载
void showFileMenu(std::vector<std::string>& tasks); // 新增：文件操作菜单

int main() {
    std::vector<std::string> tasks;
    int choice = 0;
    const std::string filename = "todo_list.txt"; // 定义保存的文件名

    std::cout << "=== 简易待办事项列表（文件存储版） ===" << std::endl;

    // 程序启动时自动尝试加载之前的任务
    std::cout << "正在从文件加载之前的任务..." << std::endl;
    loadTasksFromFile(tasks, filename);
    if (!tasks.empty()) {
        std::cout << "成功加载 " << tasks.size() << " 个任务！" << std::endl;
    }

    do {
        printMenu();
        std::cin >> choice;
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
            showFileMenu(tasks);
            break;
        case 5:
            std::cout << "感谢使用待办事项列表，再见！" << std::endl;
            break;
        default:
            std::cout << "无效选择，请重试。" << std::endl;
        }
    } while (choice != 5);

    return 0;
}

// 打印主菜单
void printMenu() {
    std::cout << "\n--- 主菜单 ---" << std::endl;
    std::cout << "1. 添加任务" << std::endl;
    std::cout << "2. 查看所有任务" << std::endl;
    std::cout << "3. 删除任务" << std::endl;
    std::cout << "4. 文件操作" << std::endl;  // 新增：文件操作菜单
    std::cout << "5. 退出程序" << std::endl;
    std::cout << "请选择操作 (1-5): ";
}

// 新增：文件操作菜单
void showFileMenu(std::vector<std::string>& tasks) {
    const std::string filename = "todo_list.txt";
    int fileChoice = 0;

    do {
        std::cout << "\n--- 文件操作 ---" << std::endl;
        std::cout << "1. 保存任务到文件" << std::endl;
        std::cout << "2. 从文件加载任务" << std::endl;
        std::cout << "3. 查看文件内容" << std::endl;
        std::cout << "4. 返回主菜单" << std::endl;
        std::cout << "请选择操作 (1-4): ";

        std::cin >> fileChoice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (fileChoice) {
        case 1:
            saveTasksToFile(tasks, filename);
            break;
        case 2:
            loadTasksFromFile(tasks, filename);
            break;
        case 3:
        {
            std::ifstream file(filename);//C++ 标准库中的 “输入文件流” 类（i=input，f=file，stream= 流），专门用于从文件中读取数据。
            if (file.is_open()) {//is_open() 是 C++ 文件流自带的成员函数
                std::cout << "\n--- 文件内容 ---" << std::endl;
                std::string line;
                int lineNum = 1;
                while (std::getline(file, line)) {
                    std::cout << lineNum << ". " << line << std::endl;
                    lineNum++;
                }
                file.close();
            }
            else {
                std::cout << "文件不存在或无法打开！" << std::endl;
            }
        }
        break;
        case 4:
            std::cout << "返回主菜单..." << std::endl;
            break;
        default:
            std::cout << "无效选择，请重试。" << std::endl;
        }
    } while (fileChoice != 4);
}

// 添加新任务
void addTask(std::vector<std::string>& tasks) {
    std::string task;
    std::cout << "请输入新任务: ";
    std::getline(std::cin, task);// getline是C++ 读取整行字符串的函数，专门解决 cin >> 只能读取 “空格分隔的字符串” 的问题

    if (!task.empty()) {//task.empty()：vector自带的函数，判断字符串是否为空（长度为 0），返回 bool 类型（空返回 true，非空返回 false）
        tasks.push_back(task);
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
    for (size_t i = 0; i < tasks.size(); ++i) {//size_t是无符号整数（只能≥0）
        std::cout << i + 1 << ". " << tasks[i] << std::endl;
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
        tasks.erase(tasks.begin() + taskNumber - 1);//erase() 是 vector 的删除函数，参数是迭代器（不是下标）；tasks.begin()：指向第一个元素的迭代器；
        std::cout << "任务 \"" << removedTask << "\" 已删除！" << std::endl;
    }
    else {
        std::cout << "无效的任务编号！" << std::endl;
    }
}

// 新增：保存任务到文件
void saveTasksToFile(const std::vector<std::string>& tasks, const std::string& filename) {
    std::ofstream outputFile(filename); // 创建输出文件流,std::ofstream：C++ 标准库中的 “输出文件流” 类（o=output，f=file，stream= 流），专门用于向文件中写入数据。

    if (!outputFile.is_open()) {
        std::cout << "错误：无法创建或打开文件 " << filename << "！" << std::endl;
        return;
    }

    // 将每个任务写入文件，每行一个任务
    for (const auto& task : tasks) {//auto：自动推导类型（这里推导为std::string，因为tasks存的是字符串）；新式写法,for (每一个元素 : 容器/列表)

        outputFile << task << std::endl;
    }

    outputFile.close(); // 关闭文件
    std::cout << "成功保存 " << tasks.size() << " 个任务到文件: " << filename << std::endl;
}

// 新增：从文件加载任务
void loadTasksFromFile(std::vector<std::string>& tasks, const std::string& filename) {
    std::ifstream inputFile(filename); // 创建输入文件流

    if (!inputFile.is_open()) {
        std::cout << "文件 " << filename << " 不存在或无法打开，将创建新文件。" << std::endl;
        return;
    }

    tasks.clear(); // 清空当前任务列表，clear() 是 std::vector 类自带的成员函数，专门用来 “清空” 整个容器内的所有元素。
    std::string line;
    int loadedCount = 0;

    // 逐行读取文件内容,文件的一行，就是一个todo待办事项
    while (std::getline(inputFile, line)) {//getline(输入流, 字符串);
        if (!line.empty()) { // 忽略空行
            tasks.push_back(line);
            loadedCount++;
        }
    }

    inputFile.close(); // 关闭文件
    std::cout << "从文件加载了 " << loadedCount << " 个任务。" << std::endl;
}




