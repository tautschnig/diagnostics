#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__STDIO_INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__STDIO_INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_data.hpp>
#include "library/source/unittest/test_data_handling/test_data_adaptor.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Stdio_Interactive_Test_Data_Adaptor :
    public Test_Data_Adaptor
{
public:
    Stdio_Interactive_Test_Data_Adaptor();
    virtual ~Stdio_Interactive_Test_Data_Adaptor()
	throw();

    virtual void attatch(Test_Data_Source * const test_data_source)
	throw(Test_System_Exception);
    
    virtual ::std::string const & get(::std::string const & id) const 
	throw(Test_Exception,
	      Test_System_Exception);
    virtual bool compare(::std::string const & id,::std::string const & data)
	throw(Test_Exception,
	      Test_System_Exception); 
private:
    Test_Data_Source * m_test_data_source;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
