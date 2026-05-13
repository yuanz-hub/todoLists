#打印括号内文本
message(STATUS "待办事项列表")
#cmake最小版本号支持
cmake_minimum_required(VERSION 3.21 FATAL_ERROR)
#todoLists这个项目用的语言是c++
project(todoList LANGUAGES CXX)
#声明c++的版本是14
set(CMAKE_CXX_STANDARD 14)
#关闭编译器的 C++ 扩展语法支持
set(CMAKE_CXX_EXTENSIONS OFF)
#要求编译器必须支持指定的 C++ 标准
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#定义项目的根目录路径，即当前 CMakeLists.txt 所在的目录
set(todoList_ROOT ${CMAKE_CURRENT_SOURCE_DIR} CACHE PATH "todoList root")

#在 VS 的解决方案资源管理器中，项目会按逻辑分组到文件夹里，而不是平铺成一长串，让界面更整洁
if(MSVC)
    message(STATUS "set MSVC use folders")
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)
    add_compile_options(/MP) 
endif()

#创建一个名为 todoList_BUILD_LIST 的列表变量，并把三个子项目的开关变量名追加进去。
list(
    APPEND
    todoList_BUILD_LIST
    todoList_BUILD_todoList_1
    todoList_BUILD_todoList_2
    todoList_BUILD_todoList_3
)
#遍历 todoList_BUILD_LIST 里的每个元素，循环执行里面的代码。
#为每个模块在CMake的GUI上创建一个编译开关选项。
foreach(BUILD_ITEM ${todoList_BUILD_LIST})
    option(${BUILD_ITEM} "${BUILD_ITEM}" ON)
    message(STATUS "set ${BUILD_ITEM}: ${${BUILD_ITEM}}")
endforeach()

#选项为打开的将对应子目录项目加入到项目中
if(${todoList_BUILD_todoList_1})
    message(STATUS "add todoList_1 folder")
    add_subdirectory(todoList_1)
endif()

if(${todoList_BUILD_todoList_2})
    message(STATUS "add todoList_2 folder")
    add_subdirectory(todoList_2)
endif()

if(${todoList_BUILD_todoList_3})
    message(STATUS "add todoList_3 folder")
    add_subdirectory(todoList_3)
endif()
