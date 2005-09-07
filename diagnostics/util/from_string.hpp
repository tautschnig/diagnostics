/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/from_string.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref ::diagnostics::internal::from_string -- is
 * only used internally. Do not use directly.
 *
 * @test none
 */

#ifndef DIAGNOSTICS__UTIL__FROM_STRING_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__FROM_STRING_HPP__INCLUDE_GUARD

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
// vim:ts=4:sw=4
