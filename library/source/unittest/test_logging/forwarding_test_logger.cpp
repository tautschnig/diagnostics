/*
#include "library/source/unittest/test_logging/forwarding_test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Forwarding_Test_Logger::Forwarding_Test_Logger(Logger * const result_logger,bool const take_ownership) 
    throw(Test_System_Exception)
    : m_test_case_count(0),
      m_failed_test_case_count(0),
      m_invalid_test_case_count(0),
      m_result_logger(result_logger),
      m_take_ownership(take_ownership)
{
    if(m_result_logger==NULL) throw Test_System_Exception("result_logger==NULL");
}

Forwarding_Test_Logger::~Forwarding_Test_Logger()
    throw()
{
    if(m_take_ownership) delete m_result_logger;
}

void Forwarding_Test_Logger::reset() throw()
{
    m_test_case_count=0;
    m_failed_test_case_count=0;
    m_invalid_test_case_count=0;
}


void Forwarding_Test_Logger::log(Record const & record) throw()
{
    if(record.level()==level_test || record.type()==type_failed_assertion) {
	switch(record.type()){
	    case type_testcase_enter:
		++m_test_case_count;
		m_failure=0;
		m_invalidation=0;
		break;
	    case type_testcase_exit:
		if(m_invalidation) 
		    ++m_invalid_test_case_count;
		else 
		    m_failed_test_case_count+=m_failure;
		break;
	    case type_failed_assertion:
	    case type_unexpected_exception:
	    case type_wrong_exception:
	    case type_missing_exception:
		m_failure=1;
		break;
	    case type_failed_check:
		m_invalidation=1;
		break;
	    case type_block_enter:
	    case type_block_exit:
	    case type_procedure_enter:
	    case type_procedure_exit:
	    case type_method_enter:
	    case type_method_exit:
	    case type_trace:
	    case type_trace_binary:
	    case type_log_open:
	    case type_log_close:
		break;
	}
	m_result_logger->log(record);
    }
}

void Forwarding_Test_Logger::close()
    throw()
{
    m_result_logger->close();
}

int Forwarding_Test_Logger::test_case_count() const 
    throw() 
{ 
    return m_test_case_count; 
}

int Forwarding_Test_Logger::failed_test_case_count() const 
    throw() 
{ 
    return m_failed_test_case_count; 
}

int Forwarding_Test_Logger::invalid_test_case_count() const 
    throw() 
{ 
    return m_invalid_test_case_count; 
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
*/
