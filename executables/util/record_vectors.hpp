#ifndef DIAGNOSTICS__EXECUTABLES__UTIL__RECORD_VECTORS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__UTIL__RECORD_VECTORS_HPP__INCLUDE_GUARD

#include <diagnostics/frame/record.hpp>
#include <diagnostics/unittest/test_system/test_run_result.hpp>
#include <diagnostics/unittest.hpp>

#include <vector>

TESTING_NAMESPACE_BEGIN;

struct Empty_Trace_0sec_0usec
{
    static ::std::vector< ::diagnostics::Record> records()
    {
	using namespace diagnostics;
	
	::std::vector<Record> result;
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_ENTER,
				"empty_test_case_0sec_0usec","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1000,10000,"host"
#endif
				));
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_EXIT,
				"empty_test_case_0sec_0usec","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1000,10000,"host"
#endif
				));
	return result;
    }

    static void check(::diagnostics::unittest::Test_Run_Result const & t)
    {
	using namespace diagnostics;
	using namespace unittest;
	TEST_ASSERT(Test_Exception,t.abstract_state()==Test_Run_Result::STATE_COMPLETE);
	TEST_ASSERT(Test_Exception,t.failure_count()==0);
	TEST_ASSERT(Test_Exception,t.invalidation_count()==0);
	TEST_ASSERT(Test_Exception,t.sec()==0);
	TEST_ASSERT(Test_Exception,t.usec()==0);
	TEST_ASSERT(Test_Exception,t.records().size()==2);
    }
};

    
////////////////////////////////////////////////////////////////////////////////

struct Empty_Trace_1sec_1usec_No_Carry
{
    static ::std::vector< ::diagnostics::Record> records()
    {
	using namespace diagnostics;
	
	::std::vector<Record> result;
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_ENTER,
				"empty_test_case_1sec_1usec_no_carry","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1000,10000,"host"
#endif
				));
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_EXIT,
				"empty_test_case_1sec_1usec_no_carry","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1001,10001,
				"host"
#endif
				));
	return result;
    }

    static void check(::diagnostics::unittest::Test_Run_Result const & t)
    {
	using namespace diagnostics;
	using namespace unittest;
	TEST_ASSERT(Test_Exception,t.abstract_state()==Test_Run_Result::STATE_COMPLETE);
	TEST_ASSERT(Test_Exception,t.failure_count()==0);
	TEST_ASSERT(Test_Exception,t.invalidation_count()==0);
	TEST_ASSERT(Test_Exception,t.sec()==1);
	TEST_ASSERT(Test_Exception,t.usec()==1);
	TEST_ASSERT(Test_Exception,t.records().size()==2);
    }
}
;


////////////////////////////////////////////////////////////////////////////////

struct Empty_Trace_1sec_1usec_With_Carry
{
    static ::std::vector< ::diagnostics::Record> records()
    {
	using namespace diagnostics;
	
	::std::vector<Record> result;
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_ENTER,
				"empty_test_case_1sec_1usec_with_carry","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1001,1000*1000-1,"host"
#endif
				));
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_EXIT,
				"empty_test_case_1sec_1usec_with_carry","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,0,"host"
#endif
				));
	return result;
    }
    
    static void check(::diagnostics::unittest::Test_Run_Result const & t)
    {
	using namespace diagnostics;
	using namespace unittest;
	TEST_ASSERT(Test_Exception,t.abstract_state()==Test_Run_Result::STATE_COMPLETE);
	TEST_ASSERT(Test_Exception,t.failure_count()==0);
	TEST_ASSERT(Test_Exception,t.invalidation_count()==0);
	TEST_ASSERT(Test_Exception,t.sec()==1);
	TEST_ASSERT(Test_Exception,t.usec()==1);
	TEST_ASSERT(Test_Exception,t.records().size()==2);
    }
};


////////////////////////////////////////////////////////////////////////////////

struct Trace_With_One_Failure
{
    static ::std::vector< ::diagnostics::Record> records()
    {
	using namespace diagnostics;
	
	::std::vector<Record> result;
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_ENTER,
				"trace_with_one_failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1001,1000*1000-1,"host"
#endif
				));

	
	result.push_back(Record(LEVEL_TEST,
				TYPE_FAILED_ASSERTION,
				"failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,0,"host"
#endif
				));

	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_EXIT,
				"trace_with_one_failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,2,"host"
#endif
				));
	return result;
    }
    
    static void check(::diagnostics::unittest::Test_Run_Result const & t)
    {
	using namespace diagnostics;
	using namespace unittest;
	TEST_ASSERT(Test_Exception,t.abstract_state()==Test_Run_Result::STATE_COMPLETE);
	TEST_ASSERT(Test_Exception,t.failure_count()==1);
	TEST_ASSERT(Test_Exception,t.invalidation_count()==0);
	TEST_ASSERT(Test_Exception,t.sec()==1);
	TEST_ASSERT(Test_Exception,t.usec()==3);
	TEST_ASSERT(Test_Exception,t.records().size()==3);
    }
};

////////////////////////////////////////////////////////////////////////////////

struct Trace_With_One_Invalidation
{
    static ::std::vector< ::diagnostics::Record> records()
    {
	using namespace diagnostics;
	
	::std::vector<Record> result;
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_ENTER,
				"trace_with_one_failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1001,1000*1000-1,"host"
#endif
				));

	
	result.push_back(Record(LEVEL_TEST,
				TYPE_FAILED_CHECK,
				"invalidation_count","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,0,"host"
#endif
				));

	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_EXIT,
				"trace_with_one_failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,2,"host"
#endif
				));
	return result;
    }
    
    static void check(::diagnostics::unittest::Test_Run_Result const & t)
    {
	using namespace diagnostics;
	using namespace unittest;
	TEST_ASSERT(Test_Exception,t.abstract_state()==Test_Run_Result::STATE_COMPLETE);
	TEST_ASSERT(Test_Exception,t.failure_count()==0);
	TEST_ASSERT(Test_Exception,t.invalidation_count()==1);
	TEST_ASSERT(Test_Exception,t.sec()==1);
	TEST_ASSERT(Test_Exception,t.usec()==3);
	TEST_ASSERT(Test_Exception,t.records().size()==3);
    }
};


////////////////////////////////////////////////////////////////////////////////

struct Trace_With_One_Failed_Check
{
    static ::std::vector< ::diagnostics::Record> records()
    {
	using namespace diagnostics;
	
	::std::vector<Record> result;
	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_ENTER,
				"trace_with_one_failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1001,1000*1000-1,"host"
#endif
				));

	
	result.push_back(Record(LEVEL_AUDIT,
				TYPE_FAILED_CHECK,
				"failed check","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,0,"host"
#endif
				));

	
	result.push_back(Record(LEVEL_TEST,
				TYPE_TESTCASE_EXIT,
				"trace_with_one_failure","","base","file",1
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
				,10,100,1003,2,"host"
#endif
				));
	return result;
    }
    
    static void check(::diagnostics::unittest::Test_Run_Result const & t)
    {
	using namespace diagnostics;
	using namespace unittest;
	TEST_ASSERT(Test_Exception,t.abstract_state()==Test_Run_Result::STATE_COMPLETE);
	TEST_ASSERT(Test_Exception,t.failure_count()==0);
	TEST_ASSERT(Test_Exception,t.invalidation_count()==0);
	TEST_ASSERT(Test_Exception,t.sec()==1);
	TEST_ASSERT(Test_Exception,t.usec()==3);
	TEST_ASSERT(Test_Exception,t.records().size()==3);
    }
};


TESTING_NAMESPACE_END;


#endif
