
#ifndef DIAGNOSTICS__EXECUTABLES__UTIL__TO_STRING_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__UTIL__TO_STRING_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

// used in the implementation by value
#include <sstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<typename T> ::std::string to_string(T const & t)
{
    ::std::ostringstream os;
    os << t;
    return os.str();
}

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
