#ifndef DIAGNOSTICS__UNITTEST__LOCAL_TEST_SYSTEM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__LOCAL_TEST_SYSTEM_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_system/test_system.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Local_Test_System_Implementation;

class Local_Test_System :
    public Test_System
{
public:
    /**
     * @throw Test_System_Exception
     */
    Local_Test_System(Level_t const build_level,
		      int const argc,
		      char const * const * argv,
		      ::std::string const & default_test_data_file_name,
		      ::std::string const & default_result_log_file_name);
    
    /**
     * @throw never
     */
    virtual ~Local_Test_System();
    
    
    /**
     * @throw Test_System_Exception
     */
    virtual void add(Test_Suite * const test_suite);
    /**
     * @throw Test_System_Exception
     */
    virtual void add(Test_Case * const test_case);

    /**
     * @throw Test_System_Exception
     */
    virtual void run();
private:
    Local_Test_System_Implementation * m_impl;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
