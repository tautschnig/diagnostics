
#include "library/source/unittest/test_data_handling/read_only_test_data_adaptor.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;


Read_Only_Test_Data_Adaptor::Read_Only_Test_Data_Adaptor() 
    : m_test_data_source(NULL)
{
}

Read_Only_Test_Data_Adaptor::~Read_Only_Test_Data_Adaptor()
    throw()
{
}


void Read_Only_Test_Data_Adaptor::attatch(Test_Data_Source * const test_data_source)
    throw(Test_System_Exception)
{
    if(test_data_source==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_test_data_source=test_data_source;
}

    
::std::string const & Read_Only_Test_Data_Adaptor::get(::std::string const & id) const 
    throw(Test_Exception,
	  Test_System_Exception)
{
    return m_test_data_source->get_entry(id);
}

bool Read_Only_Test_Data_Adaptor::compare(::std::string const & id,::std::string const & data)
    throw(Test_Exception,
	  Test_System_Exception)
{
    ::std::string const & original(m_test_data_source->get_entry(id));
    return original==data;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


