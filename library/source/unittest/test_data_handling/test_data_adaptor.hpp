#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_data.hpp>
#include "library/source/unittest/test_data_handling/test_data_source.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Data_Adaptor :
    public Test_Data
{
public:
    virtual ~Test_Data_Adaptor()
	throw();

    virtual void attatch(Test_Data_Source * const test_data_source)
	throw(Test_System_Exception)
	=0;
    
    virtual ::std::string const & get(::std::string const & id) const 
	throw(Test_Exception,
	      Test_System_Exception)
	=0;
    
    virtual bool compare(::std::string const & id,::std::string const & data)
	throw(Test_Exception,
	      Test_System_Exception)
	=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
