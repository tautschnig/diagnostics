
#ifndef DIAGNOSTICS__EXECUTABLES__SOURCE__TO_STRING_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__SOURCE__TO_STRING_HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <sstream>

TESTING_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<typename T> ::std::string to_string(T const & t)
{
    ::std::ostringstream os;
    os << t;
    return os.str();
}


INTERNAL_NAMESPACE_END;
TESTING_NAMESPACE_END;

#endif
