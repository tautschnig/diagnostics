/**
 * @file library/interface/unittest/test_system/filter_test_data.cpp
 * @brief [LEVEL: alpha] implementation of @ref Filter_Test_Data class
 *
 * $Id: filter_test_data.cpp,v 1.3 2003/05/21 00:30:48 christian Exp $
 * 
 * @author Christian Schallhart
 */
#include <diagnostics/unittest/test_system/filter_test_data.hpp>

#include <diagnostics/unittest/test_exception.hpp>

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Filter_Test_Data::~Filter_Test_Data()
{
}


Filter_Test_Data::Filter_Test_Data() :
    m_prefix(""),
    m_backend(NULL)
{
}


void Filter_Test_Data::attatch(::std::string const & prefix, Test_Data * const test_data) 
{
    if(test_data==NULL) throw Test_System_Exception("test_data_source==NULL");
    m_prefix=prefix;
    m_backend=test_data;
}


::std::string const & Filter_Test_Data::get(::std::string const & id) const 
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(m_backend==NULL) throw Test_System_Exception("test_data_source==NULL");
    return m_backend->get(m_prefix+id);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

bool Filter_Test_Data::compare(::std::string const & id,::std::string const & data) 
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(m_backend==NULL) throw Test_System_Exception("test_data_source==NULL");
    return m_backend->compare(m_prefix+id,data);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

