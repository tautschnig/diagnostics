#ifndef DIAGNOSTICS__EXAMPLE__EXAMPLE_HPP
#define DIAGNOSTICS__EXAMPLE__EXAMPLE_HPP

#include "lib_annotations.hpp"
#include <diagnostics/util/to_string.hpp>

#define EXAMPLE_NAMESPACE example
#define EXAMPLE_NAMESPACE_BEGIN namespace EXAMPLE_NAMESPACE { void dummy_for_semicolon_do_not_use()
#define EXAMPLE_NAMESPACE_END } void dummy_for_semicolon_do_not_use()

EXAMPLE_NAMESPACE_BEGIN;
using ::diagnostics::internal::to_string;
EXAMPLE_NAMESPACE_END;

#endif
