#ifndef DIAGNOSTICS__UNITTEST__TEST_CONTROLLER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CONTROLLER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_suite.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Controller_State;

class Test_Controller
{
public:
    Test_Controller();
    ~Test_Controller();
    
    void run(int const argc,
	     char const * const * argv,
	     Test_Suite const & test_suite,
	     ::std::string const & default_result_log_file_name,
	     ::std::string const & default_test_data_file_name);

protected:
    void run(Test_Suite const * const test_suite, ::std::vector< ::std::string> & path, Level_t const level) throw();
    void run(Test_Case const * const test_case, ::std::vector< ::std::string> const & path, Level_t const level) throw();

private:
    Test_Controller_State * m_state;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
