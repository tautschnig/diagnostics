#ifndef DIAGNOSTICS__UNITTEST__TEST_CONTROLLER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_CONTROLLER_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/test_case.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Test_Contoller
{
public:
    Test_Contoller(::std::string const & result_log_file_name,
		   ::std::string const & test_data_file_name);
    ~Test_Contoller();
    
    void add_test_case(Test_Case* const test_case);
    
    void run(int const argc, char const * const * argv);
};

DIAGNOSTICS_NAMESPACE_END;


#endif
