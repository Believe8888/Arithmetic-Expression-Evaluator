#pragma once

#include <stdexcept>
#include <string>

#define THROW_EXCEPTION(message) \
    throw std::runtime_error(std::string("In ") + __func__ + ": " + (message))