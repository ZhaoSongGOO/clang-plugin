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
