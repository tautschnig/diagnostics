
#include "library/source/unittest/forwarding_test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Forwarding_Test_Logger::Forwarding_Test_Logger(Logger * const result_logger) 
    throw(Test_System_Exception)
    : m_test_case_count(0),
      m_failed_test_case_count(0),
      m_result_logger(result_logger)
{
    if(result_logger==NULL) throw Test_System_Exception("result_logger==NULL");
}

Forwarding_Test_Logger::~Forwarding_Test_Logger()
{
}

void Forwarding_Test_Logger::log(Record const & record) throw()
{
    if(record.level()==level_test) {
	switch(record.type()){
	    case type_testcase_enter:
		++m_test_case_count;
		m_failure=0;
		break;
	    case type_testcase_exit:
		m_failed_test_case_count+=m_failure;
		break;
	    case type_failed_assertion:
	    case type_unexpected_exception:
	    case type_wrong_exception:
		m_failure=1;
		break;
	    case type_block_enter:
	    case type_block_exit:
	    case type_procedure_enter:
	    case type_procedure_exit:
	    case type_method_enter:
	    case type_method_exit:
	    case type_trace:
	    case type_trace_binary:
		break;
	}
	m_result_logger->log(record);
    }
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
