#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_CORE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_SYSTEM_CORE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/test_suite.hpp>
#include <diagnostics/unittest/test_data.hpp>

#include <diagnostics/unittest/test_system/test_run_result.hpp>
#include <diagnostics/unittest/test_system/test_list_result.hpp>

#include <string>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_System_Core
{
public:
    typedef ::std::vector<Test_Run_Result> Test_Run_Results_t;
    typedef ::std::vector<Test_List_Result> Test_List_Results_t;
    

    /**
     * @throw Test_System_Exception
     */
    Test_System_Core(Level_t const build_level,
		     Test_Suite  & test_suite,
		     Test_Data   & test_data);

    /**
     * @throw never
     */
    ~Test_System_Core();

    /**
     * @throw Test_System_Exception
     */    
    void run(::std::string const & mask,
	     Level_t const level,
	     Test_Run_Results_t & results);

    /**
     * @throw Test_System_Exception
     */
    void list(::std::string const & mask,
	      Level_t const level,
	      Test_List_Results_t & results);

private:
    Level_t const m_build_level;
    Test_Suite  & m_test_suite;
    Test_Data   & m_test_data;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
