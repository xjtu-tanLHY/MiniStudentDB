# 编译器指定
CXX=g++
# 编译参数：C++11标准 + 开启所有警告
CXXFLAGS=-std=c++11 -Wall
# 链接库：sqlite3（必须加，否则编译失败）
LIBS=-lsqlite3

# 可执行文件名称
TARGET=studentdb
# 源文件：src目录下所有.cpp文件
SRCS=$(wildcard src/*.cpp)

# 生成可执行文件
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LIBS)

# 清理命令
clean:
	rm -f $(TARGET) *.o