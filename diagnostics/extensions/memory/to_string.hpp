/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#ifndef DIAGNOSTICS__EXTENSIONS__MEMORY__LIBRARY__UTIL__TO_STRING_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXTENSIONS__MEMORY__LIBRARY__UTIL__TO_STRING_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/extensions/memory/namespace.hpp>

// used in the implementation by value
#include <sstream>
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<typename T> ::std::string to_string(T const & t)
{
    ::std::ostringstream os;
    os << t;
    return os.str();
}

INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
