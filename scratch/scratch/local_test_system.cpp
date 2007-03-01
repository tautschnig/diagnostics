/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/test_system/local_test_system.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref diagnostics::unittest::Local_Test_System Class
 *
 * $Id: local_test_system.cpp,v 1.2 2005/06/23 09:54:31 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#if 1

#include <diagnostics/unittest/test_system/local_test_system.hpp>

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

class Local_Test_System_Implementation 
{
public:
    Local_Test_System_Implementation(Level_t const build_level,
									 int const argc,
									 char const * const * argv,
									 ::std::string const & default_test_data_file_name,
									 ::std::string const & default_result_log_file_name);
    
    
    ~Local_Test_System_Implementation();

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

Local_Test_System_Implementation::
Local_Test_System_Implementation(Level_t const build_level,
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

Local_Test_System_Implementation::~Local_Test_System_Implementation()
{
}

void Local_Test_System_Implementation::add(Test_Suite * const test_suite)
{
    m_test_backend.add(test_suite);
}

void Local_Test_System_Implementation::add(Test_Case * const test_case)
{
    m_test_backend.add(test_case);
}


void Local_Test_System_Implementation::p_run(::std::string const & mask,
											 Level_t const level)
{
	{
		::std::ostringstream buffer;
		buffer << "\n********************************************************************************\n" 
			   << "RUN with mask " << mask << " and level " << level_to_string(level) << '\n'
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
			   << "Finished run with mask " << mask << " and level " << level_to_string(level)
			   << "\nSUCCESS       " << p_fraction_to_string(success,total)
			   << "\nFAILURES      " << p_fraction_to_string(failed,total) 
			   << "\nINVALIDATIONS " << p_fraction_to_string(invalid,total)
			   << "\nTOTAL         " << ::std::setw(3) << total
			   << "\n********************************************************************************\n";
	
		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}
}

::std::string Local_Test_System_Implementation::p_fraction_to_string(int const value, int const total)
{
	::std::ostringstream buffer;
	
	buffer << ::std::setw(3) << value << " (" << ::std::setw(3)
		   << static_cast<int>((total!=0 ? ((100*(value))/total) : 100)) << "%)";
	return buffer.str();
}
		   
			  

void Local_Test_System_Implementation::p_list(::std::string const & mask,
											  Level_t const level)
{
	{
		::std::ostringstream buffer;

		buffer << "\n********************************************************************************\n" 
			   << "LIST with mask " 
			   << mask 
			   << " and level "
			   << level_to_string(level) 
			   << "\n--------------------------------------------------------------------------------\n";
		
		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}
	
    
	int const count(m_test_backend.list(mask,level));
    
    {
		::std::ostringstream buffer;

		buffer << "--------------------------------------------------------------------------------\n" 
			   << "TOTAL         " << count 
			   << "\n********************************************************************************" << ::std::endl;

		::std::cout << buffer.str() << ::std::endl;
		m_result_log_stream << buffer.str() << ::std::endl;
	}

}


void Local_Test_System_Implementation::run()
{
    using ::diagnostics::internal::from_string;

    if(m_argc==1) 
		interactive_run();
    else {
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

void Local_Test_System_Implementation::interactive_run()
{
    ::std::cout << "Test Data is taken from: " << m_test_data_file_name 
		  //<< "\nResults are written to: " <<  m_result_log_file_name
				<< ::std::endl;

    for(;;) {
		::std::string command;
		::std::string mask;
		int level;
		::std::cout << "> ";
		::std::cin >> command;
	
		if(command=="run") {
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
						<< "quit" << ::std::endl;
		}
    }
}


////////////////////////////////////////////////////////////////////////////////

Local_Test_System::Local_Test_System(Level_t const build_level,
									 int const argc,
									 char const * const * argv,
									 ::std::string const & default_test_data_file_name,
									 ::std::string const & default_result_log_file_name) 
    : m_impl(new Local_Test_System_Implementation(build_level,
												  argc,
												  argv,
												  default_test_data_file_name,
												  default_result_log_file_name))
{
}

    
Local_Test_System::~Local_Test_System() 
{
    delete m_impl;
}

    
void Local_Test_System::add(Test_Suite * const test_suite) 
{
    m_impl->add(test_suite);
}

void Local_Test_System::add(Test_Case * const test_case) 
{
    m_impl->add(test_case);
}


void Local_Test_System::run() 
{
    m_impl->run();
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#else

#include <diagnostics/unittest/test_system/local_test_system.hpp>

#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <diagnostics/unittest/test_system/run_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_run_result.hpp>

#include <diagnostics/unittest/test_system/file_test_data_source.hpp>
#include <diagnostics/unittest/test_system/stream_interactive_test_data_adaptor.hpp>

#include "library/source/util/from_string.hpp"


#include <fstream>
#include <iomanip>
#include <cstdlib>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Local_Test_System_Implementation 
{
public:
    Local_Test_System_Implementation(Level_t const build_level,
									 int const argc,
									 char const * const * argv,
									 ::std::string const & default_test_data_file_name,
									 ::std::string const & default_result_log_file_name);
    
    
    ~Local_Test_System_Implementation();

    void add(Test_Suite * const test_suite);

    void add(Test_Case * const test_case);
    
    void loop();
    

private:    
    void interactive_loop();

    void run(::std::string const & mask,
			 Level_t const level,
			 bool const duplicate_cout);
    void list(::std::string const & mask,
			  Level_t const level,
			  ::std::ostream & stream);

private:
    Level_t m_build_level;
    Test_Suite m_test_suite;
    File_Test_Data_Source m_test_data_source;

    ::std::string m_test_data_file_name;
    ::std::string m_result_log_file_name;

    Stream_Interactive_Test_Data_Adaptor m_interactive_test_data;

    ::std::ofstream m_result_log_stream;

    int const m_argc;
    char const * const * m_argv;
};

Local_Test_System_Implementation::
Local_Test_System_Implementation(Level_t const build_level,
								 int const argc,
								 char const * const * argv,
								 ::std::string const & default_test_data_file_name,
								 ::std::string const & default_result_log_file_name)
    : m_build_level(build_level),
      m_test_suite(""),
      m_test_data_file_name(default_test_data_file_name),
      m_result_log_file_name(default_result_log_file_name),
      m_argc(argc),
      m_argv(argv)
{
    // opening the result log
    m_result_log_stream.open(m_result_log_file_name.c_str(),::std::ios::app);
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
    

    //m_test_data_adaptor=new Read_Only_Test_Data_Adaptor;
    m_interactive_test_data.attach(&m_test_data_source);
}

Local_Test_System_Implementation::~Local_Test_System_Implementation()
{
    m_test_data_source.save(m_test_data_file_name);
}

void Local_Test_System_Implementation::add(Test_Suite * const test_suite)
{
    m_test_suite.add(test_suite);
}

void Local_Test_System_Implementation::add(Test_Case * const test_case)
{
    m_test_suite.add(test_case);
}




void Local_Test_System_Implementation::run(::std::string const & mask,
										   Level_t const level,
										   bool const duplicate_cout)
{
    typedef Run_Test_Suite_Traversal::Test_Run_Results_t Results_t;
    Results_t results;


#   define PRINT_HEADER(STREAM) \
    STREAM << "********************************************************************************" << ::std::endl \
	   << "Starting run with mask "  \
	   << mask  \
	   << " and level " \
	   << level_to_string(level)  \
	   << ::std::endl \
	   << "--------------------------------------------------------------------------------" << ::std::endl
       
    PRINT_HEADER(m_result_log_stream);
    if(duplicate_cout) PRINT_HEADER(::std::cout);
#   undef PRINT_HEADER


    Run_Test_Suite_Traversal traversal(m_build_level,m_interactive_test_data,results);
    traversal.traverse(m_test_suite,mask,level);

    int failed_test_case_count(0);
    int invalid_test_case_count(0);

    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current){
		m_result_log_stream << **current;
		if(duplicate_cout) ::std::cout << **current;
		if((*current)->invalidation_count()!=0) ++invalid_test_case_count;
		else if((*current)->failure_count()!=0) ++failed_test_case_count;
		delete *current;
    } 

    

    int const total(results.size());
    int const success (total-failed_test_case_count-invalid_test_case_count);

#   define PRINT_FRACTION(F) ::std::setw(3) << (F) << " (" << ::std::setw(3) \
                             << static_cast<int>((total!=0 ? ((100*(F))/total) : 100)) << "%)" 
#   define PRINT_FOOTER(STREAM) \
    STREAM << "--------------------------------------------------------------------------------\n" \
           << "Finished run with mask " \
           << mask \
	   << " and level " \
	   << level_to_string(level) \
	   << "\nSUCCESS       " << PRINT_FRACTION(success) \
	   << "\nFAILURES      " << PRINT_FRACTION(failed_test_case_count) \
	   << "\nINVALIDATIONS " << PRINT_FRACTION(invalid_test_case_count) \
	   << "\nTOTAL         " << ::std::setw(3) << total \
	   << "\n********************************************************************************\n" << ::std::endl

    PRINT_FOOTER(m_result_log_stream);
    if(duplicate_cout) PRINT_FOOTER(::std::cout);

#   undef PRINT_FOOTER
#   undef PRINT_FRACTION
}

void Local_Test_System_Implementation::list(::std::string const & mask,
											Level_t const level,
											::std::ostream & stream)
{
    typedef List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;

    stream << "\n********************************************************************************\n" 
		   << "List with mask " 
		   << mask 
		   << " and level "
		   << level_to_string(level) 
		   << "\n--------------------------------------------------------------------------------\n";
    
    List_Test_Suite_Traversal traversal(results);
    traversal.traverse(m_test_suite,mask,level);
    
    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current) {
		stream << **current << '\n';
		delete *current;
    }
    
    
    stream << "--------------------------------------------------------------------------------\n" 
		   << "TOTAL         " << results.size() 
		   << "\n********************************************************************************" << ::std::endl;
}


void Local_Test_System_Implementation::loop()
{
    using ::diagnostics::internal::from_string;

    if(m_argc==1) 
		interactive_loop();
    else {
		// argc>1
		if(!::std::strcmp(m_argv[1],"list")){
			if(m_argc==4) 
				list(m_argv[2],static_cast<Level_t>(from_string<int>(m_argv[3])),m_result_log_stream);
			else 
				throw Test_System_Exception("list requires <mask> <level>");
		}
		else if(!::std::strcmp(m_argv[1],"run")){
			if(m_argc==4)
				run(m_argv[2],static_cast<Level_t>(from_string<int>(m_argv[3])),false);
			else 
				throw Test_System_Exception("run requires <mask> <level>");
		}
		else throw Test_System_Exception(::std::string("unkown command: ")+m_argv[1]);
    }
}

void Local_Test_System_Implementation::interactive_loop()
{
    ::std::cout << "Test Data is taken from: " << m_test_data_file_name 
				<< "\nResults are written to: " <<  m_result_log_file_name
				<< ::std::endl;

    for(;;) {
		::std::string command;
		::std::string mask;
		int level;
		::std::cout << "> ";
		::std::cin >> command;
	
		if(command=="run") {
			::std::cin >> mask;
			::std::cin >> level;
			run(mask,static_cast<Level_t>(level),true);
		}
		else if(command=="list") {
			::std::cin >> mask;
			::std::cin >> level;
			list(mask,static_cast<Level_t>(level),m_result_log_stream);
			list(mask,static_cast<Level_t>(level), ::std::cout);
		}
		else if(command=="quit")
			break;
		else {
			::std::cout << "Commands: " << ::std::endl 
						<< "run <mask> <level>" << ::std::endl
						<< "list <mask> <level>" << ::std::endl
						<< "quit" << ::std::endl;
		}
    }
}


////////////////////////////////////////////////////////////////////////////////

Local_Test_System::Local_Test_System(Level_t const build_level,
									 int const argc,
									 char const * const * argv,
									 ::std::string const & default_test_data_file_name,
									 ::std::string const & default_result_log_file_name) 
    : m_impl(new Local_Test_System_Implementation(build_level,
												  argc,
												  argv,
												  default_test_data_file_name,
												  default_result_log_file_name))
{
}

    
Local_Test_System::~Local_Test_System() 
{
    delete m_impl;
}

    
void Local_Test_System::add(Test_Suite * const test_suite) 
{
    m_impl->add(test_suite);
}

void Local_Test_System::add(Test_Case * const test_case) 
{
    m_impl->add(test_case);
}


void Local_Test_System::run() 
{
    m_impl->loop();
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
// vim:ts=4:sw=4
