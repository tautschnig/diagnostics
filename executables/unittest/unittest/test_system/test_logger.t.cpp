/**
 * @file executables/unittest/unittest/test_system/test_logger.t.cpp
 * @brief [LEVEL: alpha] testing @ref Test_Logger
 *
 * $Id: test_logger.t.cpp,v 1.4 2003/04/24 16:57:07 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @todo add cases
 */
#include <diagnostics/unittest.hpp>

#include "library/source/unittest/test_system/test_logger.hpp"

#include "executables/util/record_vectors.hpp"

#include <sstream>
TESTING_NAMESPACE_BEGIN;
using namespace diagnostics;
using namespace unittest;

/**
 * @brief [PRO] fct/normal: correct traces and their evaluation. Note
 * that this test is only checking with traces that contain a single
 * execution.
 *
 * Logs the Records of m_record_vector->records() pice by
 * pice. Checks, whether the final result is correct
 * (m_record_vector->check), and whether the recrods after
 * TYPE_TESTCASE_EXIT are ignored, whether STATE_ACTIVE and
 * STATE_PASSIVE are switched in the right way.
 *
 */
class Correct_Trace_Processing
{
    Record_Vector * const m_record_vector;
public:
    typedef Test_Run_Result::Records_t Records_t;
    typedef Records_t::const_iterator Const_Iterator_t;

    Correct_Trace_Processing(Record_Vector * const r)
	: m_record_vector(r)
    {
    }

    Correct_Trace_Processing(Correct_Trace_Processing const & other)
	: m_record_vector(other.m_record_vector->clone())
    {
    }
    
    ~Correct_Trace_Processing()
    {
	delete m_record_vector;
    }

    void operator()(Test_Data & test_data) const
    {
	Records_t const records(m_record_vector->records());
	feed(records,test_data);
    }

private:
    void feed(Records_t const & orig,Test_Data & test_data) const
    {
	Test_Logger::Test_Run_Results_t results;
	Test_Logger logger(LEVEL_AUDIT,results);
	
	// passive?
	check_passive(logger);
	
	// do a manual copy just leaving out the last record
	Const_Iterator_t cur(orig.begin());
	Const_Iterator_t const end(orig.end()-1);
	for(;cur!=end;++cur) {
	    logger.log(*cur);
	    // check incomplete state
	    TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_ACTIVE); 
	}
	// add last (check for completion (if complete) is in cmp_records_and_completion... by m_record_vector->check)
	logger.log(*cur);

	// check the records iteself, the derived variables and the build-level
	cmp_records(orig,results[0].records());
	m_record_vector->check(results[0],true);
	TEST_ASSERT(Test_Exception,results[0].level()==LEVEL_AUDIT);

	// passive again?
	check_passive(logger);

	// check the records iteself, the derived variables and the build-level again
	cmp_records(orig,results[0].records());
	m_record_vector->check(results[0],true); 
	TEST_ASSERT(Test_Exception,results[0].level()==LEVEL_AUDIT);

	// close and check whether the one result is there
	logger.close();
	TEST_ASSERT(Test_Exception,results.size()==1);

	// check the records iteself, the derived variables and the build-level again
	cmp_records(orig,results[0].records());
	m_record_vector->check(results[0],true); 
	TEST_ASSERT(Test_Exception,results[0].level()==LEVEL_AUDIT);
    }

    void cmp_records(Records_t const & orig,
		     Records_t const & copy) const;

    void check_passive(Test_Logger & logger) const;
    
};

void Correct_Trace_Processing::cmp_records(Records_t const & orig,
					   Records_t const & copy) const
{
    Const_Iterator_t cur(orig.begin());
    Const_Iterator_t const end(orig.end());
    Const_Iterator_t cur2(copy.begin());
    Const_Iterator_t const end2(copy.end());
    for(;cur!=end;++cur) {
	if(cur->type()==TYPE_LOG_OPEN) continue;
	if(cur->type()==TYPE_LOG_CLOSE) continue;
	if(cur->level()==LEVEL_TEST || cur->type()==TYPE_FAILED_ASSERTION) 
	    TEST_ASSERT(Test_Exception,*cur==*cur2++);
    }
    TEST_ASSERT(Test_Exception,cur2==end2);
}

void Correct_Trace_Processing::check_passive(Test_Logger & logger) const
{
#define CHECK_PASSIVE_LOGGING_I(TYPE) \
	logger.log(CSTR_RECORD("ignored",LEVEL_PROD,TYPE)); \
        TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_PASSIVE) \
	logger.log(CSTR_RECORD("ignored",LEVEL_DEBUG,TYPE)); \
        TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_PASSIVE) \
	logger.log(CSTR_RECORD("ignored",LEVEL_AUDIT,TYPE)); \
        TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_PASSIVE) \
	logger.log(CSTR_RECORD("ignored",LEVEL_TEST,TYPE)); \
        TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_PASSIVE)

#define CHECK_PASSIVE_LOGGING \
        CHECK_PASSIVE_LOGGING_I(TYPE_BLOCK_ENTER); \
        CHECK_PASSIVE_LOGGING_I(TYPE_BLOCK_EXIT); \
        CHECK_PASSIVE_LOGGING_I(TYPE_PROCEDURE_ENTER); \
        CHECK_PASSIVE_LOGGING_I(TYPE_PROCEDURE_EXIT); \
        CHECK_PASSIVE_LOGGING_I(TYPE_METHOD_ENTER); \
        CHECK_PASSIVE_LOGGING_I(TYPE_METHOD_EXIT); \
        CHECK_PASSIVE_LOGGING_I(TYPE_TRACE); \
        CHECK_PASSIVE_LOGGING_I(TYPE_TRACE_BINARY); \
        CHECK_PASSIVE_LOGGING_I(TYPE_FAILED_CHECK); \
        CHECK_PASSIVE_LOGGING_I(TYPE_UNEXPECTED_EXCEPTION); \
        CHECK_PASSIVE_LOGGING_I(TYPE_WRONG_EXCEPTION); \
        CHECK_PASSIVE_LOGGING_I(TYPE_MISSING_EXCEPTION); \
        CHECK_PASSIVE_LOGGING_I(TYPE_LOG_OPEN); \
	CHECK_PASSIVE_LOGGING_I(TYPE_LOG_CLOSE); \
        CHECK_PASSIVE_LOGGING_I(TYPE_TESTCASE_EXIT);

    // passive?
    TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_PASSIVE); 
    // check the passive behavior
    CHECK_PASSIVE_LOGGING;
    // still passive?
    TEST_ASSERT(Test_Exception,logger.abstract_state()==Test_Logger::STATE_PASSIVE);

#undef CHECK_PASSIVE_LOGGING
#undef CHECK_PASSIVE_LOGGING_I
}


TESTING_NAMESPACE_END;


TEST_SUITE_BEGIN("Test_Logger");
using namespace testing;
NORMAL_TEST_CASE(Correct_Trace_Processing(new Empty_Trace_0sec_0usec()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Empty_Trace_1sec_1usec_No_Carry()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Empty_Trace_1sec_1usec_With_Carry()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Trace_With_One_Failure()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Trace_With_One_Invalidation()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Trace_With_One_Failed_Check()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Trace_With_All_Level_Type_Combinations()),LEVEL_PROD);
NORMAL_TEST_CASE(Correct_Trace_Processing(new Trace_With_All_Level_Type_Combinations_Times_2()),LEVEL_PROD);

//NORMAL_TEST_CASE(&dump_simple_test_suite,LEVEL_PROD);
//ABNORMAL_TEST_CASE(Incorrect_Trace_Processing<Trace_With_Two_Test_Case_Enter_Msgs>(),LEVEL_PROD);
TEST_SUITE_END;

