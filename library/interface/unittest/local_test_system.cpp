/**
 * @file library/interface/unittest/local_test_system.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref Local_Test_System Class
 *
 * $Id: local_test_system.cpp,v 1.6 2003/04/30 13:45:03 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/local_test_system.hpp>

#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/list_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <diagnostics/unittest/test_system/run_test_suite_traversal.hpp>
#include <diagnostics/unittest/test_system/test_run_result.hpp>

#include "library/source/unittest/test_data_handling/file_test_data_source.hpp"
#include <diagnostics/unittest/test_system/stdio_interactive_test_data_adaptor.hpp>

#include "library/source/util/from_string.hpp"


#include <fstream>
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
	     Level_t const level);
    void list(::std::string const & mask,
	      Level_t const level);

private:
    Level_t m_build_level;
    Test_Suite m_test_suite;
    File_Test_Data_Source m_test_data_source;

    ::std::string m_test_data_file_name;
    ::std::string m_result_log_file_name;

    Stdio_Interactive_Test_Data_Adaptor m_interactive_test_data;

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
    m_interactive_test_data.attatch(&m_test_data_source);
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
					   Level_t const level)
{
    typedef Run_Test_Suite_Traversal::Test_Run_Results_t Results_t;
    typedef ::std::vector<Record> Records_t;
    Results_t results;

    
    m_result_log_stream << "********************************************************************************" << ::std::endl
			<< "Starting run with mask " 
			<< mask 
			<< " and level "
			<< level_to_string(level) 
			<< ::std::endl
			<< "--------------------------------------------------------------------------------" << ::std::endl;
    

    Run_Test_Suite_Traversal traversal(m_build_level,m_interactive_test_data,results);
    traversal.traverse(m_test_suite,mask,level);

    int failed_test_case_count(0);
    int invalid_test_case_count(0);

    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current){
	m_result_log_stream << *current;
	if(current->invalidation_count()!=0) ++invalid_test_case_count;
	else if(current->failure_count()!=0) ++failed_test_case_count;

    } 

    

    int const total(results.size());
    int const success (total-failed_test_case_count-invalid_test_case_count);

#   define PRINT_FRACTION(F) ::std::setw(3) << (F) << " (" << ::std::setw(3) \
                             << static_cast<int>((total!=0 ? ((100*(F))/total) : 0)) << "%)" 

    m_result_log_stream << "--------------------------------------------------------------------------------\n" 
			<< "Finished run with mask " 
			<< mask 
			<< " and level "
			<< level_to_string(level) 
			<< "\nSUCCESS       " << PRINT_FRACTION(success)
			<< "\nFAILURES      " << PRINT_FRACTION(failed_test_case_count)
			<< "\nINVALIDATIONS " << PRINT_FRACTION(invalid_test_case_count)
			<< "\nTOTAL         " << ::std::setw(3) << total
			<< "\n********************************************************************************\n" << ::std::endl;

#   undef PRINT_FRACTION
}

void Local_Test_System_Implementation::list(::std::string const & mask,
					   Level_t const level)
{
    typedef List_Test_Suite_Traversal::Test_List_Results_t Results_t;
    Results_t results;

    m_result_log_stream << "\n********************************************************************************\n" 
			<< "List with mask " 
			<< mask 
			<< " and level "
			<< level_to_string(level) 
			<< "\n--------------------------------------------------------------------------------\n";

    List_Test_Suite_Traversal traversal(results);
    traversal.traverse(m_test_suite,mask,level);

    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current) m_result_log_stream << *current << '\n';
    
    m_result_log_stream << "--------------------------------------------------------------------------------\n" 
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
		list(m_argv[2],static_cast<Level_t>(from_string<int>(m_argv[3])));
	    else 
		throw Test_System_Exception("list requires <mask> <level>");
	}
	else if(!::std::strcmp(m_argv[1],"run")){
	    if(m_argc==3)
		run(m_argv[2],m_build_level);
	    else 
		throw Test_System_Exception("run requires <mask>");
	}
	else throw Test_System_Exception(::std::string("unkown command: ")+m_argv[1]);
    }
}

void Local_Test_System_Implementation::interactive_loop()
{
    ::std::cout << "Test Data is taken from: " << m_test_data_file_name 
		<< "Results are written to: " <<  m_result_log_file_name
		<< ::std::endl;

    for(;;) {
	::std::string command;
	::std::string mask;
	int level;
	::std::cout << "> ";
	::std::cin >> command;
	
	if(command=="run") {
	    ::std::cin >> mask;
	    run(mask,m_build_level);
	}
	else if(command=="list") {
	    ::std::cin >> mask;
	    ::std::cin >> level;
	    list(mask,static_cast<Level_t>(level));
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


