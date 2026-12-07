#pragma once

#include <string>

#include "vm/vm.hpp"

using namespace slisp;

int eval_int(VM& vm, const std::string& source);

std::string eval_str(VM& vm, const std::string& source);
