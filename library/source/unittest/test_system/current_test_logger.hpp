#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__CURRENT_TEST_LOGGER__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__CURRENT_TEST_LOGGER__INCLUDE_GUARD

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/unittest/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

// used by reference in the interface
// diagnostics/frame/logger.hpp
class Logger;

UNITTEST_NAMESPACE_BEGIN;

// used as friend in the interface
// diagnostics/unittest/test_system/run_test_suite_traversal.hpp
class Run_Test_Suite_Traversal;


INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief this is for internal test purposes -- to switch testing on
 * and off to test testing.
 */
struct Current_Test_Logger
{
    static void unregister_logger()
    {
	Logging_Config::unregister_logger(m_logger);
    }

    static void register_logger()
    {
	Logging_Config::register_logger(m_logger);
    }

private:
    friend class ::diagnostics::unittest::Run_Test_Suite_Traversal;
    /** 
     * @brief Directly accessed by @ref Run_Test_Suite_Traversal --
     * it is the currently used @ref Test_Logger.
     */
    static Logger * m_logger;
};


struct No_Implicit_Test_Logging_Guard
{
    No_Implicit_Test_Logging_Guard()
    {
	Current_Test_Logger::unregister_logger();
    }
    
    ~No_Implicit_Test_Logging_Guard()
    {
	Current_Test_Logger::register_logger();
    }
};

/**
 * @brief A block with no implicit test logging. The test logger is
 * removed from the @ref Logging_Config. Use with extreme care. Only
 * provided internally, to test some test facilities.
 */
#define TEST_NO_EXPLICIT_LOGGING_ENTER { ::diagnostics::unittest::internal::No_Implicit_Test_Logging_Guard guard; {
#define TEST_NO_EXPLICIT_LOGGING_EXIT  }}

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
