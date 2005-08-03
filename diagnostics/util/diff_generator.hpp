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
 * implements a diff algorithm.
 *
 * $Id$
 * 
 * @author Piotr Esden-Tempski
 *
 * @test diagnostics/util/diff_generator.t.cpp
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
class Diff_Generator 
{
public:
    Diff_Generator();
    ~Diff_Generator();
    
    void texta(::std::string const & texta);
    void textb(::std::string const & textb);
    void diff_text(::std::string & diff_text, bool const use_color) const;
    
private:
    typedef ::std::vector< ::std::string> VText_t;
    typedef ::std::vector<unsigned long int> Hash_t;
    typedef ::std::pair<unsigned int, unsigned int> Match_t;
    typedef ::std::vector<Match_t> VMatch_t;
    
    VText_t m_vtexta;
    VText_t m_vtextb;
    Hash_t m_hasha;
    Hash_t m_hashb;
    
    mutable bool m_diff_done;
    
    mutable VMatch_t m_diff_tupel;

    /* the diff algorithm itself */
    void p_do_diff() const; 
    
    /* helper functions */
    static void p_split_hash(VText_t & vtext, 
			     Hash_t & hashmap, 
			     ::std::string const & text);
    static void p_append_composed_line(::std::string & target, 
				       char prefix, 
				       ::std::string const & line, 
				       bool const use_color);
};

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
	
#endif

// vim:ts=4:sw=4
