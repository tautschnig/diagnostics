/**
 * @file diagnostics/unittest/local_test_system.hpp
 * @brief [LEVEL: alpha] Local_Test_System Class
 *
 * $Id: local_test_system.hpp,v 1.9 2003/04/23 20:58:23 christian Exp $
 * 
 * @author Christian Schallhart
 */
#ifndef DIAGNOSTICS__UNITTEST__LOCAL_TEST_SYSTEM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__LOCAL_TEST_SYSTEM_HPP__INCLUDE_GUARD


// used in the interface by value
#include <diagnostics/frame/level.hpp>

// used as base class
#include <diagnostics/unittest/test_system/test_system.hpp>

// used in the interface by reference
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the implementation by reference
class Local_Test_System_Implementation;

/**
 * @class Local_Test_System diagnostics/unittest/local_test_system.hpp
 *
 * @brief be detailed
 *
 * @test executables/unittest/unittest/local_test_system.t.cpp
 *
 * @nosubgrouping
 */
class Local_Test_System :
    public Test_System
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief opens the files...
     *
     * @todo be detailed
     *
     * @throw Test_System_Exception
     */
    Local_Test_System(Level_t const build_level,
		      int const argc,
		      char const * const * argv,
		      ::std::string const & default_test_data_file_name,
		      ::std::string const & default_result_log_file_name);
    
    /**
     * @brief releases the files.... and writes them back
     *
     * @todo be detailed
     *
     * @throw never
     */
    virtual ~Local_Test_System();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Modifiers
     * @{
     */
public:    
    virtual void add(Test_Suite * const test_suite);
    virtual void add(Test_Case * const test_case);

    /**
     * @brief stdio communication 
     *
     * @todo be detailed
     *
     * @throw Test_System_Exception
     */
    virtual void run();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    Local_Test_System_Implementation * m_impl;
    // @}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
