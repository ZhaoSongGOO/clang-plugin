cmake_minimum_required(VERSION 3.10)
project(MyPlugin)

set(CMAKE_CXX_STANDARD 17)

find_package(LLVM REQUIRED CONFIG PATHS "/Users/bytedance/code/other/llvm-project/build/lib/cmake/llvm")
find_package(Clang REQUIRED CONFIG PATHS "/Users/bytedance/code/other/llvm-project/build/lib/cmake/clang")

include_directories(${LLVM_INCLUDE_DIRS})
include_directories(${CLANG_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})
add_definitions(${CLANG_DEFINITIONS})


if(NOT LLVM_ENABLE_RTTI)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-rtti")
endif()

add_library(plugin MODULE plugin.cc)

set(MYPLUGIN_COMPONENTS
    # Clang 组件 (使用 clang<Name> 格式)
    clangFrontend
    clangAST
    clangASTMatchers
    clangBasic
    clangTooling
    # LLVM 组件 (使用 <Name> 格式)
    LLVMCore
    LLVMSupport
)

target_link_libraries(plugin PRIVATE
    ${MYPLUGIN_COMPONENTS}
)