#ifndef DIAGNOSTICS__LIBRARY__UTIL__FROM_STRING_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LIBRARY__UTIL__FROM_STRING_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

// used in the implementation by value
#include <sstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<typename T> T from_string(::std::string const & s)
{
    T t;
    ::std::istringstream is(s);
    is >> t;
    return t;
}

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
