#include "ArithmeticExpression/Evaluator.hpp"

#include "Exception.hpp"

namespace ArithmeticExpression {

    Evaluator::Evaluator(std::string_view expression)
        : tokenizer(expression)
    {
        tokenizer.Tokenize();
        // tokenizer.printTokens();
    }

    int64_t Evaluator::Evaluate()
    {
        const int64_t result = ParseExpression();
        const auto* const p = tokenizer.Current<Punctuator>();
        if (p && *p == Punctuator::EndOfToken)
            return result;
        else
            THROW_EXCEPTION("Invalid expression");
    }

    int64_t Evaluator::ParseExpression()
    {
        int64_t lhs = ParseTerm();
        for (;;) {
            const auto* const p = tokenizer.Current<Punctuator>();
            if (!p)
                THROW_EXCEPTION("Invalid expression");

            switch (*p) {
            case Punctuator::Add:
                tokenizer.Advance();
                lhs += ParseTerm();
                break;
            case Punctuator::Sub:
                tokenizer.Advance();
                lhs -= ParseTerm();
                break;
            case Punctuator::EndOfToken:
            case Punctuator::ClosingBracket:
                return lhs;
            default:
                THROW_EXCEPTION("Program may have been tampered with.");
            }
        }
    }

    // 関数終了後のトークンの型は必ず Punctuator かつ、その Punctuator は
    // Add or Sub or ClosingBracket or EndOfToken である。
    int64_t Evaluator::ParseTerm()
    {
        int64_t term = ParseFactor();
        for (;;) {
            const auto* const p = tokenizer.Current<Punctuator>();
            if (!p)
                THROW_EXCEPTION("Invalid expression");

            switch (*p) {
            case Punctuator::Mul:
                tokenizer.Advance();
                term *= ParseFactor();
                continue;
            case Punctuator::Div: {
                tokenizer.Advance();
                const int64_t rhs = ParseFactor();
                if (rhs == 0)
                    THROW_EXCEPTION("Division by zero");
                else
                    term /= rhs;

                continue;
            }
            case Punctuator::OpeningBracket: // 暗黙の乗算用
                term *= ParseFactor();
                // 括弧の後の暗黙の乗算
                if (const auto* const v = tokenizer.Current<int64_t>()) {
                    term *= *v;
                    tokenizer.Advance();
                }
                continue;
            case Punctuator::ClosingBracket:
            case Punctuator::EndOfToken:
            case Punctuator::Add:
            case Punctuator::Sub:
                return term;
            }
        }
    }

    int64_t Evaluator::ParseFactor()
    {
        bool isNegative = false;
        for (;;) {
            const auto* const p = tokenizer.Current<Punctuator>();
            if (!p)
                break;

            if (*p == Punctuator::Add) {
                tokenizer.Advance();
            }
            else if (*p == Punctuator::Sub) {
                isNegative = !isNegative;
                tokenizer.Advance();
            }
            else if (*p == Punctuator::OpeningBracket) {
                tokenizer.Advance();
                const int64_t result   = ParseExpression();
                const auto* const punc = tokenizer.Consume<Punctuator>();
                if (punc && *punc == Punctuator::ClosingBracket) {
                    return isNegative ? -result
                                      :  result;
                }
                else
                    THROW_EXCEPTION("Invalid expression");
            }
            else
                break;
        }

        if (const auto* const v = tokenizer.Current<int64_t>()) {
            tokenizer.Advance();
            return isNegative ? -*v
                              :  *v;
        }
        else
            THROW_EXCEPTION("Invalid expression");
    }

} // namespace ArithmeticExpression
