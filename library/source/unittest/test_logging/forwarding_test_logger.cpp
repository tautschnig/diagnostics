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
    if(record.level()==LEVEL_TEST || record.type()==TYPE_FAILED_ASSERTION) {
	switch(record.type()){
	    case TYPE_TESTCASE_ENTER:
		++m_test_case_count;
		m_failure=0;
		m_invalidation=0;
		break;
	    case TYPE_TESTCASE_EXIT:
		if(m_invalidation) 
		    ++m_invalid_test_case_count;
		else 
		    m_failed_test_case_count+=m_failure;
		break;
	    case TYPE_FAILED_ASSERTION:
	    case TYPE_UNEXPECTED_EXCEPTION:
	    case TYPE_WRONG_EXCEPTION:
	    case TYPE_MISSING_EXCEPTION:
		m_failure=1;
		break;
	    case TYPE_FAILED_CHECK:
		m_invalidation=1;
		break;
	    case TYPE_BLOCK_ENTER:
	    case TYPE_BLOCK_EXIT:
	    case TYPE_PROCEDURE_ENTER:
	    case TYPE_PROCEDURE_EXIT:
	    case TYPE_METHOD_ENTER:
	    case TYPE_METHOD_EXIT:
	    case TYPE_TRACE:
	    case TYPE_TRACE_BINARY:
	    case TYPE_LOG_OPEN:
	    case TYPE_LOG_CLOSE:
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
