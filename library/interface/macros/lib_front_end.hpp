/**
 * @file diagnostics/marcos/lib_front_end.hpp
 *
 * $Id: lib_front_end.hpp,v 1.7 2003/06/09 23:21:32 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Conditional Macros for logging and debuging
 * specific for a library. This file is meant as a template -- copy
 * it, and replace LIB_ by XXX_ if your lib is named XXX. 
 */
#ifndef XXX__CONFIG__ANNOTATIONS__INCLUDE_GUARD
#define XXX__CONFIG__ANNOTATIONS__INCLUDE_GUARD

#include <diagnostics/macros/check_annotation.hpp>
#include <diagnostics/macros/assert_annotation.hpp>
#include <diagnostics/macros/block_annotation.hpp>
#include <diagnostics/macros/invariance_annotation.hpp>
#include <diagnostics/macros/exceptionless_block_annotation.hpp>

#ifndef XXX_DEBUG__LEVEL__
#  define XXX_DEBUG__LEVEL__ 2
#endif

#ifndef XXX_INLINE
#  if XXX_DEBUG__LEVEL__ == 0
#    define XXX_INLINE inline 
#  else
#    define XXX_INLINE 
#  endif
#endif


#ifndef XXX_BASE_EXCEPTION_TYPE
#  define XXX_BASE_EXCEPTION_TYPE ::diagnostics::Exception
#  include <diagnostics/exception.hpp>
#  define XXX_BASE_EXCEPTION_NAME(EX) (EX.name())
#  define XXX_BASE_EXCEPTION_WHAT(EX) (EX.what())
#endif

#ifndef XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY
#  define XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY 0
#endif

#ifndef XXX_FAILED_ASSERT_ACTION
#  define XXX_FAILED_ASSERT_ACTION(LEVEL,NAME,WHAT) throw NAME(WHAT)
#endif

#ifndef XXX_FAILED_CHECK_ACTION
#  define XXX_FAILED_CHECK_ACTION(LEVEL,NAME,WHAT) throw NAME(WHAT)
#endif

#ifndef XXX_CUSTOM_FIELD
#  define XXX_CUSTOM_FIELD 0
#endif 

////////////////////////////////////////////////////////////////////////////////

// derived config


#if XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY == 1
#  include <diagnostics/unittest/test_exception.hpp>
#endif

#ifndef XXX_BASE_EXCEPTION_NAME
#  warning XXX_BASE_EXCEPTION_NAME not defined
#endif

#ifndef XXX_BASE_EXCEPTION_WHAT
#  warning XXX_BASE_EXCEPTION_WHAT not defined
#endif

////////////////////////////////////////////////////////////////////////////////

// AUDIT

#if XXX_DEBUG__LEVEL__ > 1

#  define XXX_AUDIT_TRACE(NAME,WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_AUDIT,::diagnostics::TYPE_TRACE,XXX_CUSTOM_FIELD,NAME,WHAT)
#  define XXX_AUDIT_BINARY_TRACE(NAME,WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_AUDIT,::diagnostics::TYPE_TRACE_BINARY,XXX_CUSTOM_FIELD,NAME,WHAT)

#  define XXX_AUDIT_BLOCK_ENTER(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,XXX_CUSTOM_FIELD,NAME,WHAT)
#  define XXX_AUDIT_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_AUDIT_BLOCK_GUARD(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,XXX_CUSTOM_FIELD,NAME,WHAT)

#  define XXX_AUDIT_PROCEDURE_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)
#  define XXX_AUDIT_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_AUDIT_PROCEDURE_GUARD(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)

#  define XXX_AUDIT_METHOD_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)
#  define XXX_AUDIT_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_AUDIT_METHOD_GUARD(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)

#  define XXX_AUDIT_ASSERT(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_AUDIT,XXX_CUSTOM_FIELD,NAME,COND,#COND,XXX_FAILED_ASSERT_ACTION)
#  define XXX_AUDIT_ASSERT1(NAME,COND,WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_AUDIT,XXX_CUSTOM_FIELD,NAME,COND,WHAT,XXX_FAILED_ASSERT_ACTION)
#  define XXX_AUDIT_CHECK(NAME,COND) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_AUDIT,XXX_CUSTOM_FIELD,NAME,COND,#COND,XXX_FAILED_CHECK_ACTION)
#  define XXX_AUDIT_CHECK1(NAME,COND,WHAT) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_AUDIT,XXX_CUSTOM_FIELD,NAME,COND,WHAT,XXX_FAILED_CHECK_ACTION)

#  define XXX_AUDIT_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define XXX_AUDIT_CLASS_INVARINACE_EXIT  \
    DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(::diagnostics::LEVEL_AUDIT,\
                                           XXX_CUSTOM_FIELD, \
                                           XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                           XXX_BASE_EXCEPTION_TYPE,\
                                           XXX_BASE_EXCEPTION_NAME,\
                                           XXX_BASE_EXCEPTION_WHAT)

#  define XXX_AUDIT_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#  define XXX_AUDIT_EXCEPTIONLESS_BLOCK_EXIT  \
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_AUDIT,\
                                              XXX_CUSTOM_FIELD, \
                                              true,\
                                              XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                              XXX_BASE_EXCEPTION_TYPE,\
                                              XXX_BASE_EXCEPTION_NAME,\
                                              XXX_BASE_EXCEPTION_WHAT)

#else

#  define XXX_AUDIT_TRACE(NAME,WHAT)        ((void)0)
#  define XXX_AUDIT_BINARY_TRACE(NAME,WHAT) ((void)0)

#  define XXX_AUDIT_BLOCK_ENTER(NAME,WHAT) do {
#  define XXX_AUDIT_BLOCK_EXIT             } while(false)
#  define XXX_AUDIT_BLOCK_GUARD(NAME,WHAT) ((void)0)

#  define XXX_AUDIT_PROCEDURE_ENTER(WHAT) do {
#  define XXX_AUDIT_PROCEDURE_EXIT        } while(false)
#  define XXX_AUDIT_PROCEDURE_GUARD(WHAT) ((void)0)

#  define XXX_AUDIT_METHOD_ENTER(WHAT) do {
#  define XXX_AUDIT_METHOD_EXIT        } while(false)
#  define XXX_AUDIT_METHOD_GUARD(WHAT) ((void)0)

#  define XXX_AUDIT_ASSERT(NAME,COND)       ((void)0)
#  define XXX_AUDIT_ASSERT1(NAME,COND,WHAT) ((void)0)
#  define XXX_AUDIT_CHECK(NAME,COND)        ((void)0)
#  define XXX_AUDIT_CHECK1(NAME,COND,WHAT)  ((void)0)

#  define XXX_AUDIT_CLASS_INVARINACE_ENTER do {
#  define XXX_AUDIT_CLASS_INVARINACE_EXIT  } while(false)

#  define XXX_AUDIT_EXCEPTIONLESS_BLOCK_ENTER do {
#  define XXX_AUDIT_EXCEPTIONLESS_BLOCK_EXIT  } while(false)

#endif


////////////////////////////////////////////////////////////////////////////////

#if XXX_DEBUG__LEVEL__ > 0

#  define XXX_DEBUG_TRACE(NAME,WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_DEBUG,XXX_CUSTOM_FIELD,::diagnostics::TYPE_TRACE,NAME,WHAT)
#  define XXX_DEBUG_BINARY_TRACE(NAME,WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_DEBUG,XXX_CUSTOM_FIELD,::diagnostics::TYPE_TRACE_BINARY,NAME,WHAT)

#  define XXX_DEBUG_BLOCK_ENTER(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,XXX_CUSTOM_FIELD,NAME,WHAT)
#  define XXX_DEBUG_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_DEBUG_BLOCK_GUARD(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,XXX_CUSTOM_FIELD,NAME,WHAT)

#  define XXX_DEBUG_PROCEDURE_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)
#  define XXX_DEBUG_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_DEBUG_PROCEDURE_GUARD(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)

#  define XXX_DEBUG_METHOD_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)
#  define XXX_DEBUG_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_DEBUG_METHOD_GUARD(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)

#  define XXX_DEBUG_ASSERT(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_DEBUG,XXX_CUSTOM_FIELD,NAME,COND,#COND,XXX_FAILED_ASSERT_ACTION)
#  define XXX_DEBUG_ASSERT1(NAME,COND,WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_DEBUG,XXX_CUSTOM_FIELD,NAME,COND,WHAT,XXX_FAILED_ASSERT_ACTION)
#  define XXX_DEBUG_CHECK(NAME,COND) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_DEBUG,XXX_CUSTOM_FIELD,NAME,COND,#COND,XXX_FAILED_CHECK_ACTION)
#  define XXX_DEBUG_CHECK1(NAME,COND,WHAT) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_DEBUG,XXX_CUSTOM_FIELD,NAME,COND,WHAT,XXX_FAILED_CHECK_ACTION)

#  define XXX_DEBUG_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define XXX_DEBUG_CLASS_INVARINACE_EXIT  \
    DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(::diagnostics::LEVEL_DEBUG,\
                                           XXX_CUSTOM_FIELD, \
                                           XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                           XXX_BASE_EXCEPTION_TYPE,\
                                           XXX_BASE_EXCEPTION_NAME,\
                                           XXX_BASE_EXCEPTION_WHAT)

#  define XXX_DEBUG_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#  define XXX_DEBUG_EXCEPTIONLESS_BLOCK_EXIT \
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_DEBUG,\
                                              XXX_CUSTOM_FIELD, \
                                              true,\
                                              XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                              XXX_BASE_EXCEPTION_TYPE,\
                                              XXX_BASE_EXCEPTION_NAME,\
                                              XXX_BASE_EXCEPTION_WHAT)

#else

#  define XXX_DEBUG_TRACE(NAME,WHAT)        ((void)0)
#  define XXX_DEBUG_BINARY_TRACE(NAME,WHAT) ((void)0)

#  define XXX_DEBUG_BLOCK_ENTER(NAME,WHAT) do {
#  define XXX_DEBUG_BLOCK_EXIT             } while(false)
#  define XXX_DEBUG_BLOCK_GUARD(NAME,WHAT) ((void)0)

#  define XXX_DEBUG_PROCEDURE_ENTER(WHAT) do {
#  define XXX_DEBUG_PROCEDURE_EXIT        } while(false)
#  define XXX_DEBUG_PROCEDURE_GUARD(WHAT) ((void)0)

#  define XXX_DEBUG_METHOD_ENTER(WHAT) do {
#  define XXX_DEBUG_METHOD_EXIT        } while(false)
#  define XXX_DEBUG_METHOD_GUARD(WHAT) ((void)0)

#  define XXX_DEBUG_ASSERT(NAME,COND)       ((void)0)
#  define XXX_DEBUG_ASSERT1(NAME,COND,WHAT) ((void)0)
#  define XXX_DEBUG_CHECK(NAME,COND)        ((void)0)
#  define XXX_DEBUG_CHECK1(NAME,COND,WHAT)  ((void)0)

#  define XXX_DEBUG_CLASS_INVARINACE_ENTER do {
#  define XXX_DEBUG_CLASS_INVARINACE_EXIT  } while(false)

#  define XXX_DEBUG_EXCEPTIONLESS_BLOCK_ENTER do {
#  define XXX_DEBUG_EXCEPTIONLESS_BLOCK_EXIT  } while(false)

#endif


////////////////////////////////////////////////////////////////////////////////


#  define XXX_PROD_TRACE(NAME,WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_TRACE,XXX_CUSTOM_FIELD,NAME,WHAT)
#  define XXX_PROD_BINARY_TRACE(NAME,WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_TRACE_BINARY,XXX_CUSTOM_FIELD,NAME,WHAT)

#  define XXX_PROD_BLOCK_ENTER(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,XXX_CUSTOM_FIELD,NAME,WHAT)
#  define XXX_PROD_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_PROD_BLOCK_GUARD(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,XXX_CUSTOM_FIELD,NAME,WHAT)

#  define XXX_PROD_PROCEDURE_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)
#  define XXX_PROD_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_PROD_PROCEDURE_GUARD(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)

#  define XXX_PROD_METHOD_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)
#  define XXX_PROD_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define XXX_PROD_METHOD_GUARD(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,XXX_CUSTOM_FIELD, \
                                 DIAGNOSTICS_FUNC_NAME,WHAT)

#  define XXX_PROD_ASSERT(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_PROD,XXX_CUSTOM_FIELD,NAME,COND,#COND,XXX_FAILED_ASSERT_ACTION)
#  define XXX_PROD_ASSERT1(NAME,COND,WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_PROD,XXX_CUSTOM_FIELD,NAME,COND,WHAT,XXX_FAILED_ASSERT_ACTION)

#  define XXX_PROD_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define XXX_PROD_CLASS_INVARINACE_EXIT \
    DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(::diagnostics::LEVEL_PROD,\
                                           XXX_CUSTOM_FIELD, \
                                           XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                           XXX_BASE_EXCEPTION_TYPE,\
                                           XXX_BASE_EXCEPTION_NAME,\
                                           XXX_BASE_EXCEPTION_WHAT)

#  define XXX_PROD_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#  define XXX_PROD_EXCEPTIONLESS_BLOCK_EXIT \
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_PROD,\
                                              XXX_CUSTOM_FIELD, \
                                              true,\
                                              XXX_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                              XXX_BASE_EXCEPTION_TYPE,\
                                              XXX_BASE_EXCEPTION_NAME,\
                                              XXX_BASE_EXCEPTION_WHAT)

#if XXX_PROD__LEVEL__ > 0

#  define XXX_PROD_CHECK(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_PROD,XXX_CUSTOM_FIELD,NAME,COND,#COND,XXX_FAILED_ASSERT_ACTION)
#  define XXX_PROD_CHECK1(NAME,COND,WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_PROD,XXX_CUSTOM_FIELD,NAME,COND,WHAT,XXX_FAILED_ASSERT_ACTION)

#else

#  define XXX_PROD_CHECK(NAME,COND)       do { if(!(COND)) XXX_FAILED_CHECK_ACTION(LEVEL,XXX_CUSTOM_FIELD,NAME,#COND); } while(false)
#  define XXX_PROD_CHECK1(NAME,COND,WHAT) do { if(!(COND)) XXX_FAILED_CHECK_ACTION(LEVEL,XXX_CUSTOM_FIELD,NAME,WHAT); } while(false)

#endif


#endif
