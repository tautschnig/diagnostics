/**
 * @file library/interface/unittest/test_system/test_logger.cpp
 * @brief [LEVEL: alpha] Implementation of @ref Test_Logger Class 
 *
 * $Id: test_logger.cpp,v 1.2 2003/04/27 23:51:08 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/test_logger.hpp>

#include <diagnostics/unittest/test_system/test_run_result.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/macros/panic_log.hpp>


#include "library/source/util/to_string.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Test_Logger::Test_Logger(Level_t const level,
			 Test_Run_Results_t & test_run_results) 
    : m_level(level),
      m_test_run_results(test_run_results)
{
    if(level==LEVEL_TEST) throw Test_System_Exception("level!=LEVEL_TEST failed");
}

Test_Logger::~Test_Logger()
{
}

Test_Logger::Abstract_State_t Test_Logger::abstract_state() const
{
    if(m_test_run_results.size()==0) return STATE_PASSIVE;
    return (m_test_run_results.back().abstract_state()==Test_Run_Result::STATE_INCOMPLETE) 
	? STATE_ACTIVE
	: STATE_PASSIVE;
}


void Test_Logger::log(Record const & record)
{
    if(m_test_run_results.size()==0) {
	if(record.type()==TYPE_TESTCASE_ENTER) {
	    m_test_run_results.push_back(Test_Run_Result(m_level));
	    m_test_run_results.back().add_record(record);
	}
	else if(record.type()==TYPE_TESTCASE_EXIT)
	    DIAGNOSTICS_PANIC_LOG("TYPE_TESTCASE_EXIT without TYPE_TESTCASE_ENTER",internal::to_string(record));
	return;
    }

    switch(m_test_run_results.back().abstract_state()){
	case Test_Run_Result::STATE_COMPLETE:
	    if(record.type()==TYPE_TESTCASE_ENTER) {
		m_test_run_results.push_back(Test_Run_Result(m_level));
		m_test_run_results.back().add_record(record);
	    }
	    else if(record.type()==TYPE_TESTCASE_EXIT)
		DIAGNOSTICS_PANIC_LOG("TYPE_TESTCASE_EXIT without TYPE_TESTCASE_ENTER",internal::to_string(record));
	    break;
	case Test_Run_Result::STATE_INCOMPLETE:
	    if(record.level()==LEVEL_TEST || record.type()==TYPE_FAILED_ASSERTION) {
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
	case Test_Run_Result::STATE_EMPTY:
	    DIAGNOSTICS_PANIC_LOG("empty TEST_RUN_RESULT -- should never happen",internal::to_string(record));
	    break;
    }
}

void Test_Logger::close()
{
//    if(m_test_run_results.size()!=0){
//	switch(m_test_run_results.back().abstract_state()){
//	    case Test_Run_Result::STATE_COMPLETE:
//		break;
//	    case Test_Run_Result::STATE_EMPTY:
//		m_test_run_results.pop_back();
//		break;
//	    case Test_Run_Result::STATE_INCOMPLETE:
//		DIAGNOSTICS_PANIC_LOG("Received close() -- could not finish an open Test_Case -- it is removed",
//				      m_test_run_results.back().records()[0].name());
//		m_test_run_results.pop_back();
//		break;
//	}
//    }
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
