#pragma once

#include "vm/runtime/environment.hpp"

namespace slisp {

    void register_basic_io(Environment &env, GarbageCollector& gc);

}
