#ifndef TODOLIST_H
#define TODOLIST_H

#include <vector>//动态数组
#include <string>
#include <fstream>//用来【保存到文件 / 从文件读取】

class TodoList {
public:
    // 构造函数
    TodoList();
    explicit TodoList(const std::string& file);//explicit作用：禁止隐式类型转换,只允许显式调用构造函数

    // 核心功能方法
    void addTask(const std::string& task);//添加任务
    void viewTasks() const;//查看任务
    bool deleteTask(int taskNumber);//删除任务
    void clearAllTasks();//清空所有任务

    // 文件操作方法
    bool saveToFile();//保存到默认文件
    bool loadFromFile();//从默认文件加载
    bool saveToFile(const std::string& customFilename);//保存到指定文件
    bool loadFromFile(const std::string& customFilename);//从指定文件加载

    // 查询方法
    int getTaskCount() const;//获取任务数量
    bool isEmpty() const;//检查是否为空
    std::string getTask(int index) const;//获取特定任务

    // 状态信息
    std::string getFilename() const;// 获取文件名
    void setFilename(const std::string& newFilename);//设置文件名

    // 工具方法
    void displayStatistics() const;//显示统计信息

private:
    // 私有辅助方法
    bool isValidIndex(int index) const;//私有方法：检查索引是否有效
    void displayTasksInternal() const;//内部显示任务

private:
    //成员变量
    std::vector<std::string> tasks;
    std::string filename;
};

#endif // TODOLIST_H

