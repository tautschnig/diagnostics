
#include <diagnostics/unittest/local_test_system.hpp>

#include "library/source/unittest/test_data_handling/file_test_data_source.hpp"
#include "library/source/unittest/test_data_handling/stdio_interactive_test_data_adaptor.hpp"

#include <diagnostics/unittest/test_system/test_system_core.hpp>

#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Local_Test_System_Implementation 
{
public:
    Local_Test_System_Implementation(int const argc,
				     char const * const * argv,
				     ::std::string const & default_test_data_file_name,
				     ::std::string const & default_result_log_file_name)
	throw(Test_System_Exception);
    
    ~Local_Test_System_Implementation();

    void add(Test_Suite * const test_suite)
	throw(Test_System_Exception);
    void add(Test_Case * const test_case)
	throw(Test_System_Exception);
    void loop()
	throw(Test_System_Exception);

private:    
    void run(::std::string const & mask,
	     Level_t const level);
    void list(::std::string const & mask,
	      Level_t const level);

private:
    Test_Suite m_test_suite;
    File_Test_Data_Source m_test_data_source;

    ::std::string m_test_data_file_name;
    ::std::string m_result_log_file_name;

    Stdio_Interactive_Test_Data_Adaptor m_interactive_test_data;
    Test_System_Core                    m_interactive_test_system_core;

    ::std::ofstream m_result_log_stream;
};

Local_Test_System_Implementation::
Local_Test_System_Implementation(int const argc,
				 char const * const * argv,
				 ::std::string const & default_test_data_file_name,
				 ::std::string const & default_result_log_file_name) 
    throw(Test_System_Exception)
    : m_test_suite(""),
      m_test_data_file_name(default_test_data_file_name),
      m_result_log_file_name(default_result_log_file_name),
      m_interactive_test_system_core(m_test_suite,
				     m_interactive_test_data)
{

    // opening the result log
    m_result_log_stream.open(m_result_log_file_name.c_str());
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
    throw(Test_System_Exception)
{
    m_test_suite.add(test_suite);
}

void Local_Test_System_Implementation::add(Test_Case * const test_case)
    throw(Test_System_Exception)
{
    m_test_suite.add(test_case);
}




void Local_Test_System_Implementation::run(::std::string const & mask,
					   Level_t const level)
{
    typedef Test_System_Core::Test_Run_Results_t Results_t;
    typedef ::std::vector<Record> Records_t;
    Results_t results;

    
    m_result_log_stream << "********************************************************************************" << ::std::endl
			<< "Starting run with mask " 
			<< mask 
			<< " and level "
			<< level_to_string(level) 
			<< ::std::endl
			<< "--------------------------------------------------------------------------------" << ::std::endl;
    
    m_interactive_test_system_core.run(mask,level,results);

    int failed_test_case_count(0);
    int invalid_test_case_count(0);

    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current){
	Records_t const & records(current->records());
	Records_t::const_iterator cur_rec(records.begin());
	Records_t::const_iterator const end_rec(records.end());

	m_result_log_stream << cur_rec->name() 
			    << " (" << level_to_string(current->level())
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
			    << ") in " << (current->sec() + current->usec()/1000000.0)
			    << " secs\n";
#else
			    << ")\n";
#endif
	int failures(0);
	int invalidations(0);
	int indentation(2);
	for(++cur_rec;cur_rec!=end_rec;++cur_rec){
	    switch(cur_rec->type()){
		case type_testcase_enter:
		    m_result_log_stream << "TESTCASE: " 
					<< cur_rec->name() << " " 
					<< cur_rec->what()
					<< '\n';
		    break;
		case type_testcase_exit:
		    if(invalidations!=0) {
			m_result_log_stream << "INVALID: "
					    << invalidations 
					    << " invalidations counted (" 
					    << failures << " failure(s) occured, too)\n\n";
			++invalid_test_case_count;
		    }
		    else if(failures!=0) {
			m_result_log_stream << "FAILED: "
					    << failures 
					    << " failure(s) counted.\n\n";
			++failed_test_case_count;
		    }
		    else 
			m_result_log_stream << "SUCCEEDED\n\n";
		    break;
		case type_failed_check:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "FAILED CHECK: "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << " ["
					<< cur_rec->base_file_name() << " "
					<< cur_rec->file_name() << " "
					<< cur_rec->line() << "]\n";
		    ++invalidations;
		    break;
		case type_failed_assertion:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "FAILED ASSERTION: "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << " ["
					<< cur_rec->base_file_name() << " "
					<< cur_rec->file_name() << " "
					<< cur_rec->line() << "]\n";
		    ++failures;
		    break;
		case type_unexpected_exception:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "UNEXPECTED EXCEPTION: "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << " ["
					<< cur_rec->base_file_name() << " "
					<< cur_rec->file_name() << " "
					<< cur_rec->line() << "]\n";
		    ++failures;
		    break;
		case type_wrong_exception:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "WRONG EXCEPTION: "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << " ["
					<< cur_rec->base_file_name() << " "
					<< cur_rec->file_name() << " "
					<< cur_rec->line() << "]\n";
		    ++failures;
		    break;
		case type_missing_exception:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "MISSING EXCEPTION: "
					<< cur_rec->name() << " ["
					<< cur_rec->base_file_name() << " "
					<< cur_rec->file_name() << " "
					<< cur_rec->line() << "]\n";
		    ++failures;
		    break;
		case type_trace_binary:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "trace_binary: " 
					<< cur_rec->name() << '\n';
		    break;
		case type_trace:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << "trace: "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << '\n';
		    break;
		case type_method_enter:
		case type_block_enter:
		case type_procedure_enter:
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << type_to_string(cur_rec->type()) << " : "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << '\n';
		    indentation+=2;
		    break;
		case type_procedure_exit:
		case type_block_exit:
		case type_method_exit:
		    indentation-=2;
		    for(int i=0;i<indentation;++i) m_result_log_stream << ' ';
		    m_result_log_stream << type_to_string(cur_rec->type()) << " : "
					<< cur_rec->name() << " " 
					<< cur_rec->what() << '\n';
		    break;
		case type_log_open:
		case type_log_close:
		    break;
	    } // swtich
	} // records
    } // testcases

    m_result_log_stream << "--------------------------------------------------------------------------------\n" 
			<< "Finished run with mask " 
			<< mask 
			<< " and level "
			<< level_to_string(level) 
			<< "\nSUCCESS       " << results.size()-failed_test_case_count-invalid_test_case_count 
			<< "\nFAILURES      " << failed_test_case_count 
			<< "\nINVALIDATIONS " << invalid_test_case_count
			<< "\nTOTAL         " << results.size() 
			<< "\n********************************************************************************" << ::std::endl;
}

void Local_Test_System_Implementation::list(::std::string const & mask,
					   Level_t const level)
{
    typedef Test_System_Core::Test_List_Results_t Results_t;
    Results_t results;

    m_result_log_stream << "\n********************************************************************************\n" 
			<< "List with mask " 
			<< mask 
			<< " and level "
			<< level_to_string(level) 
			<< "\n--------------------------------------------------------------------------------\n";
    
    m_interactive_test_system_core.list(mask,level,results);

    Results_t::const_iterator current(results.begin());
    Results_t::const_iterator const end(results.end());
    for(;current!=end;++current){
	m_result_log_stream << current->test_case_name() 
			    << " timeout: " << current->timeout() 
			    << (current->is_rerunable() ? " is_rerunable: true" : " is_rerunable: false")
			    << " testable at: " 
			    << (current->is_testable_at(level_audit) ? "AUD " : "    ")
			    << (current->is_testable_at(level_debug) ? "DEB " : "    ")
			    << (current->is_testable_at(level_prod)  ? "PRO " : "    ")
			    << '\n';
    }
    
    m_result_log_stream << "--------------------------------------------------------------------------------\n" 
			<< "TOTAL         " << results.size() 
			<< "\n********************************************************************************" << ::std::endl;
}


void Local_Test_System_Implementation::loop()
    throw(Test_System_Exception)
{
    for(;;) {
	::std::string command;
	::std::string mask;
	int level;
	cin >> command;
	
	if(command=="run") {
	    cin >> mask;
	    cin >> level;
	    run(mask,static_cast<Level_t>(level));
	}
	else if(command=="list") {
	    cin >> mask;
	    cin >> level;
	    list(mask,static_cast<Level_t>(level));
	}
	else if(command=="quit")
	    break;
	else {
	    cout << "Commands: " << endl 
		 << "run <mask> <level>" << endl
		 << "list <mask> <level>" << endl
		 << "quit" << endl;
	}
    }
}


////////////////////////////////////////////////////////////////////////////////

Local_Test_System::Local_Test_System(int const argc,
				     char const * const * argv,
				     ::std::string const & default_test_data_file_name,
				     ::std::string const & default_result_log_file_name) 
    : m_impl(new Local_Test_System_Implementation(argc,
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


