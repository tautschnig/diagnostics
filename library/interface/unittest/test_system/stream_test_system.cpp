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
 * $Id: stream_test_system.cpp,v 1.1 2005/06/16 21:20:57 schallha Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/stream_test_system.hpp>

#include <diagnostics/unittest/test_system/interactive_test_backend.hpp>
#include <diagnostics/unittest/test_system/stream_test_interface.hpp>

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

	Stream_Test_Interface m_test_interface;
	Interactive_Test_Backend m_test_backend;

	int const m_argc;
	char const * const * const m_argv;

	::std::string m_test_data_file_name;
	::std::string m_result_log_file_name;
};

Stream_Test_System_Implementation::
Stream_Test_System_Implementation(Level_t const build_level,
								 int const argc,
								 char const * const * argv,
								 ::std::string const & default_test_data_file_name,
								 ::std::string const & default_result_log_file_name)
    : m_result_log_stream(default_result_log_file_name.c_str(),::std::ios::app),
	  m_test_interface(::std::cin,
					   ::std::cout,
					   m_result_log_stream),
	  m_test_backend(build_level,
					 default_test_data_file_name,
					 m_test_interface),
	  m_argc(argc),
	  m_argv(argv),
	  m_test_data_file_name(default_test_data_file_name),
	  m_result_log_file_name(default_result_log_file_name)
{
	// opening the result log
    if(!m_result_log_stream.good()) throw Test_System_Exception("Could not open " + m_result_log_file_name);
}

Stream_Test_System_Implementation::~Stream_Test_System_Implementation()
{
}

void Stream_Test_System_Implementation::add(Test_Suite * const test_suite)
{
    m_test_backend.add(test_suite);
}

void Stream_Test_System_Implementation::add(Test_Case * const test_case)
{
    m_test_backend.add(test_case);
}


void Stream_Test_System_Implementation::p_run(::std::string const & mask,
											 Level_t const level)
{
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
	int const total(m_test_backend.run(mask,level,failed,invalid,success));
	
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
	{
		::std::ostringstream buffer;

		buffer << "\n********************************************************************************\n" 
			   << "Started LIST with mask " << mask << " and level " << level_to_string(level) 
			   << "\n--------------------------------------------------------------------------------\n";
		
		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}
	
    
	int const count(m_test_backend.list(mask,level));
    
    {
		::std::ostringstream buffer;

		buffer << "--------------------------------------------------------------------------------\n" 
			   << "Finished LIST with mask " << mask << " and level " << level_to_string(level)
			   << "\nTOTAL         " << count 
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
		m_test_interface.interactive(false);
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
			m_test_interface.interactive(value);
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


