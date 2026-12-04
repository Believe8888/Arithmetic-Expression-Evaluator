#include "ArithmeticExpression/Tokenizer.hpp"
#include "Exception.hpp"

#include <iostream>
#include <charconv>

namespace ArithmeticExpression {

    Tokenizer::Tokenizer(std::string_view expression)
        : expression(expression)
        , tokens()
        , currentTokenIndex()
    {}

    void Tokenizer::Tokenize() {
        const char* const end = expression.data() + expression.size();
        for (const char* p = expression.c_str(); p != end; ) {
            switch (*p) {
            case '+':
                tokens.emplace_back(Punctuator::Add);
                ++p;
                break;
            case '-':
                tokens.emplace_back(Punctuator::Sub);
                ++p;
                break;
            case '*':
                tokens.emplace_back(Punctuator::Mul);
                ++p;
                break;
            case '/':
                tokens.emplace_back(Punctuator::Div);
                ++p;
                break;
            case '(':
                tokens.emplace_back(Punctuator::OpeningBracket);
                ++p;
                break;
            case ')':
                tokens.emplace_back(Punctuator::ClosingBracket);
                ++p;
                break;
            case ' ':
            case '\n':
            case '\t':
            case '\r':
                ++p;
                break;
            default: // number
                if ('0' <= *p && *p <= '9') {
                    int64_t value = 0;
                    if (auto [ptr, ec] = std::from_chars(p, end, value, 10); ec == std::errc{}) {
                        tokens.emplace_back(value);
                        p = ptr;
                    }
                    else
                        THROW_EXCEPTION("Invalid integer literal");
                }
                else
                    THROW_EXCEPTION("Invalid expression");
            }
        }
        tokens.emplace_back(Punctuator::EndOfToken);
    }

    void Tokenizer::printTokens() const {
        for (const auto& t : tokens) {
            if (const auto* const p = std::get_if<Punctuator>(&t)) {
                switch (*p) {
                case Punctuator::Add:            std::cout << "Punctuator::Add"            << '\n'; break;
                case Punctuator::Sub:            std::cout << "Punctuator::Sub"            << '\n'; break;
                case Punctuator::Mul:            std::cout << "Punctuator::Mul"            << '\n'; break;
                case Punctuator::Div:            std::cout << "Punctuator::Div"            << '\n'; break;
                case Punctuator::OpeningBracket: std::cout << "Punctuator::OpeningBracket" << '\n'; break;
                case Punctuator::ClosingBracket: std::cout << "Punctuator::ClosingBracket" << '\n'; break;
                case Punctuator::EndOfToken    : std::cout << "Punctuator::EndOfToken"     << '\n'; break;
                }
            }
            else
                std::cout << std::get<int64_t>(t) << '\n';
        }
    }

} // namespace ArithmeticExpression
