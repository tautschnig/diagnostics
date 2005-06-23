/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/interactive_test_backend.cpp
 *
 * @brief [LEVEL: init] Implementation of @ref
 * diagnostics::unittest::Interactive_Test_Backend interface
 *
 * $Id: interactive_test_backend.cpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/interactive_test_backend.hpp>

#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/test_interface.hpp>

#include <diagnostics/unittest/test_system/file_test_data_source.hpp>
#include <diagnostics/unittest/test_system/interactive_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <diagnostics/unittest/test_system/run_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_run_result.hpp>

#include <diagnostics/unittest/name_separators.hpp>

#include <string>
#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


class Interactive_Test_Backend_Implementation 
{
public:
    Interactive_Test_Backend_Implementation(Level_t const build_level,
											::std::string const & default_test_data_file_name,
											Test_Interface * const interface);
    
    
    ~Interactive_Test_Backend_Implementation();

    void add(Test_Suite * const test_suite);

    void add(Test_Case * const test_case);
    
    int run(::std::string const & mask,
			 Level_t const level,
			 int & failed,int & invalid, int & successful);
    int list(::std::string const & mask,
			  Level_t const level);

private:
    Level_t m_build_level;
    ::std::string m_test_data_file_name;
	Test_Interface * const m_interface;

    Test_Suite m_test_suite;

    File_Test_Data_Source m_test_data_source;
    Interactive_Test_Data_Adaptor m_interactive_test_data;
};


Interactive_Test_Backend_Implementation::
Interactive_Test_Backend_Implementation(Level_t const build_level,
										::std::string const & default_test_data_file_name,
										Test_Interface * const interface)
    : m_build_level(build_level),
      m_test_data_file_name(default_test_data_file_name),
	  m_interface(interface),
      m_test_suite(""),
	  m_interactive_test_data(*m_interface)
{
	if(build_level>=LEVEL_TEST) 
		throw Test_System_Exception(::std::string("Build_Level '") + 
									level_to_string(build_level) + 
									"' failed to one of PRO,DEB, or AUD");

    // loading test_data
    try {
		m_test_data_source.load(m_test_data_file_name);
    }
    catch(Test_System_Exception & e){
		::std::ifstream s(m_test_data_file_name.c_str());
		if(s.good()) throw;
		m_test_data_source.init(m_test_data_file_name);
    }
    m_interactive_test_data.attach(&m_test_data_source);
}

Interactive_Test_Backend_Implementation::
~Interactive_Test_Backend_Implementation()
{
    m_test_data_source.save(m_test_data_file_name);
}

void Interactive_Test_Backend_Implementation::
add(Test_Suite * const test_suite)
{
    m_test_suite.add(test_suite);
}

void Interactive_Test_Backend_Implementation::
add(Test_Case * const test_case)
{
    m_test_suite.add(test_case);
}

int Interactive_Test_Backend_Implementation::
run(::std::string const & mask,
	Level_t const level,
	int & failed,int & invalid, int & successful)
{
	if(!mask_adheres_convention(mask))
		throw Test_System_Exception("Invalid mask '" + mask + "'");
	if(level>LEVEL_TEST)
		throw Test_System_Exception(::std::string("Level '") + 
									level_to_string(level) + "' failed to one of PRO,DEB,AUD, or TES");
	
	failed=invalid=successful=0;

    typedef Run_Test_Suite_Traversal::Test_Run_Results_t Results_t;
    Results_t results;

    Run_Test_Suite_Traversal traversal(m_build_level,m_interactive_test_data,results);
    traversal.traverse(m_test_suite,mask,level);

    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current){
		m_interface->log_test_run_result(**current);
		if((*current)->invalidation_count()!=0) ++invalid;
		else if((*current)->failure_count()!=0) ++failed;
		delete *current;
    } 

    successful=results.size()-failed-invalid;
	
	return results.size();
}

int Interactive_Test_Backend_Implementation::
list(::std::string const & mask,
	 Level_t const level)
{
	if(!mask_adheres_convention(mask))
		throw Test_System_Exception("Invalid mask '" + mask + "'");
	if(level>LEVEL_TEST)
		throw Test_System_Exception(::std::string("Level '") + 
									level_to_string(level) + "' failed to one of PRO,DEB,AUD, or TES");


    typedef List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;

    List_Test_Suite_Traversal traversal(results);
    traversal.traverse(m_test_suite,mask,level);
    
    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current) {
		m_interface->log_test_list_result(**current);
		delete *current;
    }
	return results.size();
}


////////////////////////////////////////////////////////////////////////////////


Interactive_Test_Backend::
Interactive_Test_Backend(Level_t const build_level,
						 ::std::string const & default_test_data_file_name,
						 Test_Interface & interface)
	: m_impl(new Interactive_Test_Backend_Implementation(build_level,
														 default_test_data_file_name,
														 &interface))
{
}

Interactive_Test_Backend::
~Interactive_Test_Backend()
{
	delete m_impl;
}

void Interactive_Test_Backend::
add(Test_Suite * const test_suite)
{
	m_impl->add(test_suite);
}

void Interactive_Test_Backend::
add(Test_Case * const test_case)
{
	m_impl->add(test_case);
}

int Interactive_Test_Backend::
list(::std::string const & mask,Level_t const level) const
{
	return m_impl->list(mask,level);
}

int Interactive_Test_Backend::
run(::std::string const & mask,Level_t const level,
	int & failed,int & invalid, int & successful) const
{
	return m_impl->run(mask,level,failed,invalid,successful);
}





UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
