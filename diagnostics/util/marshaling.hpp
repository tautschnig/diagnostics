/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/marshaling.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref ::diagnostics::internal::read and @ref
 * ::diagnostics::internal::write -- is only used internally. Do not
 * use directly. This methods are used to read and write some data
 * structures platform-independently.
 *
 * @test none
 */

#ifndef DIAGNOSTICS__UTIL__MARSHALING_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__MARSHALING_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

// used in the interface by reference
#include <iostream>

// used in the interface by reference
#include <string>

// used in the interface by reference
#include <map>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

bool read(::std::istream & stream, unsigned long & target);
void write(::std::ostream & stream, unsigned long source);

bool read(::std::istream & stream, ::std::string & target);
void write(::std::ostream & stream, ::std::string const & source);

bool read(::std::istream & stream, ::std::map< ::std::string, ::std::string> & target);
void write(::std::ostream & stream, ::std::map< ::std::string, ::std::string> const & source);


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
// vim:ts=4:sw=4
