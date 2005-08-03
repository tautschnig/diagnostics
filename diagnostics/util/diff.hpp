/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2005-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/diff.hpp
 *
 * @brief [LEVEL: alpha] @ref diagnostics::internal::diff_text
 *
 * This component contains interfaces for diffing strings. Currently,
 * there are only methods for generating a string which describes the
 * diff in a human-readable form.
 *
 * $Id$
 * 
 * @author Piotr Esden-Tempski
 *
 * @test diagnostics/util/diff.t.cpp
 */

#ifndef DIAGNOSTICS__UTIL__DIFF_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__DIFF_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

// used by reference in the interface
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief
 *
 * @todo document
 */
void diff_text(::std::string const & texta, 
	       ::std::string const & textb, 
	       ::std::string & result, 
	       bool const use_color);

/**
 * @brief
 *
 * @todo document
 */
::std::string diff_text(::std::string const & texta,
			::std::string const & textb, 
			bool const use_color);

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
	
#endif

// vim:ts=4:sw=4
