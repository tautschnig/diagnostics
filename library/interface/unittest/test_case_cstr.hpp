/**
 * @file 
 * $Id: test_case_cstr.hpp,v 1.1 2003/04/20 11:15:59 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Macros to construct Test_Cases
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_CASE_CSTR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CASE_CSTR_HPP__INCLUDE_GUARD

#include <diagnostics/configuration.hpp>
#include <diagnostics/unittest/func_test_case.hpp>
#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/local_test_system.hpp>

#define TEST_SUITE_BEGIN(NAME)\
DIAGNOSTICS_NAMESPACE_BEGIN; \
void Logging_Config::set_initial_logger(::std::vector<Logger *> & loggers) \
{ \
  loggers.push_back(new File_Logger(".diagnostic.log")); \
} \
DIAGNOSTICS_NAMESPACE_END;\
\
int main(int argc,char ** argv) \
   { \
   ::diagnostics::Logging_Config::init(); \
   ::diagnostics::unittest::Test_Suite* fct_test_suite=     new ::diagnostics::unittest::Test_Suite("fct"); \
   ::diagnostics::unittest::Test_Suite* normal_test_suite=  new ::diagnostics::unittest::Test_Suite("normal"); \
   ::diagnostics::unittest::Test_Suite* abnormal_test_suite=new ::diagnostics::unittest::Test_Suite("abnormal"); \
   ::diagnostics::unittest::Test_Suite* nonfct_test_suite=  new ::diagnostics::unittest::Test_Suite("nonfct"); \
   ::diagnostics::unittest::Test_Suite* test_suite=         new ::diagnostics::unittest::Test_Suite(NAME);


#define NORMAL_TEST_CASE(FUNC,LEVEL)  \
  normal_test_suite->add(::diagnostics::unittest::create_func_test_case(&(FUNC),#FUNC,3,true,\
  (LEVEL)==level_prod,(LEVEL)!=level_audit,true))
#define ABNORMAL_TEST_CASE(FUNC,LEVEL) \
  abnormal_test_suite->add(::diagnostics::unittest::create_func_test_case(&(FUNC),#FUNC,3,true,\
  (LEVEL)==level_prod,(LEVEL)!=level_audit,true))
#define NONFCT_TEST_CASE(FUNC,TIMEOUT) \
  nonfct_test_suite->add(::diagnostics::unittest::create_func_test_case(&(FUNC),#FUNC,(TIMEOUT),true,\
  true,false,false))

#define TEST_SUITE_END \
   fct_test_suite->add(normal_test_suite); \
   fct_test_suite->add(abnormal_test_suite); \
   test_suite->add(fct_test_suite); \
   test_suite->add(nonfct_test_suite);\
   ::diagnostics::unittest::Local_Test_System test_system(argc,argv,"test_data","result.log"); \
   test_system.add(test_suite); \
   test_system.run(); \
   return 0; \
   }



#endif
