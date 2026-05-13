#设置工程名称
project(todoList_3 LANGUAGES CXX)

#添加文件树
file(
     GLOB _todoList
	 todoList_3.cpp
     TodoList.cpp
     TodoManager.cpp
     TodoList.h
     TodoManager.h
)
add_executable(${PROJECT_NAME} ${_todoList})