#设置工程名称
project(todoList_1 LANGUAGES CXX)

#添加文件树
file(
     GLOB _todoList
	 todoList_1.cpp
)
add_executable(${PROJECT_NAME} ${_todoList})