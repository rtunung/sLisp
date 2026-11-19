#pragma once
#include "environment.hpp"

namespace slisp {

    void register_math_operators(Environment *env);

    void register_basic_io(Environment *env);

}
