#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__STDIO_INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__STDIO_INTERACTIVE_TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/test_data_adaptor.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Stdio_Interactive_Test_Data_Adaptor :
    public Test_Data_Adaptor
{
public:
    /**
     * @throw never
     */
    Stdio_Interactive_Test_Data_Adaptor();

    /**
     * @throw never
     */
    virtual ~Stdio_Interactive_Test_Data_Adaptor();
    
    /**
     * @throw Test_System_Exception
     */
    virtual void attatch(Test_Data_Source * const test_data_source);
    
    virtual Test_Data_Source* backend() const;

    /**
     * @throw Test_System_Exception
     * @throw Test_Exception
     */
    virtual ::std::string const & get(::std::string const & id) const;
    
    /**
     * @throw Test_System_Exception
     * @throw Test_Exception
     */    
    virtual bool compare(::std::string const & id,::std::string const & data);
    
private:
    Test_Data_Source * m_test_data_source;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
