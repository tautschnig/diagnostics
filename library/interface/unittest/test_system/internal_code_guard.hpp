/**
 * @file diagnostics/unittest/test_system/internal_code_guard.hpp
 * @brief [LEVEL: pre-alpha] class @ref Internal_Code_Guard
 *
 * $Id: internal_code_guard.hpp,v 1.4 2003/05/21 17:11:08 christian Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERNAL_CODE_GUARD__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__INTERNAL_CODE_GUARD__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Internal_Code_Guard
 *
 * @brief This class is used by extensions of the test-environment to
 * determine whether the currently executed code is called directly by
 * client code or whether it is called by some part of the
 * test-environment.
 *
 * To do so, all entry points of the test-environment, which might be
 * called inside of a @ref Test_Case::run method must instaniate the
 * Internal_Code_Guard.
 *
 * Please note that this feature is experimental. It will
 * be used to implement a memory leak detection feature -- and might
 * find other, probably resource-management related applications. 
 * 
 * @attention However, this feature provides zero
 * thread-saveness. Currently, thread safety is only enforced by the
 * @ref Logging_Facility itself, however, accesses to @ref Test_Data
 * are unprotected. This guard could provide excatly this feature!!
 *
 * @todo thread safeness?!
 */
struct Internal_Code_Guard
{
    Internal_Code_Guard();
    ~Internal_Code_Guard();
    
    static bool is_in_internal_code();
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER do { ::diagnostics::unittest::Internal_Code_Guard internal_code_guard(); { ((void)0)
#define DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT } } while(false)

#endif
