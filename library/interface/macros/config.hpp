/**
 * @file diagnostics/marcos/config.hpp
 *
 * $Id: config.hpp,v 1.9 2003/05/11 15:54:41 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] The marcos used to reflect the code and to
 * integrate a library into the diagnostics framework. 
 */
#ifndef DIAGNOSTICS__MACROS__CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__CONFIG_HPP__INCLUDE_GUARD

/**
 * @brief The base file of the current preprocessing.
 */
#ifndef DIAGNOSTICS_BASE_FILE
#  define DIAGNOSTICS_BASE_FILE __BASE_FILE__
#endif

/**
 * @brief Pretty printed function name
 */
#ifndef DIAGNOSTICS_FUNC_NAME
#  define DIAGNOSTICS_FUNC_NAME __PRETTY_FUNCTION__
#endif

/**
 * @brief The root class of the exceptions used in the system. If
 * there are exceptions which do not match this type, the diagnostics
 * is handling them, but naturally, is unable to inspect them. 
 */
#ifndef DIAGNOSTICS_EXCEPTION_TYPE
#  define DIAGNOSTICS_EXCEPTION_TYPE ::diagnostics::Exception
#  include <diagnostics/exception.hpp>
#  define DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY 0
#endif

/**
 * @brief Some errors are directly detected by ::diagnostics (in case
 * of unittesting) and are expressed in terms of a @ref
 * Test_Exception. If @ref Test_Exception is not a subtype of @ref
 * DIAGNOSTICS_EXCEPTION_TYPE, then it should be handled explicitly, i.e.,
 * @ref DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY should be set to 1.
 */
#ifndef DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY
#  define DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY 1
#  include <diagnostics/unittest/test_exception.hpp>
#endif

/**
 * @brief obtaining the name of the current exception of type @ref
 * DIAGNOSTICS_EXCEPTION_TYPE.
 */
#ifndef DIAGNOSTICS_EXCEPTION_NAME
#  define DIAGNOSTICS_EXCEPTION_NAME(e) (e.name()) 
#endif

/**
 * @brief obtaining the what field of the current exception of type
 * @ref DIAGNOSTICS_EXCEPTION_TYPE.
 */
#ifndef DIAGNOSTICS_EXCEPTION_WHAT
#  define DIAGNOSTICS_EXCEPTION_WHAT(e) (e.what())
#endif


/**
 * @brief Executed if an assertion fails (by @ref DIAGNOSTICS_BASE_ASSERT). 
 */
#ifndef DIAGNOSTICS_FAILED_ASSERT_ACTION
#  define DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND) \
           throw NAME(#COND)
#endif

/**
 * @brief Executed if an assertion fails (by @ref DIAGNOSTICS_BASE_ASSERT1)
 */
#ifndef DIAGNOSTICS_FAILED_ASSERT_ACTION1
#  define DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT) \
           throw NAME(WHAT)
#endif

/**
 * @brief Executed if a check fails (by @ref DIAGNOSTICS_BASE_CHECK)
 */
#ifndef DIAGNOSTICS_FAILED_CHECK_ACTION
#  define DIAGNOSTICS_FAILED_CHECK_ACTION(LEVEL,NAME,COND) \
           throw NAME(#COND)
#endif

/**
 * @brief Executed if a check fails (by @ref DIAGNOSTICS_BASE_CHECK1)
 */
#ifndef DIAGNOSTICS_FAILED_CHECK_ACTION1
#  define DIAGNOSTICS_FAILED_CHECK_ACTION1(LEVEL,NAME,COND,WHAT) \
           throw NAME(WHAT)
#endif


#endif
