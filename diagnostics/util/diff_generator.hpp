/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2005-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/diff_generator.hpp
 *
 * @brief [LEVEL: alpha] @ref diagnostics::internal::Diff_Generator
 *
 * $Id:$
 * 
 * @author Piotr Esden-Tempski
 */

#ifndef DIAGNOSTICS__UTIL__DIFF_GENERATOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__DIFF_GENERATOR_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

// Needed for the interface
#include <vector>
#include <string>
#include <utility>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @class Diff_Generator diagnostics/util/diff_generator.hpp
 *
 * @brief
 *
 * @nosubgrouping
 *
 * @todo document
 */
class Diff_Generator {
public:
	Diff_Generator();
	~Diff_Generator();

	void texta(::std::string const & texta);
	void textb(::std::string const & textb);
	void diff_text(::std::string & diff_text, bool const use_color);
	
private:
	::std::vector< ::std::string> vtexta;
	::std::vector< ::std::string> vtextb;
	::std::vector<unsigned long int> hasha;
	::std::vector<unsigned long int> hashb;
	::std::vector< ::std::pair<unsigned int, unsigned int> > diff_tupel;
	::std::string const static ansi_red;
	::std::string const static ansi_green;
	::std::string const static ansi_reset;

	/* the diff algorithm itself */
	void do_diff();

	/* diff file genetation */
	void do_diff_text(::std::string & diff_text, bool const use_color);

	/* helper functions */
	void split(::std::vector< ::std::string> & vtext, ::std::string const & text);
	void hashmap_gen(::std::vector<unsigned long int> & hashmap, ::std::vector< ::std::string> const & text);
	void append_composed_line(::std::string & target, char prefix, ::std::string const & line, bool const use_color);
	
};

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
	
#endif

// vim:ts=4:sw=4
