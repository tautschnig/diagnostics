/**
 * @file "library/source/unittest/test_system/test_case.hpp"
 * @brief [LEVEL: alpha] Test_Logger Class 
 *
 * $Id: test_logger.hpp,v 1.4 2003/04/23 20:58:32 christian Exp $
 * 
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_LOGGER_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/namespace.hpp>

// used as base class
#include <diagnostics/frame/logger.hpp>

// used in the interface by value
#include <diagnostics/frame/level.hpp>


// used in the interface by reference 
#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in ther interface by reference
// diagnostics/unittest/test_system/test_run_result.hpp
class Test_Run_Result;

/**
 * @class Test_Logger "library/source/unittest/test_system/test_logger.hpp"
 *
 * @todo be detailed
 *
 * @test
 */
class Test_Logger :
    public Logger
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types
     * @{
     */
public:
    typedef ::std::vector<Test_Run_Result> Test_Run_Results_t;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief build-level and future results
     *
     * @todo be detailed
     * 
     * @throw never (?)
     */
    Test_Logger(Level_t const level,
		Test_Run_Results_t & test_run_results);

    /**
     * @brief do nothing
     *
     * @throw never
     */
    virtual ~Test_Logger();
    // @}


    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Modifiers
     * @{
     */
public:
    /**
     * @brief dispatching the records to the @ref Test_Run_Result
     *
     * @todo be detailed
     *
     * @throw never
     */
    virtual void log(Record const & record);

    /**
     * @brief closing -- if the current @ref Test_Run_Result is in
     * @ref Test_Run_Result::STATE_INCOMPLETE a DIAGNOSTICS_PANIC_LOG is issued.
     *
     * @todo be detailed
     *
     * @throw never
     */
    virtual void close();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    Level_t const m_level;
    Test_Run_Results_t & m_test_run_results;
    // @}
};


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

