
#include <diagnostics/unittest/test_system/test_run_result.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;



Test_Run_Result::Test_Run_Result(Level_t const level,
				 ::std::vector<Record> const & records
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				 ,
				 Sec_t const sec,
				 Usec_t const usec
#endif
				 )
    : m_level(level),
      m_records(records)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(sec),
      m_usec(usec)
#endif
{
}

Test_Run_Result::Test_Run_Result(Level_t const level) 
    : m_level(level),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(0),
      m_usec(0)
#endif
{
}



Test_Run_Result::Test_Run_Result() 
    : m_level(level_test),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(0),
      m_usec(0)
#endif
{
}

Test_Run_Result::Test_Run_Result(Self const & other)
    : m_level(other.m_level),
      m_records(other.m_records)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    ,
      m_sec(other.m_sec),
      m_usec(other.m_usec)
#endif
{
}

Test_Run_Result & Test_Run_Result::operator=(Self const & other)
{
    m_level=other.m_level;
    m_records=other.m_records;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    m_sec=other.m_sec;
    m_usec=other.m_usec;
#endif
    return *this;
}    

bool Test_Run_Result::is_valid() const
{
    Records_t::const_iterator cur(m_records.begin());
    Records_t::const_iterator const end(m_records.end());
    for(;cur!=end;++cur)
	if(cur->type()==type_failed_check) return false;
    return true;
}

bool Test_Run_Result::is_failure() const
{
    Records_t::const_iterator cur(m_records.begin());
    Records_t::const_iterator const end(m_records.end());
    for(;cur!=end;++cur) {
	switch(cur->type()){
	    case type_failed_check:
	    case type_testcase_enter:
	    case type_testcase_exit:
	    case type_trace_binary:
	    case type_trace:
	    case type_method_enter:
	    case type_block_enter:
	    case type_procedure_enter:
	    case type_procedure_exit:
	    case type_block_exit:
	    case type_method_exit:
	    case type_log_open:
	    case type_log_close:
		break;
	    case type_failed_assertion:
	    case type_unexpected_exception:
	    case type_wrong_exception:
	    case type_missing_exception:
		return true;
	}
    }
    return false;
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::unittest::Test_Run_Result const & r)
{
    using namespace diagnostics;
    using namespace unittest;
    
    typedef Test_Run_Result::Records_t Records_t;
    Records_t const & records(r.records());
    Records_t::const_iterator cur_rec(records.begin());
    Records_t::const_iterator const end_rec(records.end());

    stream << cur_rec->name() 
	   << " (" << level_to_string(r.level())
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
	   << ") in " << (r.sec() + r.usec()/1000000.0)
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
		stream << "TESTCASE: " 
		       << cur_rec->name() << " " 
		       << cur_rec->what()
		       << '\n';
		break;
	    case type_testcase_exit:
		if(invalidations!=0) {
		    stream << "INVALID: "
			   << invalidations 
			   << " invalidations counted (" 
			   << failures << " failure(s) occured, too)\n\n";
		}
		else if(failures!=0) {
		    stream << "FAILED: "
			   << failures 
			   << " failure(s) counted.\n\n";
		}
		else 
		    stream << "SUCCEEDED\n\n";
		break;
	    case type_failed_check:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "FAILED CHECK: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		++invalidations;
		break;
	    case type_failed_assertion:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "FAILED ASSERTION: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		++failures;
		break;
	    case type_unexpected_exception:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "UNEXPECTED EXCEPTION: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		++failures;
		break;
	    case type_wrong_exception:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "WRONG EXCEPTION: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		++failures;
		break;
	    case type_missing_exception:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "MISSING EXCEPTION: "
		       << cur_rec->name() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		++failures;
		break;
	    case type_trace_binary:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "trace_binary: " 
		       << cur_rec->name() << '\n';
		break;
	    case type_trace:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "trace: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << '\n';
		break;
	    case type_method_enter:
	    case type_block_enter:
	    case type_procedure_enter:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << type_to_string(cur_rec->type()) << " : "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << '\n';
		indentation+=2;
		break;
	    case type_procedure_exit:
	    case type_block_exit:
	    case type_method_exit:
		indentation-=2;
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << type_to_string(cur_rec->type()) << " : "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << '\n';
		break;
	    case type_log_open:
	    case type_log_close:
		break;
	} // swtich
    } // records
    return stream;
}
