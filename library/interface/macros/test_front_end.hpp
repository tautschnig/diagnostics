/**
 * @file diagnostics/marcos/test_front_end.hpp
 *
 * $Id: test_front_end.hpp,v 1.12 2003/06/09 23:21:33 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Macros for testing
 */
#ifndef DIAGNOSTICS__MACROS__TEST_FRONT_END_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__TEST_FRONT_END_HPP__INCLUDE_GUARD

#include <diagnostics/macros/check_annotation.hpp>
#include <diagnostics/macros/assert_annotation.hpp>
#include <diagnostics/macros/block_annotation.hpp>
#include <diagnostics/macros/invariance_annotation.hpp>
#include <diagnostics/macros/throwing_block_annotation.hpp>
#include <diagnostics/macros/exceptionless_block_annotation.hpp>

////////////////////////////////////////////////////////////////////////////////

// config

#ifndef TEST_BASE_EXCEPTION_TYPE
#  define TEST_BASE_EXCEPTION_TYPE ::diagnostics::Exception
#  include <diagnostics/exception.hpp>
#  define TEST_BASE_EXCEPTION_NAME(EX) (EX.name())
#  define TEST_BASE_EXCEPTION_WHAT(EX) (EX.what())
#endif

#ifndef TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY
#  define TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY 0
#endif


#ifndef TEST_FAILED_ASSERT_ACTION
#  define TEST_FAILED_ASSERT_ACTION(LEVEL,CUSTOM,NAME,WHAT) throw NAME(WHAT)
#endif


#ifndef TEST_FAILED_CHECK_ACTION
#  define TEST_FAILED_CHECK_ACTION(LEVEL,CUSTOM,NAME,WHAT) throw NAME(WHAT)
#endif


////////////////////////////////////////////////////////////////////////////////

// derived config


#if TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY == 1
#  include <diagnostics/unittest/test_exception.hpp>
#endif

#ifndef TEST_BASE_EXCEPTION_NAME
#  warning TEST_BASE_EXCEPTION_NAME not defined
#endif

#ifndef TEST_BASE_EXCEPTION_WHAT
#  warning TEST_BASE_EXCEPTION_WHAT not defined
#endif

////////////////////////////////////////////////////////////////////////////////

#define TEST_TRACE(NAME,WHAT) \
   DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_TEST, \
                        ::diagnostics::TYPE_TRACE,0,NAME,WHAT)
#define TEST_BINARY_TRACE(NAME,WHAT) \
   DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_TEST, \
                        ::diagnostics::TYPE_TRACE_BINARY,0,NAME,WHAT)


#define TEST_BLOCK_ENTER(NAME,WHAT)  \
  DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_TEST,\
                               ::diagnostics::TYPE_BLOCK_ENTER,\
                               ::diagnostics::TYPE_BLOCK_EXIT,\
                               0, \
                               NAME,\
                               WHAT)
#define TEST_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#define TEST_BLOCK_GUARD(NAME,WHAT) \
  DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_TEST,\
                               ::diagnostics::TYPE_BLOCK_ENTER,\
                               ::diagnostics::TYPE_BLOCK_EXIT,\
                               0, \
                               NAME,\
                               WHAT)

#define TEST_PROCEDURE_ENTER(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_TEST,\
                               ::diagnostics::TYPE_PROCEDURE_ENTER,\
                               ::diagnostics::TYPE_PROCEDURE_EXIT,\
                               0, \
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)
#define TEST_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#define TEST_PROCEDURE_GUARD(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_TEST,\
                               ::diagnostics::TYPE_PROCEDURE_ENTER,\
                               ::diagnostics::TYPE_PROCEDURE_EXIT,\
                               0, \
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)


#define TEST_METHOD_ENTER(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_TEST,\
                               ::diagnostics::TYPE_METHOD_ENTER,\
                               ::diagnostics::TYPE_METHOD_EXIT,\
                               0, \
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)
#define TEST_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#define TEST_METHOD_GUARD(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_TEST,\
                               ::diagnostics::TYPE_METHOD_ENTER,\
                               ::diagnostics::TYPE_METHOD_EXIT,\
                               0, \
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)


////////////////////////////////////////////////////////////////////////////////

#define TEST_ASSERT(NAME,COND) \
  DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_TEST,0, \
                          NAME,COND,#COND,TEST_FAILED_ASSERT_ACTION)
#define TEST_ASSERT1(NAME,COND,WHAT) \
  DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_TEST,0, \
                          NAME,COND,WHAT,TEST_FAILED_ASSERT_ACTION)
#define TEST_CHECK(NAME,COND) \
  DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_TEST,0, \
                         NAME,COND,#COND,TEST_FAILED_CHECK_ACTION)
#define TEST_CHECK1(NAME,COND,WHAT) \
  DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_TEST,0, \
                         NAME,COND,WHAT,TEST_FAILED_CHECK_ACTION)


#define TEST_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#define TEST_CLASS_INVARINACE_EXIT \
  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(::diagnostics::LEVEL_TEST,\
                                         TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                         TEST_BASE_EXCEPTION_TYPE,\
                                         TEST_BASE_EXCEPTION_NAME,\
                                         TEST_BASE_EXCEPTION_WHAT)

#define TEST_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#define TEST_EXCEPTIONLESS_BLOCK_EXIT \
  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_TEST,\
                                            0, \
                                            false,\
                                            TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                            TEST_BASE_EXCEPTION_TYPE,\
                                            TEST_BASE_EXCEPTION_NAME,\
                                            TEST_BASE_EXCEPTION_WHAT)


#define TEST_THROWING_BLOCK_ENTER       DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER

#define TEST_INTERNAL_THROWING_BLOCK_EXIT_TRUE true
#define TEST_INTERNAL_THROWING_BLOCK_EXIT_EMPTY(e) ""

#define TEST_THROWING_BLOCK_EXIT(EXCEP) \
  DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(::diagnostics::LEVEL_TEST,\
                                       0, \
                                       EXCEP,\
                                       TEST_INTERNAL_THROWING_BLOCK_EXIT_TRUE, \
                                       TEST_INTERNAL_THROWING_BLOCK_EXIT_EMPTY, \
                                       TEST_INTERNAL_THROWING_BLOCK_EXIT_EMPTY, \
                                       false,\
                                       TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                       TEST_BASE_EXCEPTION_TYPE,\
                                       TEST_BASE_EXCEPTION_NAME,\
                                       TEST_BASE_EXCEPTION_WHAT)

#define TEST_INTERNAL_THROWING_BLOCK_EXIT_CHECK_WHAT(WHAT) (TEST_BASE_EXCEPTION_WHAT(e)==WHAT)

#define TEST_THROWING_BLOCK_EXIT1(EXCEP,WHAT) \
          DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(::diagnostics::LEVEL_TEST,\
                                               0, \
                                               EXCEP,\
                                               TEST_INTERNAL_THROWING_BLOCK_EXIT_CHECK_WHAT(WHAT), \
                                               TEST_BASE_EXCEPTION_NAME, \
                                               TEST_BASE_EXCEPTION_WHAT, \
                                               false,\
                                               TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                               TEST_BASE_EXCEPTION_TYPE,\
                                               TEST_BASE_EXCEPTION_NAME,\
                                               TEST_BASE_EXCEPTION_WHAT)

#define TEST_THROWING_BLOCK_EXIT2(EXCEP,PRED) \
          DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(::diagnostics::LEVEL_TEST,\
                                               0, \
                                               EXCEP,\
                                               PRED, \
                                               TEST_BASE_EXCEPTION_NAME, \
                                               TEST_BASE_EXCEPTION_WHAT, \
                                               false,\
                                               TEST_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                               TEST_BASE_EXCEPTION_TYPE,\
                                               TEST_BASE_EXCEPTION_NAME,\
                                               TEST_BASE_EXCEPTION_WHAT)



#endif
