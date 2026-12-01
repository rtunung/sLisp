#pragma once

#include "vm/runtime/environment.hpp"

namespace slisp {

    void register_builtin_base(Environment &env, GarbageCollector &gc);

}