
#include <diagnostics/unittest/test_system/test_run_result.hpp>

#include <iomanip>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;



Test_Run_Result::Test_Run_Result(Level_t const level,
				 ::std::vector<Record> const & records)
    : m_abstract_state(empty_state),
      m_failure_count(0),
      m_invalidation_count(0),
      m_level(level),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
      ,
      m_sec(0),
      m_usec(0)
#endif
{
    if(m_level==level_test) 
	throw Test_System_Exception("level_test is not a valid build level");

    Records_t::const_iterator cur(records.begin());
    Records_t::const_iterator const end(records.end());
    for(;cur!=end;++cur) add_record(*cur);
}


Test_Run_Result::Test_Run_Result() 
    : m_abstract_state(empty_state), 
      m_failure_count(0),
      m_invalidation_count(0),
      m_level(level_test),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
      ,
      m_sec(0),
      m_usec(0)
#endif
{
}

Test_Run_Result::Test_Run_Result(Level_t const level) 
    : m_abstract_state(empty_state), 
      m_failure_count(0),
      m_invalidation_count(0),
      m_level(level),
      m_records()
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
      ,
      m_sec(0),
      m_usec(0)
#endif
{
    if(m_level==level_test) 
	throw Test_System_Exception("level_test is not a valid build level");
}


Test_Run_Result::Test_Run_Result(Self const & other)
    : m_abstract_state(other.m_abstract_state),
      m_failure_count(other.m_failure_count),
      m_invalidation_count(other.m_invalidation_count),
      m_level(other.m_level),
      m_records(other.m_records)
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
      ,
      m_sec(other.m_sec),
      m_usec(other.m_usec)
#endif
{
}

void Test_Run_Result::level(Level_t const level) 
{ 
    if(level==level_test) 
	throw Test_System_Exception("level_test is not a valid build level");
    m_level=level; 
}

Test_Run_Result & Test_Run_Result::operator=(Self const & other)
{
    m_abstract_state=other.m_abstract_state;
    m_failure_count=other.m_failure_count;
    m_invalidation_count=other.m_invalidation_count;
    m_level=other.m_level;
    m_records=other.m_records;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    m_sec=other.m_sec;
    m_usec=other.m_usec;
#endif
    return *this;
}    

bool Test_Run_Result::operator==(Self const & other) const
{
    return m_level==other.m_level
	&& m_records==other.m_records;
    // all other fields can be derived from these two fields
}    

void Test_Run_Result::add_record(Record const & record) 
{ 
    /**
     * @todo use some to_string
     */
    switch(record.type()){
	case type_testcase_enter:
	    if(m_abstract_state==empty_state) {
		m_records.push_back(record);
		m_abstract_state=incomplete_state;
	    }
	    else 
		throw Test_System_Exception("Recursive Test_Case: " + record.name());
	    break;
	case type_testcase_exit:
	    if(m_abstract_state==incomplete_state) {
		m_records.push_back(record);
		m_abstract_state=complete_state;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
		m_sec=record.sec();
		m_usec=record.usec();
		if(m_usec>=m_records[0].usec()) {
		    m_sec-=m_records[0].sec();
		    m_usec-=m_records[0].usec();
		}
		else {
		    m_sec-=m_records[0].sec()+1;
		    m_usec=1000*1000-(m_records[0].usec()-m_usec);
		}
#endif
	    }
	    else if(m_abstract_state==empty_state)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case type_failed_check:
	    if(m_abstract_state==incomplete_state) {
		m_records.push_back(record);
		if(record.level()==level_test) ++m_invalidation_count;
	    }
	    else if(m_abstract_state==empty_state)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case type_failed_assertion:
	    if(m_abstract_state==incomplete_state) {
		m_records.push_back(record);
		++m_failure_count;
	    }
	    else if(m_abstract_state==empty_state)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case type_unexpected_exception:
	case type_wrong_exception:
	case type_missing_exception:
	    if(m_abstract_state==incomplete_state) {
		m_records.push_back(record);
		if(record.level()==level_test) ++m_failure_count;
	    }
	    else if(m_abstract_state==empty_state)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case type_trace_binary:
	case type_trace:
	case type_method_enter:
	case type_block_enter:
	case type_procedure_enter:
	case type_procedure_exit:
	case type_block_exit:
	case type_method_exit:
	    if(m_abstract_state==incomplete_state) 
		m_records.push_back(record);
	    else if(m_abstract_state==empty_state)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case type_log_open:
	case type_log_close:
	    break;
    }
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
	   << ") in ";
    /**
     * @todo couldn't get fixed -- I have to look up the lib source
     */
    stream.setf(::std::ostream::fixed,
		::std::ostream::floatfield) ;
    
    stream << (r.sec() + r.usec()/1000000.0);
    
    stream.setf(::std::ostream::fmtflags(0),
		::std::ostream::floatfield) ;
    
    stream << " secs\n";
#else
           << ")\n";
#endif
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
		if(r.invalidation_count()!=0) {
		    stream << "INVALID: "
			   << r.invalidation_count()
			   << " invalidations counted (" 
			   << r.failure_count() << " failure(s) occured, too)\n\n";
		}
		else if(r.failure_count()!=0) {
		    stream << "FAILED: "
			   << r.failure_count() 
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
		break;
	    case type_failed_assertion:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "FAILED ASSERTION: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case type_unexpected_exception:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "UNEXPECTED EXCEPTION: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case type_wrong_exception:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "WRONG EXCEPTION: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case type_missing_exception:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "MISSING EXCEPTION: "
		       << cur_rec->name() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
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
