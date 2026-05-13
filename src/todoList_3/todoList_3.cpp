#include <iostream>
#include "TodoManager.h"

int main() {
    try {//try 是 C++ 的异常捕获块,意思：尝试执行大括号里的代码如果里面代码抛出错误（异常），程序不会崩溃，而是跳到下面的 catch 处理
        TodoManager manager;
        manager.run();//调用这个对象的 run() 方法，真正开始执行业务逻辑

        //TodoManager* pManager = new Manager();//用指针创建对象的写法
        //pManager->run();
        //
    }
    catch (const std::exception& e) {//e 的地址来自 throw 创建错误时系统自动分配的内存地址
        std::cerr << "程序发生异常: " << e.what() << std::endl;//C++ 专门用来打印【错误信息】的输出流,全称：console error（控制台错误）,cerr不缓冲，直接输出
        //std::exception 是C++自带的标准错误类,这个类里面自带一个函数，就叫 what(),它的作用就是：返回一段字符串，描述错误
        return 1;
    }

    return 0;
}