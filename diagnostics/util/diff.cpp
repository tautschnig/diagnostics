/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/diff.cpp
 *
 * @brief [LEVEL: alpha] Implementation of @ref
 * diagnostics::internal::diff_text
 *
 * $Id$
 * 
 * @author Piotr Esden-Tempski
 */

#include <diagnostics/util/diff.hpp>

#include <diagnostics/util/diff_generator.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

void diff_text(::std::string const & texta,
	       ::std::string const & textb, 
	       ::std::string & result, 
	       bool const use_color){
    Diff_Generator dg;
    dg.texta(texta);
    dg.textb(textb);
    dg.diff_text(result, use_color);
};


::std::string diff_text(::std::string const & texta,
			::std::string const & textb, 
			bool const use_color){
    ::std::string result;
    diff_text(texta, textb, result, use_color);
    return result; // one extra copy
};

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
