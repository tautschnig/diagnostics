
#include "library/source/unittest/test_system/test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Logger::Test_Logger(Level_t const level,
			 Test_Run_Results_t & test_run_results) 
    : m_abstract_state(waiting_state),
      m_level(level),
      m_test_run_results(test_run_results)
{
}

Test_Logger::~Test_Logger()
{
}

void Test_Logger::log(Record const & record)
{
    if(record.level()==level_test || record.type()==type_failed_assertion) {
	switch(record.type()){
	    case type_testcase_enter:
		if(m_abstract_state==waiting_state) {
		    m_test_run_results.push_back(Test_Run_Result(m_level));
		    m_test_run_results.back().records().push_back(record);
		    m_abstract_state=open_testcase_state;
		}
		else {
		    // xxxx
		}
		break;
	    case type_testcase_exit:
		if(m_abstract_state==open_testcase_state) {
		    m_test_run_results.back().records().push_back(record);
		    m_abstract_state=waiting_state;
		}
		else {
		    // xxxx
		}
		break;
	    case type_failed_check:
	    case type_failed_assertion:
	    case type_unexpected_exception:
	    case type_wrong_exception:
	    case type_missing_exception:
	    case type_trace_binary:
	    case type_trace:
	    case type_method_enter:
	    case type_block_enter:
	    case type_procedure_enter:
	    case type_procedure_exit:
	    case type_block_exit:
	    case type_method_exit:
		if(m_abstract_state==open_testcase_state) 
		    m_test_run_results.back().records().push_back(record);
		break;
	    case type_log_open:
	    case type_log_close:
		break;
	}
    }

}

void Test_Logger::close()
{
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
