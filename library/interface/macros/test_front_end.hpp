#ifndef DIAGNOSTICS__MACROS__TEST_FRONT_END_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__TEST_FRONT_END_HPP__INCLUDE_GUARD

#include <diagnostics/macros/base.hpp>

#define TEST_TRACE(NAME,WHAT)        DIAGNOSTICS_BASE_LOG(level_test,type_trace,NAME,WHAT)
#define TEST_BINARY_TRACE(NAME,WHAT) DIAGNOSTICS_BASE_LOG(level_test,type_trace_binary,NAME,WHAT)

#define TEST_BLOCK_ENTER(NAME,WHAT)  \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_test,\
                               type_block_enter,\
                               type_block_exit,\
                               NAME,\
                               WHAT)
#define TEST_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#define TEST_PROCEDURE_ENTER(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_test,\
                               type_procedure_enter,\
                               type_procedure_exit,\
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)
#define TEST_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#define TEST_METHOD_ENTER(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_test,\
                               type_method_enter,\
                               type_method_exit,\
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)
#define TEST_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#define TEST_ASSERT(NAME,COND)       DIAGNOSTICS_BASE_ASSERT(level_test,NAME,COND)
#define TEST_ASSERT1(NAME,COND,WHAT) DIAGNOSTICS_BASE_ASSERT1(level_test,NAME,COND,WHAT)

#define TEST_CHECK(NAME,COND)       DIAGNOSTICS_BASE_CHECK(level_test,NAME,COND)
#define TEST_CHECK1(NAME,COND,WHAT) DIAGNOSTICS_BASE_CHECK1(level_test,NAME,COND,WHAT)

#define TEST_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#define TEST_CLASS_INVARINACE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#define TESTCASE_ENTER(NAME) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_test,\
                               type_testcase_enter,\
                               type_testcase_exit,\
                               NAME,\
                               "")
#define TESTCASE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT


#define TEST_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER(level_test)
#define TEST_EXCEPTIONLESS_BLOCK_EXIT   DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(level_test,false)

#define TEST_THROWING_BLOCK_ENTER       DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER(level_test)
#define TEST_THROWING_BLOCK_EXIT(EXCEP) DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(level_test,EXCEP,false)

#endif
