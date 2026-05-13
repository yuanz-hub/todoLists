#设置工程名称
project(todoList_2 LANGUAGES CXX)

#添加文件树
file(
     GLOB _todoList
	 todoList_2.cpp
)
add_executable(${PROJECT_NAME} ${_todoList})