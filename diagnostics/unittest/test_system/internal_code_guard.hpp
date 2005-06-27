/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/internal_code_guard.hpp
 * @brief [LEVEL: pre-alpha] the macros @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER, @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT, @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER, @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT and @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_IS_NESTED.
 *
 * The macros @ref DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER and @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT allow to designate a
 * portion of code as internal to the test-system. They are
 * thread-safe, i.e., one thread might be in an internal-code, another
 * might be in a client code. 
 *
 * The macro @ref DIAGNOSTICS_UNITTEST_INTERNAL_CODE_IS_NESTED returns
 * a bool which is true iff the current thread is already in an
 * internal code segment.
 * 
 * Finally, the macros @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER and @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT allow to
 * designate code which should only be entered, iff @ref
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_IS_NESTED returns false and which
 * is internal. These macros exist for efficiency. 
 *
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER;
 * ...
 * DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT;
 *
 * is equivalent to 
 *
 * if(!DIAGNOSTICS_UNITTEST_INTERNAL_CODE_IS_NESTED) {
 *   DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
 *   ...
 *   DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
 * }
 *
 * $Id: internal_code_guard.hpp,v 1.12 2005/06/23 09:54:26 esdentem Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERNAL_CODE_GUARD__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERNAL_CODE_GUARD__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <diagnostics/frame/platform_config.hpp>

#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1
#  if DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1
#    include <ace/Synch.h>
#    include <ace/Singleton.h>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @class Internal_Code_Guard
 *
 * @brief This class is used by extensions of the test-environment to
 * determine whether they are called directly by client code or
 * whether it is called by some part of the test-environment.
 *
 * To do so, all entry points of the test-environment, which might be
 * called inside of a @ref Test_Case::run method must instaniate the
 * Internal_Code_Guard.
 *
 * The current entry-points are all loggers which are part of the
 * test-environment (wrapped by @ref Test_Logger_Wrapper) and the @ref
 * Test_Data interface presented to test-code (wrapped by @ref
 * Mutexed_Test_Data). These two entry points are thread-safe in the
 * following sense: Only one thread a time can go across the boarder
 * which is established by the @ref Logging_Facility, @ref
 * Logging_Config and by @ref Mutexed_Test_Data. The two logging
 * facades provide mutexing of the loggers two. Thus, it is ensured
 * that only a single thread can enter the backend of the
 * logging/test-environment. 
 */

struct Internal_Code_Guard 
    :  private ACE_Singleton<ACE_TSS<int>,ACE_Thread_Mutex>
{
    inline Internal_Code_Guard() 
    {
	++**instance();
    }
    
    inline ~Internal_Code_Guard() 
    {
	--**instance();
    }
    
    static inline bool is_in_internal_code() 
    {
	return **instance()!=0;
    }

    static inline int & nesting_level()
    {
	return **instance();
    }
};

class Decrease_Internal_Code_Guard_Nesting
{
    int & m_nesting;
public:
    inline explicit Decrease_Internal_Code_Guard_Nesting(int & nesting) 
	: m_nesting(nesting)
    {
    }

    inline ~Decrease_Internal_Code_Guard_Nesting()
    {
	--m_nesting;
    }
};

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#    define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER \
   do { \
     int & internal_code_guard_nesting(::diagnostics::unittest::internal::Internal_Code_Guard::nesting_level()); \
     if(internal_code_guard_nesting==0) { \
       ++internal_code_guard_nesting; \
       ::diagnostics::unittest::internal::Decrease_Internal_Code_Guard_Nesting \
                    decrease_internal_code_guard_nesting(internal_code_guard_nesting); { \
         ((void)0)
#    define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT } } } while(false)

#  endif // DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1

#else // DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

struct Internal_Code_Guard
{
    inline Internal_Code_Guard() 
    {
	++m_nesting_level;
    }
    
    inline ~Internal_Code_Guard() 
    {
	--m_nesting_level;
    }
    
    static inline bool is_in_internal_code() 
    {
	return m_nesting_level!=0;
    }

private:
    static int m_nesting_level;
};

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#  define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER \
   do { \
      if(!::diagnostics::unittest::internal::Internal_Code_Guard::is_in_internal_code()) {\
        ::diagnostics::unittest::internal::Internal_Code_Guard internal_code_guard; { \
         ((void)0)
#  define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT } } } while(false)

#endif // DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1 


#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER \
  do { ::diagnostics::unittest::internal::Internal_Code_Guard internal_code_guard; { ((void)0)
#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT } } while(false)

#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_IS_NESTED (::diagnostics::unittest::internal::Internal_Code_Guard::is_in_internal_code())

#endif
// vim:ts=4:sw=4
