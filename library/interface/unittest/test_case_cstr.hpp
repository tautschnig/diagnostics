/**
 * @file diagnostics/unittest/test_case_cstr.hpp
 *
 * @brief [LEVEL: pre-alpha] Macros to construct Test_Suites. 
 *
 * $Id: test_case_cstr.hpp,v 1.17 2003/05/07 22:51:23 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * This files contains the macros to construct a standard @ref
 * Test_Suite of name NAME. Such a Test_Suite consists of
 *
 * @arg NAME/fct/normal Test_Suite which contains those Test_Cases
 * which test for the indented usage. A @ref Test_Case is added to
 * this suite with the macro @ref TEST_NORMAL_CASE.
 *
 * @arg NAME/fct/abnormal Test_Suite which contains those
 * Test_Cases which test for invalid usage. A @ref Test_Case is added
 * to this suite with the macro @ref TEST_ABNORMAL_CASE.
 *
 * @arg NAME/nonfct Test_Suite which contains non-functional test
 * such as performance evaluations. A @ref Test_Case is added to this
 * suite with the macro @ref TEST_NONFCT_CASE.
 *
 * Test_Cases in NAME/fct/ can be placed at @ref LEVEL_PROD, @ref
 * LEVEL_DEBUG or @ref LEVEL_AUDIT. A test which is placed at
 * LEVEL_PROD is also placed at the two other levels. A test at
 * LEVEL_DEBUG is also placed LEVEL_AUDIT. A Test_Case in NAME/nonfct/
 * will be only placed in LEVEL_PROD.
 *
 * Please read the documentation of @ref Level_t for a description of
 * the different build-levels.
 *
 * A test suite is consists of a definition of test code in terms
 * procedure with the signature void ()(Test_Data &) or classes with a
 * corresponding void operator()(Test_Data &) const. These procedures
 * and and the instances of these classes are placed in the Test_Suite
 * with one of the macros TEST_NORMAL_CASE, TEST_ABNORMAL_CASE,
 * TEST_NONFCT_CASE. 
 *
 * The beginning of the main function is provided by TEST_SUITE_BEGIN
 * and the matching tail of the main function is provided by
 * TEST_SUITE_END. If these two macros are used, a @ref File_Logger is
 * set up, which writes into .diagnostic.log and a @ref
 * Local_Test_System is instiated with the default parameters test.dat
 * and result.log. Controll is finally given to Local_Test_System.run().
 *
 * The following is a brief example for a Test_Suite constructed with
 * these macros.
 * @include test_case_cstr_example.cpp
 *
 * @attention There can only one Test_Suite constructed this way per
 * executable.
 *
 * @test library/interface/unittest/test_case_cstr.t.cpp
 *
 * @todo comment and test impl testsuite
 * @todo split the main function and the testsuite construction
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_CASE_CSTR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CASE_CSTR_HPP__INCLUDE_GUARD

#include <diagnostics/configuration.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <diagnostics/unittest/testing_namespaces.hpp>
#include <diagnostics/unittest/func_test_case.hpp>
#include <diagnostics/unittest/test_suite.hpp>

#include <diagnostics/unittest/local_test_system.hpp>
#include <diagnostics/unittest/test_exception.hpp>

/**
 * @brief Builds the @ref Test_Suite to be used. 
 *
 * This is an internal macro, used by @ref TEST_SUITE_BEGIN. However,
 * it is used by the module test test_test_case_cstr.cpp. This test
 * depends on the details of this macro. 
 */
#define TEST_INTERNAL_BUILD_TEST_SYSTEM(NAME) \
   ::diagnostics::unittest::Test_Suite* fct_test_suite=     new ::diagnostics::unittest::Test_Suite("fct"); \
   ::diagnostics::unittest::Test_Suite* normal_test_suite=  new ::diagnostics::unittest::Test_Suite("normal"); \
   ::diagnostics::unittest::Test_Suite* abnormal_test_suite=new ::diagnostics::unittest::Test_Suite("abnormal"); \
   ::diagnostics::unittest::Test_Suite* nonfct_test_suite=  new ::diagnostics::unittest::Test_Suite("nonfct"); \
   ::diagnostics::unittest::Test_Suite* impl_test_suite=    new ::diagnostics::unittest::Test_Suite("impl"); \
   ::diagnostics::unittest::Test_Suite* test_suite=         new ::diagnostics::unittest::Test_Suite(NAME); \
   fct_test_suite->add(normal_test_suite); \
   fct_test_suite->add(abnormal_test_suite); \
   test_suite->add(fct_test_suite); \
   test_suite->add(nonfct_test_suite); \
   test_suite->add(impl_test_suite) 

#define TEST_INTERNAL_TO_STRING(A) TEST_INTERNAL_TO_STRING_1(A)
#define TEST_INTERNAL_TO_STRING_1(A) #A

/**
 * @brief Building a Standard @ref Test_Suite.
 *
 * Used to build a @ref Test_Suite which contains up the @ref
 * Test_Suite @a /NAME/fct, @a /NAME/fct/normal, @a
 * /NAME/fct/abnormal, @a /NAME/nonfct and @a /NAME/impl_test_suite.
 * This @ref Test_Suite will be returned by TEST_SUITE_END -- where
 * NAME the name of the root Test_Suite.
 */
#define TEST_SUITE_BEGIN \
::diagnostics::unittest::Test_Suite* build_test_suite() \
{ \
   TEST_INTERNAL_BUILD_TEST_SYSTEM(TEST_INTERNAL_TO_STRING(TEST_COMPONENT_NAME)); \
   using namespace :: TEST_COMPONENT_NAMESPACE; \
   using namespace :: TEST_COMPONENT_NAMESPACE :: TEST_NAMESPACE; \
   using namespace :: TEST_COMPONENT_NAMESPACE :: TEST_NAMESPACE :: TEST_COMPONENT_TEST_NAMESPACE

#define TEST_SUITE_END \
   return test_suite; \
}

DIAGNOSTICS_NAMESPACE_BEGIN; 
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @name Helper Functions for the adding macros
 *
 * The reason for introducing them is to enforce correct typing... 
 * @{
 */
template<typename FUNC>
inline void fct_test_case_add(FUNC const & func, 
			      ::std::string const & name,
			      int const timeout, 
			      bool const rerunable,
			      Level_t const min_level, 
			      Test_Suite * suite)
{
    suite->add(create_func_test_case<FUNC>(func,name,timeout,rerunable,
					   min_level==LEVEL_PROD,
					   min_level!=LEVEL_AUDIT,
					   true));
}

template<typename FUNC>
inline void nonfct_test_case_add(FUNC const & func, 
				 ::std::string const & name,
				 int const timeout, 
				 bool const rerunable,
				 Test_Suite * suite)
{
    suite->add(create_func_test_case<FUNC>(func,name,timeout,rerunable,
					   true,
					   false,
					   false));
}
// @}
INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

/**
 * @brief Adds a @ref Test_Case which tests for normal usage 
 *
 * The name of Test_Case is set to #FUNC (a leading '&' is removed),
 * and its timeout is set to 3 seconds.  It is added to the @ref
 * Test_Suite NAME/fct/normal.
 *
 * @param FUNC a procedure or object with the signature void operator()(@ref Test_Data & test_data) const
 * @param LEVEL the lowest build @ref Level_t which this @ref Test_Case is valid for
 */
// braces around FUNC lead to a parse error of gcc-2.95 in the context of templated objects
#define TEST_NORMAL_CASE(FUNC,LEVEL)  \
    ::diagnostics::unittest::internal::fct_test_case_add(FUNC,(#FUNC[0]=='&' ? #FUNC + 1 : #FUNC),3,true,::diagnostics::LEVEL,normal_test_suite)

#define TEST_NORMAL_CASE1(FUNC,LEVEL,TIMEOUT,RERUNABLE)  \
    ::diagnostics::unittest::internal::fct_test_case_add(FUNC,(#FUNC[0]=='&' ? #FUNC + 1 : #FUNC),\
                                                         TIMEOUT,RERUNABLE,::diagnostics::LEVEL,normal_test_suite)


/**
 * @brief Adds a @ref Test_Case which tests for invalid usage 
 *
 * The name of Test_Case is set to #FUNC (a leading '&' is removed),
 * and its timeout is set to 3 seconds.  It is added to the @ref
 * Test_Suite NAME/fct/abnormal.
 *
 * @param FUNC a procedure or object with the signature void operator()(@ref Test_Data & test_data) const
 * @param LEVEL the lowest build @ref Level_t which this @ref Test_Case is valid for
 */
#define TEST_ABNORMAL_CASE(FUNC,LEVEL) \
  ::diagnostics::unittest::internal::fct_test_case_add(FUNC,(#FUNC[0]=='&' ? #FUNC + 1 : #FUNC),3,true,::diagnostics::LEVEL,abnormal_test_suite)

/**
 * @brief Adds a @ref Test_Case which test nonfunctional properties 
 *
 * The name of Test_Case is set to #FUNC (a leading '&' is removed),
 * and it is only placed into @ref LEVEL_PROD.  It is added to the
 * @ref Test_Suite NAME/nonfct.
 *
 * @param FUNC a procedure or object with the signature void operator()(@ref Test_Data & test_data) const
 * @param TIMEOUT the timeout of the @ref Test_Case in seconds
 */
#define TEST_NONFCT_CASE(FUNC,TIMEOUT) \
  ::diagnostics::unittest::internal::nonfct_test_case_add((FUNC),(#FUNC[0]=='&' ? #FUNC + 1 : #FUNC),(TIMEOUT),true,nonfct_test_suite)

/**
 * @brief Adds a @ref Test_Case which test implementation details. 
 *
 * The name of Test_Case is set to #FUNC (a leading '&' is removed),
 * and it is only placed into @ref LEVEL_PROD.  It is added to the
 * @ref Test_Suite NAME/impl. The timeout is set to 3sec.
 *
 * @param FUNC a procedure or object with the signature void operator()(@ref Test_Data & test_data) const
 */
#define TEST_IMPL_CASE(FUNC) \
  ::diagnostics::unittest::internal::fct_test_case_add((FUNC),(#FUNC[0]=='&' ? #FUNC + 1 : #FUNC),3,true,::diagnostics::LEVEL_PROD,impl_test_suite)


/**
 * @brief starts the test environment
 *
 * Provides @ref set_initial_loggers and contains a main function
 * which submits the result of build_test_suite() into a @ref
 * Local_Test_System. Then controll is passed to @ref
 * Local_Test_System::run.
 */

#define TEST_SUITE_RUN \
DIAGNOSTICS_NAMESPACE_BEGIN; \
void set_initial_loggers(::std::vector<Logger *> & loggers) \
{ \
  loggers.push_back(new File_Logger("test/diagnostic.log")); \
} \
DIAGNOSTICS_NAMESPACE_END;\
\
int main(int argc,char ** argv) \
try \
   { \
   ::diagnostics::unittest::Local_Test_System test_system(static_cast< ::diagnostics::Level_t>(DEBUG__LEVEL__), \
                                                          argc,argv,"test/test.dat","test/result.log"); \
   test_system.add(build_test_suite()); \
   test_system.run(); \
   return 0; \
   } \
catch(::diagnostics::unittest::Test_System_Exception & e) \
{ \
   ::std::cerr << "An Error occurred -- caught Test_System_Exception with what '" \
               << e.what() \
               << "'" << ::std::endl; \
}\
catch(...) \
{ \
   ::std::cerr << "An Error occurred -- caught an unknown exception" << ::std::endl; \
}


#endif
