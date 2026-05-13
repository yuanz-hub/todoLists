#ifndef TODOMANAGER_H//这两行代码叫头文件保护（Header Guard）, 1. 判断是否已定义
#define TODOMANAGER_H//2. 没定义就定义它

#include "TodoList.h"
#include <memory>//C++ 用来管理「智能指针」的头文件，专门帮你自动释放内存、防止内存泄漏

class TodoManager {
public:
    TodoManager();//构造函数
    void run();//运行

private:
    void printMainMenu() const;//打印主菜单
    void printFileMenu() const;//打印文件菜单
    void handleMainMenu();//主菜单功能
    void handleFileMenu();//文件菜单功能
    void handleAddTask();//处理添加任务
    void handleDeleteTask();//处理删除任务
    void handleSaveToFile();//处理修改文件
    void handleLoadFromFile();//处理从文件加载任务
    void handleViewFileContent() const;//处理查看文件内容

private:
    std::unique_ptr<TodoList> todoList;//创建一个智能指针，它专门用来管理 TodoList 这个类，自动释放内存，不用写 delete，这个类放在堆区
};

#endif // TODOMANAGER_H

