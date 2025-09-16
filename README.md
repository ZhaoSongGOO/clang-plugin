# 如何构建自己的 clang 插件

## 安装 LLVM

### 直接命令行安装

```bash
brew install llvm
```

### 源码构建

```bash
git clone https://github.com/llvm/llvm-project.git
cd llvm-project
mkdir build
cmake -G "Unix Makefiles" -DLLVM_ENABLE_PROJECTS="clang;clang-tools-extra;" -DCMAKE_BUILD_TYPE=Release ../llvm
make
```

## 编写插件

```cpp
#include "clang/Frontend/FrontendPluginRegistry.h"
#include "clang/AST/AST.h"
#include "clang/AST/ASTConsumer.h"
#include "clang/Frontend/CompilerInstance.h"

using namespace clang;

// 1. 定义 ASTConsumer，这是处理 AST 的核心类
class MyASTConsumer : public ASTConsumer {
public:
    // 这个函数会在整个翻译单元（比如一个 .cpp 文件）的 AST 构建完成后被调用
    void HandleTranslationUnit(ASTContext &Context) override {
        // 在这里，我们可以访问整个文件的 AST
        // 比如，打印 "Hello, AST!"
        llvm::outs() << "Hello, AST! We are processing a file.\n";
    }
};

// 2. 定义 PluginASTAction，这是插件的入口点
class MyPluginAction : public PluginASTAction {
public:
    // 这个函数负责创建我们的 ASTConsumer
    std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance &CI, llvm::StringRef InFile) override {
        return std::make_unique<MyASTConsumer>();
    }

    // 解析插件的命令行参数，我们暂时不需要
    bool ParseArgs(const CompilerInstance &CI, const std::vector<std::string> &args) override {
        return true;
    }
};

// 3. 注册插件
// 第一个参数 "MyPlugin" 是你在命令行中调用插件时使用的名字
// 第二个参数是插件的描述
static FrontendPluginRegistry::Add<MyPluginAction> X("MyPlugin", "My awesome Clang plugin");

```

```txt
cmake_minimum_required(VERSION 3.10)
project(MyPlugin)

set(CMAKE_CXX_STANDARD 17)

find_package(LLVM REQUIRED CONFIG PATHS "path/of/your/llvm-project/build/lib/cmake/llvm")
find_package(Clang REQUIRED CONFIG PATHS "path/of/your/llvm-project/build/lib/cmake/clang")

include_directories(${LLVM_INCLUDE_DIRS})
include_directories(${CLANG_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})
add_definitions(${CLANG_DEFINITIONS})


if(NOT LLVM_ENABLE_RTTI)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-rtti")
endif()

add_library(plugin MODULE plugin.cc)

set(MYPLUGIN_COMPONENTS
    clangFrontend
    clangAST
    clangASTMatchers
    clangBasic
    clangTooling

    LLVMCore
    LLVMSupport
)

target_link_libraries(plugin PRIVATE
    ${MYPLUGIN_COMPONENTS}
)
```


## 编译插件

```bash
mkdir build
cd build
cmake ..
make
```

## 使用插件

```bash
path/of/your/llvm-project/build/bin/clang++ -Xclang -load -Xclang ./build/libplugin.so -Xclang -add-plugin -Xclang MyPlugin test.cc --sysroot=$(xcrun --show-sdk-path)
```



