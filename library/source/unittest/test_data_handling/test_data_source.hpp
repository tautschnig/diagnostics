#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__TEST_DATA_SOURCE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__TEST_DATA_SOURCE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


class Test_Data_Source 
{
public:
    virtual ~Test_Data_Source();
    
    virtual bool exists_entry(::std::string const & id) const 
	throw(Test_System_Exception) 
	=0;
    virtual ::std::string const & get_entry(::std::string const & id) const 
	throw(Test_System_Exception,
	      Test_Exception)
	=0;
    virtual void set_entry(::std::string const & id, ::std::string const & value) 
	throw(Test_System_Exception)
	=0;
    
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
