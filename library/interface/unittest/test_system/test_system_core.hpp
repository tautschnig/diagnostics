#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_CORE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_CORE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/test_data.hpp>

#include "library/source/unittest/test_system/test_logger.hpp"

#include <string>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_System_Core
{
public:
    /**
     * @throw Test_System_Exception
     */
    Test_System_Core(::std::ostream & protocol_stream,
		     Test_Suite  * const test_suite,
		     Test_Data   * const test_data,
		     Test_Logger * const test_logger);

    /**
     * @throw never
     */
    ~Test_System_Core();

    /**
     * @throw Test_System_Exception
     */    
    void run(::std::string const & mask,
	     Level_t const level);

    /**
     * @throw Test_System_Exception
     */
    void list(::std::string const & mask,
	      Level_t const level);

    /**
     * @throw Test_System_Exception
     */
    void info();

private:
    ::std::ostream & m_protocol_stream;
    Test_Suite  * const m_test_suite;
    Test_Data   * const m_test_data;
    Test_Logger * const m_test_logger;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
