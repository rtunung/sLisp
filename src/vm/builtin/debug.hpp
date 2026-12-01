#pragma once
#include "vm/runtime/environment.hpp"

namespace slisp {
    void register_builtin_debug(Environment &env, GarbageCollector &gc);
}
