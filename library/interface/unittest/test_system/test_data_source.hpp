#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_SOURCE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_SOURCE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/test_exception.hpp>

#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


class Test_Data_Source 
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Data_Source();
    
    /**
     * @throw Test_System_Exception
     */
    virtual bool exists_entry(::std::string const & id) const 
	=0;

    /**
     * @throw Test_System_Exception
     * @throw Test_Exception
     */
    virtual ::std::string const & get_entry(::std::string const & id) const 
	=0;

    /**
     * @throw Test_System_Exception
     */
    virtual void set_entry(::std::string const & id, ::std::string const & value) 
	=0;
    
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
