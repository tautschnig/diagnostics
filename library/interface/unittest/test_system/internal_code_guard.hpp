/**
 * @file diagnostics/unittest/test_system/internal_code_guard.hpp
 * @brief [LEVEL: pre-alpha] class @ref Internal_Code_Guard
 *
 * $Id: internal_code_guard.hpp,v 1.6 2003/05/22 13:36:03 christian Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERNAL_CODE_GUARD__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERNAL_CODE_GUARD__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <diagnostics/frame/config.hpp>

#if DIAGNOSTICS_USE_ACE == 1
#  include <ace/Synch.h>
#  include <ace/Singleton.h>
#endif

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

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


#if DIAGNOSTICS_USE_ACE == 1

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
};

#else 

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

#endif

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER do { ::diagnostics::unittest::Internal_Code_Guard internal_code_guard; { ((void)0)
#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT } } while(false)

#endif
