#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/logger.hpp>

#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/test_run_result.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Logger :
    public Logger
{
public:
    typedef ::std::vector<Test_Run_Result> Test_Run_Results_t;
    Test_Logger(Level_t const level,
		Test_Run_Results_t & test_run_results);

    virtual ~Test_Logger();

    virtual void log(Record const & record);
    virtual void close();
private:
    typedef enum {
	waiting_state,
	open_testcase_state
    } Abstract_state_t;
    Abstract_state_t m_abstract_state;
    
    Level_t const m_level;
    Test_Run_Results_t & m_test_run_results;
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

