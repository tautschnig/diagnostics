#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_data.hpp>
#include <diagnostics/unittest/test_system/test_data_source.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Test_Data_Adaptor :
    public Test_Data
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Data_Adaptor();
    
    /** 
     * @throw Test_System_Exception
     */
    virtual void attatch(Test_Data_Source * const test_data_source)
	=0;

    /**
     * @throw Test_Exception
     * @throw Test_System_Exception
     */
    virtual ::std::string const & get(::std::string const & id) const 
	=0;

    /**
     * @throw Test_Exception
     * @throw Test_System_Exception
     */    
    virtual bool compare(::std::string const & id,::std::string const & data)
	=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
