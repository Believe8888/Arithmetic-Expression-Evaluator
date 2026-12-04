cmake_minimum_required(VERSION 3.20)

project(ArithmeticExpressionEvaluator
    VERSION 1.0.0
    LANGUAGES CXX
)

add_executable(ArithmeticExpressionEvaluator
    source/main.cpp
    source/ArithmeticExpression/Tokenizer.cpp
    source/ArithmeticExpression/Evaluator.cpp
)

target_include_directories(ArithmeticExpressionEvaluator
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(ArithmeticExpressionEvaluator
    PRIVATE
        cxx_std_20
)
