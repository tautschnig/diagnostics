
#include <diagnostics/macros/panic_log.hpp>

#include "library/source/unittest/test_system/test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Logger::Test_Logger(Level_t const level,
			 Test_Run_Results_t & test_run_results) 
    : m_level(level),
      m_test_run_results(test_run_results)
{
    m_test_run_results.push_back(Test_Run_Result());
    m_test_run_results.back().level(m_level);
}

Test_Logger::~Test_Logger()
{
}

void Test_Logger::log(Record const & record)
{
    switch(m_test_run_results.back().abstract_state()){
	case Test_Run_Result::complete_state:
	    if(record.type()==type_testcase_enter) {
		m_test_run_results.push_back(Test_Run_Result(m_level));
		m_test_run_results.back().add_record(record);
	    }
	    break;
	case Test_Run_Result::empty_state:
	    if(record.type()==type_testcase_enter) 
		m_test_run_results.back().add_record(record);
	    break;
	case Test_Run_Result::incomplete_state:
	    if(record.level()==level_test || record.type()==type_failed_assertion) {
		try{
		    m_test_run_results.back().add_record(record);
		}
		catch(Test_System_Exception & e){
		    DIAGNOSTICS_PANIC_LOG(e.name(),e.what());
		}
		catch(...){
		    DIAGNOSTICS_PANIC_LOG("Unknown Exception","");
		}
	    }
	    break;
    }
}

void Test_Logger::close()
{
    if(m_test_run_results.size()!=0){
	switch(m_test_run_results.back().abstract_state()){
	    case Test_Run_Result::complete_state:
		break;
	    case Test_Run_Result::empty_state:
		m_test_run_results.pop_back();
		break;
	    case Test_Run_Result::incomplete_state:
		DIAGNOSTICS_PANIC_LOG("Received close() -- could not finish an open Test_Case -- it is removed",
				      m_test_run_results.back().records()[0].name());
		m_test_run_results.pop_back();
		break;
	}
    }
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
