/**
 * @file executables/unittest/test_test_run_result.cpp
 * @brief [LEVEL: alpha] testing @ref Test_Run_Result
 *
 * $Id: test_test_run_result.cpp,v 1.2 2003/04/23 01:20:43 christian Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/unittest/test_system/test_run_result.hpp>

#include "executables/util/record_vectors.hpp"

#include "library/source/util/to_string.hpp"

TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;


/**
 * @brief [PRO] fct/normal: all cstrs, assignment, comparision, with NO records
 */
void cstr_copy_assign_compare_recordless(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    typedef Test_Run_Result::Records_t Records_t;
    
    // default cstr
    Test_Run_Result r1;
    TEST_ASSERT(Test_Exception,r1.level()==LEVEL_TEST);
    TEST_ASSERT(Test_Exception,r1.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r1.failure_count()==0);
    TEST_ASSERT(Test_Exception,r1.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r1.records().size()==0);
    TEST_ASSERT(Test_Exception,test_data.compare("r1",to_string(r1)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,r1==r1);
    r1=r1;
    TEST_ASSERT(Test_Exception,r1.level()==LEVEL_TEST);
    TEST_ASSERT(Test_Exception,r1.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r1.failure_count()==0);
    TEST_ASSERT(Test_Exception,r1.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r1.records().size()==0);
    TEST_ASSERT(Test_Exception,test_data.compare("r1",to_string(r1)));

    // Test_Run_Result(Level_t)
    Test_Run_Result r2(LEVEL_PROD);
    TEST_ASSERT(Test_Exception,r2.level()==LEVEL_PROD);
    TEST_ASSERT(Test_Exception,r2.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r2.failure_count()==0);
    TEST_ASSERT(Test_Exception,r2.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r2.records().size()==0);
    TEST_ASSERT(Test_Exception,test_data.compare("r2",to_string(r2)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,r2==r2);
    r2=r2;
    TEST_ASSERT(Test_Exception,r2.level()==LEVEL_PROD);
    TEST_ASSERT(Test_Exception,r2.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r2.failure_count()==0);
    TEST_ASSERT(Test_Exception,r2.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r2.records().size()==0);
    TEST_ASSERT(Test_Exception,test_data.compare("r2",to_string(r2)));


    TEST_ASSERT(Test_Exception,r1!=r2);

    // Test_Run_Result(level,records)
    Test_Run_Result r3(LEVEL_PROD,Records_t());
    TEST_ASSERT(Test_Exception,r3.level()==LEVEL_PROD);
    TEST_ASSERT(Test_Exception,r3.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r3.failure_count()==0);
    TEST_ASSERT(Test_Exception,r3.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r3.records().size()==0);
    TEST_ASSERT(Test_Exception,test_data.compare("r3",to_string(r3)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,r3==r3);
    r3=r3;
    TEST_ASSERT(Test_Exception,r3.level()==LEVEL_PROD);
    TEST_ASSERT(Test_Exception,r3.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r3.failure_count()==0);
    TEST_ASSERT(Test_Exception,r3.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r3.records().size()==0);
    TEST_ASSERT(Test_Exception,test_data.compare("r3",to_string(r3)));


    TEST_ASSERT(Test_Exception,r1!=r3);
    TEST_ASSERT(Test_Exception,r2==r3);

    // copy constr
    Test_Run_Result r4(r3);
    TEST_ASSERT(Test_Exception,r4.level()==LEVEL_PROD);
    TEST_ASSERT(Test_Exception,r4.abstract_state()==Test_Run_Result::STATE_EMPTY);
    TEST_ASSERT(Test_Exception,r4.failure_count()==0);
    TEST_ASSERT(Test_Exception,r4.invalidation_count()==0);
    TEST_ASSERT(Test_Exception,r4.records().size()==0);
    TEST_ASSERT(Test_Exception,r4==r3);
    TEST_ASSERT(Test_Exception,test_data.compare("r3",to_string(r4)));

    // assign
    TEST_ASSERT(Test_Exception,r1!=r3);
    r1=r3;
    TEST_ASSERT(Test_Exception,r1==r3);
    TEST_ASSERT(Test_Exception,test_data.compare("r3",to_string(r1)));
}

/**
 * @brief [PRO] fct/normal: cstrs with records, assignment, comparision, with records
 */
void cstr_copy_assign_compare_with_records(Test_Data & test_data)
{
    using ::diagnostics::internal::to_string;
    typedef Test_Run_Result::Records_t Records_t;

    // Test_Run_Result(level,records)
    Test_Run_Result r0(LEVEL_PROD,Empty_Trace_1sec_1usec_No_Carry::records());
    TEST_ASSERT(Test_Exception,r0.level()==LEVEL_PROD);
    Empty_Trace_1sec_1usec_No_Carry::check(r0);
    TEST_ASSERT(Test_Exception,test_data.compare("r0",to_string(r0)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,r0==r0);
    r0=r0;
    TEST_ASSERT(Test_Exception,r0.level()==LEVEL_PROD);
    Empty_Trace_1sec_1usec_No_Carry::check(r0);
    TEST_ASSERT(Test_Exception,test_data.compare("r0",to_string(r0)));

    
    // Test_Run_Result(level,records)
    Test_Run_Result r1(LEVEL_DEBUG,Empty_Trace_0sec_0usec::records());
    TEST_ASSERT(Test_Exception,r1.level()==LEVEL_DEBUG);
    Empty_Trace_0sec_0usec::check(r1);
    TEST_ASSERT(Test_Exception,test_data.compare("r1",to_string(r1)));
    // self cmp and assign
    TEST_ASSERT(Test_Exception,r1==r1);
    r1=r1;
    TEST_ASSERT(Test_Exception,r1.level()==LEVEL_DEBUG);
    Empty_Trace_0sec_0usec::check(r1);
    TEST_ASSERT(Test_Exception,test_data.compare("r1",to_string(r1)));


    // copy constr
    Test_Run_Result r2(r1);
    TEST_ASSERT(Test_Exception,r2.level()==LEVEL_DEBUG);
    Empty_Trace_0sec_0usec::check(r2);
    TEST_ASSERT(Test_Exception,test_data.compare("r1",to_string(r2)));
    TEST_ASSERT(Test_Exception,r2==r2);


    // assign
    Test_Run_Result r3;
    r3=r2;
    TEST_ASSERT(Test_Exception,r2==r3);
    Empty_Trace_0sec_0usec::check(r3);
    TEST_ASSERT(Test_Exception,test_data.compare("r1",to_string(r3)));
    r3.level(LEVEL_AUDIT);


    // different level, same records...
    TEST_ASSERT(Test_Exception,r2.records()==r3.records());
    TEST_ASSERT(Test_Exception,r2.level()!=r3.level());
    TEST_ASSERT(Test_Exception,r2!=r3);
    
    // different level, different records...
    TEST_ASSERT(Test_Exception,r0.records()!=r1.records());
    TEST_ASSERT(Test_Exception,r0.level()!=r1.level());
    TEST_ASSERT(Test_Exception,r0!=r1);

    // same level, different records...
    r0.level(r1.level());
    TEST_ASSERT(Test_Exception,r0.records()!=r1.records());
    TEST_ASSERT(Test_Exception,r0.level()==r1.level());
    TEST_ASSERT(Test_Exception,r0!=r1);

    // assign
    r0.level(LEVEL_PROD);
    r3=r0;

    // equal...
    TEST_ASSERT(Test_Exception,r0==r3);
    TEST_ASSERT(Test_Exception,test_data.compare("r0",to_string(r3)));
    Empty_Trace_1sec_1usec_No_Carry::check(r3);
}


/**
 * @brief [PRO] fct/normal: correct traces and their evaluation 
 */
template<typename S>
struct Correct_Trace_Processing
{
    typedef Test_Run_Result::Records_t Records_t;

    void operator()(Test_Data & test_data) const
    {
	Records_t const records(S::records());
	{
	    Test_Run_Result result(LEVEL_PROD,records); 
	    TEST_ASSERT(Test_Exception,result.level()==LEVEL_PROD); 
	    S::check(result); 
	    TEST_ASSERT(Test_Exception,
			test_data.compare("result",
					  ::diagnostics::internal::to_string<Test_Run_Result>(result))); 
	}
	{
	    Test_Run_Result result(LEVEL_PROD); 
	    TEST_ASSERT(Test_Exception,result.level()==LEVEL_PROD); 
	    Records_t::const_iterator cur(records.begin());
	    Records_t::const_iterator const end(records.end());
	    for(;cur!=end;++cur) 
		result.add_record(*cur);
	    S::check(result); 
	    TEST_ASSERT(Test_Exception,
			test_data.compare("result",
					  ::diagnostics::internal::to_string<Test_Run_Result>(result))); 
	}
    }
};



//#define TESTCASE_TRACE(NAME) void NAME ## _Case(Test_Data & test_data) { 
//    using ::diagnostics::internal::to_string; 
//    Test_Run_Result result(LEVEL_PROD,NAME::records()); 
//    TEST_ASSERT(Test_Exception,result.level()==LEVEL_PROD); 
//    NAME::check(result); 
//    TEST_ASSERT(Test_Exception,test_data.compare(#NAME,to_string(result))); 
//    }
//    
//TESTCASE_TRACE(Empty_Trace_0sec_0usec);
//TESTCASE_TRACE(Empty_Trace_1sec_1usec_No_Carry);
//TESTCASE_TRACE(Empty_Trace_1sec_1usec_With_Carry);


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Test_Run_Result");
using namespace testing;
NORMAL_TEST_CASE(&cstr_copy_assign_compare_recordless,LEVEL_PROD);
NORMAL_TEST_CASE(&cstr_copy_assign_compare_with_records,LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Empty_Trace_0sec_0usec>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Empty_Trace_1sec_1usec_No_Carry>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Empty_Trace_1sec_1usec_With_Carry>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Trace_With_One_Failure>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Trace_With_One_Invalidation>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Trace_With_One_Failed_Check>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Trace_With_All_Level_Type_Combinations>(),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing<Trace_With_All_Level_Type_Combinations_Times_2>(),LEVEL_PROD);
TEST_SUITE_END;

