#pragma once

#include <type_traits>
#include <cstdint>
#include <string_view>
#include <string>
#include <variant>
#include <vector>

#include "Punctuator.hpp"

namespace ArithmeticExpression {

    template <typename T>
    concept TokenT = std::is_same_v<T, int64_t>   ||
                     std::is_same_v<T, Punctuator> ;

    using Token = std::variant<int64_t, Punctuator>;
    class Tokenizer {
    public:
        Tokenizer(std::string_view expression);

        void Tokenize();

        /**
        * @brief 現在のトークンを取得する。
        * @return const T* 現在のトークンが指定された型のトークンでない場合または、
        *                  指し示しているトークン位置が無効な場合は nullptr を返す。
        */
        template <TokenT T>
        const T* Current() const {
            if (currentTokenIndex < tokens.size()) {
                if (const auto* const p = std::get_if<T>(&tokens[currentTokenIndex])) {
                    return p;
                }
            }
            return nullptr;
        }

        /**
        * @brief 現在のトークンを返し、そのトークンを消費する
        * @return const T* 現在のトークンが指定された型のトークンでない場合または、
        *                  指し示しているトークン位置が無効な場合は nullptr を返す。
        */
        template <TokenT T>
        const T* Consume() {
            const T* const current = Current<T>();
            if (current) {
                Advance();
            }
            return current;
        }

        void Advance() {
            ++currentTokenIndex;
        }

        void printTokens() const;
    private:
        std::string        expression       ;
        std::vector<Token> tokens           ;
        size_t             currentTokenIndex;
    };

} // namespace ArithmeticExpression
