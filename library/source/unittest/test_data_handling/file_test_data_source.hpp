#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__FILE_TEST_DATA_SOURCE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__FILE_TEST_DATA_SOURCE_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_data.hpp>

#include "library/source/unittest/test_data_handling/test_data_source.hpp"

#include <map>
#include <fstream>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class File_Test_Data_Source :
    public Test_Data_Source
{
public:
    virtual ~File_Test_Data_Source();
    File_Test_Data_Source()
	throw();

    void init(::std::string const & file_name) 
	throw();
    void load(::std::string const & file_name) 
	throw(Test_System_Exception);
    void save(::std::string const & file_name) 
	throw(Test_System_Exception);

    bool is_initialized() const throw() {
	return m_initialized;
    }

    virtual bool exists_entry(::std::string const & id) const 
	throw(Test_System_Exception);

    virtual ::std::string const & get_entry(::std::string const & id) const 
	throw(Test_System_Exception,
	      Test_Exception);

    virtual void set_entry(::std::string const & id, ::std::string const & value) 
	throw(Test_System_Exception);
    
private:
    bool m_initialized;
    ::std::string m_file_name;
    bool m_modified;
    typedef ::std::map< ::std::string, ::std::string> data_t;
    data_t m_data;
};



UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
