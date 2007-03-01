/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */


#include <diagnostics/unittest/test_system/std_test_run_result.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <iomanip>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;



Std_Test_Run_Result::Std_Test_Run_Result(Level_t const level,
					 Records_t const & records)
    : m_abstract_state(STATE_EMPTY),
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
    if(m_level==LEVEL_TEST) 
	throw Test_System_Exception("LEVEL_TEST is not a valid build level");

    Records_t::const_iterator cur(records.begin());
    Records_t::const_iterator const end(records.end());
    for(;cur!=end;++cur) p_add_record(*cur,false);
}


Std_Test_Run_Result::Std_Test_Run_Result(Level_t const level) 
    : m_abstract_state(STATE_EMPTY), 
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
    if(m_level==LEVEL_TEST) 
	throw Test_System_Exception("LEVEL_TEST is not a valid build level");
}


Std_Test_Run_Result::Std_Test_Run_Result(Self const & other)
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

Std_Test_Run_Result * Std_Test_Run_Result::clone() const
{
    return new Self(*this);
}


void Std_Test_Run_Result::level(Level_t const level) 
{ 
    if(level==LEVEL_TEST) 
	throw Test_System_Exception("LEVEL_TEST is not a valid build level");
    m_level=level; 
}

Std_Test_Run_Result & Std_Test_Run_Result::operator=(Self const & other)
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

bool Std_Test_Run_Result::operator==(Self const & other) const
{
    return m_level==other.m_level
	&& m_records==other.m_records;
    // all other fields can be derived from these two fields
}    


Level_t Std_Test_Run_Result::level() const 
{ 
    return m_level;
}

int Std_Test_Run_Result::invalidation_count() const 
{ 
    return m_invalidation_count;
}

int Std_Test_Run_Result::failure_count() const 
{ 
    return m_failure_count; 
}

Std_Test_Run_Result::Abstract_state_t Std_Test_Run_Result::abstract_state() const 
{ 
    return m_abstract_state;
}

Std_Test_Run_Result::Records_t const &  Std_Test_Run_Result::records() const 
{ 
    return m_records;
}


#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
Sec_t Std_Test_Run_Result::sec() const 
{ 
    return m_sec;
}

Usec_t Std_Test_Run_Result::usec() const 
{ 
    return m_usec;
}
#endif


void Std_Test_Run_Result::add_record(Record const & record) 
{ 
    p_add_record(record,false);
}


void Std_Test_Run_Result::p_add_record(Record const & record,
				       bool const is_logging) 
{ 
    /**
     * @todo use some to_string
     */
    switch(record.type()){
	case TYPE_TESTCASE_ENTER:
	    if(m_abstract_state==STATE_EMPTY) {
		m_records.push_back(record);
		m_abstract_state=STATE_INCOMPLETE;
	    }
	    else 
		throw Test_System_Exception("Recursive Test_Case: " + record.name());
	    break;
	case TYPE_TESTCASE_EXIT:
	    if(m_abstract_state==STATE_INCOMPLETE) {
		m_records.push_back(record);
		m_abstract_state=STATE_COMPLETE;
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
		m_sec=record.sec();
		m_usec=record.usec();
		if(m_usec>=m_records[0].usec()) {
		    m_sec-=m_records[0].sec();
		    m_usec-=m_records[0].usec();
		}
		else {
		    m_sec-=m_records[0].sec()+1;
		    m_usec=1000*1000-m_records[0].usec()+m_usec;
		}
#endif
	    }
	    else if(m_abstract_state==STATE_EMPTY)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case TYPE_FAILED_CHECK:
	    if(m_abstract_state==STATE_INCOMPLETE) {
		m_records.push_back(record);
		if(record.level()==LEVEL_TEST) ++m_invalidation_count;
	    }
	    else if(m_abstract_state==STATE_EMPTY)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case TYPE_FAILED_ASSERTION:
	    if(m_abstract_state==STATE_INCOMPLETE) {
		m_records.push_back(record);
		++m_failure_count;
	    }
	    else if(m_abstract_state==STATE_EMPTY)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case TYPE_UNEXPECTED_EXCEPTION:
	case TYPE_WRONG_EXCEPTION:
	case TYPE_MISSING_EXCEPTION:
	    if(m_abstract_state==STATE_INCOMPLETE) {
		m_records.push_back(record);
		if(record.level()==LEVEL_TEST) ++m_failure_count;
	    }
	    else if(m_abstract_state==STATE_EMPTY)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case TYPE_TRACE_BINARY:
	case TYPE_TRACE:
	case TYPE_METHOD_ENTER:
	case TYPE_BLOCK_ENTER:
	case TYPE_PROCEDURE_ENTER:
	case TYPE_PROCEDURE_EXIT:
	case TYPE_BLOCK_EXIT:
	case TYPE_METHOD_EXIT:
	    if(m_abstract_state==STATE_INCOMPLETE) 
		m_records.push_back(record);
	    else if(m_abstract_state==STATE_EMPTY)
		throw Test_System_Exception("Trace empty" + record.name());
	    else 
		throw Test_System_Exception("Trace already complete " + record.name());
	    break;
	case TYPE_LOG_OPEN:
	case TYPE_LOG_CLOSE:
	    break;
    }
}

Logger * Std_Test_Run_Result::logger()
{
    return this;
}

void Std_Test_Run_Result::log(Record const & record)
{
}

void Std_Test_Run_Result::close()
{
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

::std::ostream & operator<<(::std::ostream & stream, ::diagnostics::unittest::Std_Test_Run_Result const & r)
{
    using namespace diagnostics;
    using namespace unittest;


    if(r.abstract_state()==Std_Test_Run_Result::STATE_EMPTY) 
	return stream << "Std_Test_Run_Result: STATE_EMPTY (" << level_to_string(r.level()) << ")\n";
    
    typedef Std_Test_Run_Result::Records_t Records_t;
    Records_t const & records(r.records());
    Records_t::const_iterator cur_rec(records.begin());
    Records_t::const_iterator const end_rec(records.end());

#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
    stream << "Std_Test_Run_Result [" 
	   << cur_rec->hostname() << " "
	   << cur_rec->pid() << "/"
	   << cur_rec->tid() << "]: "
	   << cur_rec->name() 
	   << " (" << level_to_string(r.level());
    if(r.abstract_state()==Std_Test_Run_Result::STATE_COMPLETE) {
	stream << ") in ";
	/**
	 * @todo couldn't get fixed -- I have to look up the lib source
	 */
	stream.setf(::std::ostream::fixed,
		    ::std::ostream::floatfield) ;
	
	stream << (r.sec() + r.usec()/1000000.0);
	
	stream.setf(::std::ostream::fmtflags(0),
		    ::std::ostream::floatfield) ;
	
	stream << " secs\n";
    }
    else 
	stream << ") STATE_INCOMPLETE\n";
#else
    stream << "Std_Test_Run_Result: " 
	   << cur_rec->name() 
	   << " (" << level_to_string(r.level())
	   << (r.abstract_state()==Std_Test_Run_Result::STATE_COMPLETE 
	       ? ")\n"
	       : ") STATE_INCOMPLETE\n");
#endif
    int indentation(2);
    for(++cur_rec;cur_rec!=end_rec;++cur_rec){
	switch(cur_rec->type()){
	    case TYPE_TESTCASE_ENTER:
		stream << "TESTCASE: " 
		       << cur_rec->name() << " " 
		       << cur_rec->what()
		       << '\n';
		break;
	    case TYPE_TESTCASE_EXIT:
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
	    case TYPE_FAILED_CHECK:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << (cur_rec->level()==LEVEL_TEST ? "FAILED_CHECK [" : "failed_check [")
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case TYPE_FAILED_ASSERTION:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "FAILED_ASSERTION ["
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case TYPE_UNEXPECTED_EXCEPTION:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << (cur_rec->level()==LEVEL_TEST ? "UNEXPECTED_EXCEPTION [": "unexpected_exception [")
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case TYPE_WRONG_EXCEPTION:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << (cur_rec->level()==LEVEL_TEST ? "WRONG_EXCEPTION [": "wrong_exception [")
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case TYPE_MISSING_EXCEPTION:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << (cur_rec->level()==LEVEL_TEST ? "MISSING_EXCEPTION [": "missing_exception [")
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " ["
		       << cur_rec->base_file_name() << " "
		       << cur_rec->file_name() << " "
		       << cur_rec->line() << "]\n";
		break;
	    case TYPE_TRACE_BINARY:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "trace_binary [" 
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << '\n';
		break;
	    case TYPE_TRACE:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << "trace ["
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << '\n';
		break;
	    case TYPE_METHOD_ENTER:
	    case TYPE_BLOCK_ENTER:
	    case TYPE_PROCEDURE_ENTER:
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << type_to_string(cur_rec->type()) << " ["
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << '\n';
		indentation+=2;
		break;
	    case TYPE_PROCEDURE_EXIT:
	    case TYPE_BLOCK_EXIT:
	    case TYPE_METHOD_EXIT:
		indentation-=2;
		for(int i=0;i<indentation;++i) stream << ' ';
		stream << type_to_string(cur_rec->type()) << " ["
		       << level_to_string(cur_rec->level()) << "]: "
		       << cur_rec->name() << " " 
		       << cur_rec->what() << '\n';
		break;
	    case TYPE_LOG_OPEN:
	    case TYPE_LOG_CLOSE:
		break;
	} // swtich
    } // records
    return stream;
}

// vim:ts=4:sw=4
