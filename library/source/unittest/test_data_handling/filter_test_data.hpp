#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__FILTER_TEST_DATA_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__FILTER_TEST_DATA_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_data.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class Filter_Test_Data :
    public Test_Data
{
public:
    virtual ~Filter_Test_Data() 
	throw();
    Filter_Test_Data();

    /**
     * @throw Test_System_Exception
     */
    void attatch(::std::string const & prefix, Test_Data * const test_data);

    /**
     * @throw Test_Exception
     * @throw Test_System_Exception
     */
    virtual ::std::string const & get(::std::string const & id) const;

    /**
     * @throw Test_Exception
     * @throw Test_System_Exception
     */
    virtual bool compare(::std::string const & id,::std::string const & data);
    
private:
    ::std::string m_prefix;
    Test_Data * m_test_data;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
