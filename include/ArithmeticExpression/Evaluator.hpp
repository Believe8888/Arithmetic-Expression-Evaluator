#pragma once

#include <string_view>
#include <stdint.h>

#include "Tokenizer.hpp"

namespace ArithmeticExpression {

    class Evaluator {
    public:
        Evaluator(std::string_view expression);

        int64_t Evaluate();
    private:
        int64_t ParseExpression();
        int64_t ParseTerm();
        int64_t ParseFactor();
    private:
        Tokenizer tokenizer;
    };

} // namespace ArithmeticExpression
