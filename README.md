# Arithmetic Expression Evaluator

## Supported arithmetic
```
Unary : -
Binary: +, -, *, /
Implicit multiplication:
  a(b + c)
  (a + b)(c + d) ...
```

## Usage
```cpp
#include <iostream>
#include <exception>

#include "ArithmeticExpression/Evaluator.hpp"

int main()
{
    try {
        const int64_t result = ArithmeticExpression::Evaluator("-2(3 + 4) + (10 - 6)(2 + 3) / 2 - -(8 / 2)").Evaluate();
        std::cout << result << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "An exception occurred: " << e.what() << '\n';
    }

    return 0;
}

// Output: 0
```
