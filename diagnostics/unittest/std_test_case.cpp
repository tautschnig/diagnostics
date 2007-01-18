/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/std_test_case.cpp
 *
 * @brief [LEVEL: beta] Implementation of @ref diagnostics::unittest::Std_Test_Case
 *
 * $Id: std_test_case.cpp,v 1.8 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/std_test_case.hpp>

#include <diagnostics/unittest/test_system_exception.hpp>
#include <diagnostics/unittest/name_separators.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Std_Test_Case::~Std_Test_Case()
{
}

Std_Test_Case::Std_Test_Case(::std::string const & name,
			     int const timeout,
			     bool const is_rerunable,
			     bool const testable_at_prod,
			     bool const testable_at_debug,
			     bool const testable_at_audit) 
    : m_name(name),
      m_timeout(timeout),
      m_is_rerunable(is_rerunable),
      m_testable_at((testable_at_prod   ? (1 << LEVEL_PROD)  : 0)
		    |(testable_at_debug ? (1 << LEVEL_DEBUG) : 0)
		    |(testable_at_audit ? (1 << LEVEL_AUDIT) : 0))
{
    if(m_timeout<0) throw Test_System_Exception("Negative timeout value");

    if(name.size()==0) throw Test_System_Exception("Empty Name");

    if(!name_adheres_convention(name))
	throw Test_System_Exception("The Test_Suit name does not comply to the conventions");
}

bool Std_Test_Case::is_testable_at(Level_t const level) const 
{ 
    if(level==LEVEL_TEST) throw Test_System_Exception("LEVEL_TEST is not a build-level");
    
    return (0 != (m_testable_at&(1<<level))); 
}

 ::std::string const & Std_Test_Case::name() const 
{ 
    return m_name; 
}

 int Std_Test_Case::timeout() const { 
     return m_timeout; 
}
    
 bool Std_Test_Case::is_rerunable() const 
{ 
    return m_is_rerunable; 
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
