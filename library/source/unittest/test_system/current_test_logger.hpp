#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__CURRENT_TEST_LOGGER__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__CURRENT_TEST_LOGGER__INCLUDE_GUARD

#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/unittest/namespace.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

// used by reference in the interface
// diagnostics/frame/logger.hpp
class Logger;

UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief this is for internal test purposes -- to switch testing on
 * and off to test testing.
 */
struct Current_Test_Logger
{
    static Logger * m_logger;

    static void unregister_current_test_logger()
    {
	Logging_Config::unregister_logger(m_logger);
    }

    static void register_current_test_logger()
    {
	Logging_Config::register_logger(m_logger);
    }
};


INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
