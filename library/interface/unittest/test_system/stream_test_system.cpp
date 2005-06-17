/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/stream_test_system.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref diagnostics::unittest::Stream_Test_System Class
 *
 * $Id: stream_test_system.cpp,v 1.4 2005/06/17 11:25:45 schallha Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/stream_test_system.hpp>

#include <diagnostics/unittest/name_separators.hpp>
#include <diagnostics/unittest/test_suite.hpp>

#include <diagnostics/unittest/test_system/file_test_data_source.hpp>
#include <diagnostics/unittest/test_system/stream_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_system/test_run_result.hpp>
#include <diagnostics/unittest/test_system/run_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_list_result.hpp>
#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>


#include <diagnostics/unittest/test_exception.hpp>

#include "library/source/util/from_string.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Stream_Test_System_Implementation 
{
public:
    Stream_Test_System_Implementation(Level_t const build_level,
									 int const argc,
									 char const * const * argv,
									 ::std::string const & default_test_data_file_name,
									 ::std::string const & default_result_log_file_name);
    
    
    ~Stream_Test_System_Implementation();

    void add(Test_Suite * const test_suite);

    void add(Test_Case * const test_case);
    
    void run();

    void interactive_run();

private:
	void p_run(::std::string const & mask,
			   Level_t const level);

	void p_list(::std::string const & mask,
				Level_t const level);


	::std::string p_fraction_to_string(int const value, int const total);


	::std::ofstream m_result_log_stream;

    Level_t m_build_level;
	int const m_argc;
	char const * const * const m_argv;
	::std::string m_test_data_file_name;
	::std::string m_result_log_file_name;

	//Stream_Test_Data_Interaction m_interaction;
	//Interactive_Test_Backend m_test_backend;

    Test_Suite m_test_suite;

    File_Test_Data_Source m_test_data_source;
    Stream_Test_Data_Adaptor m_interactive_test_data;
};

Stream_Test_System_Implementation::
Stream_Test_System_Implementation(Level_t const build_level,
								 int const argc,
								 char const * const * argv,
								 ::std::string const & default_test_data_file_name,
								 ::std::string const & default_result_log_file_name)
    : m_build_level(build_level),
	  m_argc(argc),
	  m_argv(argv),
	  m_test_data_file_name(default_test_data_file_name),
	  m_result_log_file_name(default_result_log_file_name),
	  m_test_suite(""),
	  m_interactive_test_data(::std::cin,
							  ::std::cout,
							  m_result_log_stream)
{
	if(build_level>=LEVEL_TEST) 
		throw Test_System_Exception(::std::string("Build_Level '") + 
									level_to_string(build_level) + 
									"' failed to one of PRO,DEB, or AUD");

	// opening the result log
	m_result_log_stream.open(default_result_log_file_name.c_str(),::std::ios::app);
    if(!m_result_log_stream.good()) throw Test_System_Exception("Could not open " + m_result_log_file_name);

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

Stream_Test_System_Implementation::~Stream_Test_System_Implementation()
{    
	m_test_data_source.save(m_test_data_file_name);
}

void Stream_Test_System_Implementation::add(Test_Suite * const test_suite)
{
	m_test_suite.add(test_suite);
}

void Stream_Test_System_Implementation::add(Test_Case * const test_case)
{
    m_test_suite.add(test_case);
}


void Stream_Test_System_Implementation::p_run(::std::string const & mask,
											 Level_t const level)
{
	if(!mask_adheres_convention(mask))
		throw Test_System_Exception("Invalid mask '" + mask + "'");
	if(level>LEVEL_TEST)
		throw Test_System_Exception(::std::string("Level '") + 
									level_to_string(level) + "' failed to one of PRO,DEB,AUD, or TES");

	{
		::std::ostringstream buffer;
		buffer << "\n********************************************************************************\n" 
			   << "Started RUN with mask " << mask << " and level " << level_to_string(level) << '\n'
			   << "--------------------------------------------------------------------------------\n";
		::std::cout << buffer.str();
		m_result_log_stream << buffer.str();
	}
	
	
	int failed(0);
	int invalid(0);
	int success(0);

	// uses the List_Test_Suite_Traversal to iterate through the test
	// cases AND the Run_Test_Suite_Traversal to execute these Test
	// Cases by case by case (Run_Test_Suite_Traversal could execute
	// them all in one traversal).
	//
	// However, if we would use Run_Test_Suite_Traversal to execute
	// all test cases in a single traversal, we would get the
	// Test_Run_Results when ALL test cases have been executed. To
	// give a more immediate feedback (precisely: after the execution
	// of each single test case), we use construction below.
	//
	// Performance at this level is not an issue. 

    typedef List_Test_Suite_Traversal::Test_List_Results_t List_Results_t;
    List_Results_t list_results;
	typedef Run_Test_Suite_Traversal::Test_Run_Results_t Run_Results_t;
	Run_Results_t run_results;


    List_Test_Suite_Traversal list_traversal(list_results);
	Run_Test_Suite_Traversal run_traversal(m_build_level,m_interactive_test_data,run_results);
    list_traversal.traverse(m_test_suite,mask,level);

    List_Results_t::const_iterator current(list_results.begin());
    List_Results_t::const_iterator const end(list_results.end());
	for(;current!=end;++current){
		run_traversal.traverse(m_test_suite,(*current)->test_case_path(),level);
		::std::cout << *run_results[0] << '\n';
		m_result_log_stream << *run_results[0] << '\n';
		if(run_results[0]->invalidation_count()!=0) ++invalid;
		else if(run_results[0]->failure_count()!=0) ++failed;
		else ++success;
		delete run_results[0];
		delete *current;
		run_results.clear();
    } 


	int const total(failed+invalid+success);
	
	{
		::std::ostringstream buffer;
		buffer << "--------------------------------------------------------------------------------\n"
			   << "Finished RUN with mask " << mask << " and level " << level_to_string(level)
			   << "\nSUCCESS       " << p_fraction_to_string(success,total)
			   << "\nFAILURES      " << p_fraction_to_string(failed,total) 
			   << "\nINVALIDATIONS " << p_fraction_to_string(invalid,total)
			   << "\nTOTAL         " << ::std::setw(3) << total
			   << "\n********************************************************************************\n";
	
		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}
}

::std::string Stream_Test_System_Implementation::p_fraction_to_string(int const value, int const total)
{
	::std::ostringstream buffer;
	
	buffer << ::std::setw(3) << value << " (" << ::std::setw(3)
		   << static_cast<int>((total!=0 ? ((100*(value))/total) : 100)) << "%)";
	return buffer.str();
}
		   
			  

void Stream_Test_System_Implementation::p_list(::std::string const & mask,
											  Level_t const level)
{
	if(!mask_adheres_convention(mask))
		throw Test_System_Exception("Invalid mask '" + mask + "'");
	if(level>LEVEL_TEST)
		throw Test_System_Exception(::std::string("Level '") + 
									level_to_string(level) + "' failed to one of PRO,DEB,AUD, or TES");


	{
		::std::ostringstream buffer;

		buffer << "\n********************************************************************************\n" 
			   << "Started LIST with mask " << mask << " and level " << level_to_string(level) 
			   << "\n--------------------------------------------------------------------------------\n";
		
		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}
	

    typedef List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;

    List_Test_Suite_Traversal traversal(results);
    traversal.traverse(m_test_suite,mask,level);
    
    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current) {
		::std::cout << **current << '\n';
		m_result_log_stream << **current << '\n';
		delete *current;
    }

    {
		::std::ostringstream buffer;

		buffer << "--------------------------------------------------------------------------------\n" 
			   << "Finished LIST with mask " << mask << " and level " << level_to_string(level)
			   << "\nTOTAL         " << results.size()
			   << "\n********************************************************************************" << ::std::endl;

		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}

}


void Stream_Test_System_Implementation::run()
{
    using ::diagnostics::internal::from_string;

    if(m_argc==1) 
		interactive_run();
    else {
		m_interactive_test_data.interactive(false);
		// argc>1
		if(!::std::strcmp(m_argv[1],"list")){
			if(m_argc==4) 
				p_list(m_argv[2],static_cast<Level_t>(from_string<int>(m_argv[3])));
			else 
				throw Test_System_Exception("list requires <mask> <level>");
		}
		else if(!::std::strcmp(m_argv[1],"run")){
			if(m_argc==4)
				p_run(m_argv[2],static_cast<Level_t>(from_string<int>(m_argv[3])));
			else 
				throw Test_System_Exception("run requires <mask> <level>");
		}
		else throw Test_System_Exception(::std::string("unkown command: ")+m_argv[1]);
    }
}

void Stream_Test_System_Implementation::interactive_run()
{
    ::std::cout << "Test Data is taken from: " << m_test_data_file_name 
				<< "\nResults are written to: " <<  m_result_log_file_name
				<< ::std::endl;

    for(;;) try {
		::std::string command;
		::std::string mask;
		int level;
		::std::cout << "> ";
		::std::cin >> command;
	
		if(command=="interactive") {
			bool value;
			::std::cin >> value;
			m_interactive_test_data.interactive(value);
		}
		else if(command=="run") {
			::std::cin >> mask;
			::std::cin >> level;
			p_run(mask,static_cast<Level_t>(level));
		}
		else if(command=="list") {
			::std::cin >> mask;
			::std::cin >> level;
			p_list(mask,static_cast<Level_t>(level));
		}
		else if(command=="quit")
			break;
		else {
			::std::cout << "Commands: " << ::std::endl 
						<< "run <mask> <level>" << ::std::endl
						<< "list <mask> <level>" << ::std::endl
						<< "interactive <bool>" << ::std::endl
						<< "quit" << ::std::endl;
		}
    }
	catch(Test_System_Exception & e) {
		::std::cout << "An Test_System_Exception occured: " << e.what() << '\n' << ::std::endl;
	}
	/// @todo clarify
}


////////////////////////////////////////////////////////////////////////////////

Stream_Test_System::Stream_Test_System(Level_t const build_level,
									 int const argc,
									 char const * const * argv,
									 ::std::string const & default_test_data_file_name,
									 ::std::string const & default_result_log_file_name) 
    : m_impl(new Stream_Test_System_Implementation(build_level,
												  argc,
												  argv,
												  default_test_data_file_name,
												  default_result_log_file_name))
{
}

    
Stream_Test_System::~Stream_Test_System() 
{
    delete m_impl;
}

    
void Stream_Test_System::add(Test_Suite * const test_suite) 
{
    m_impl->add(test_suite);
}

void Stream_Test_System::add(Test_Case * const test_case) 
{
    m_impl->add(test_case);
}


void Stream_Test_System::run() 
{
    m_impl->run();
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


