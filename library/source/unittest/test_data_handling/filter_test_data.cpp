
#include "library/source/unittest/test_data_handling/filter_test_data.hpp"

#include <diagnostics/unittest/test_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Filter_Test_Data::Filter_Test_Data() :
    m_prefix(""),
    m_test_data(NULL)
{
}


Filter_Test_Data::~Filter_Test_Data() 
    throw()
{
}

    
void Filter_Test_Data::attatch(::std::string const & prefix, Test_Data * const test_data) 
{
    if(test_data==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_prefix=prefix;
    m_test_data=test_data;
}


::std::string const & Filter_Test_Data::get(::std::string const & id) const 
{
    if(m_test_data==NULL) throw Test_System_Exception("test_data_source==NULL");
    return m_test_data->get(m_prefix+id);
}

bool Filter_Test_Data::compare(::std::string const & id,::std::string const & data) 
{
    if(m_test_data==NULL) throw Test_System_Exception("test_data_source==NULL");
    return m_test_data->compare(m_prefix+id,data);
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

