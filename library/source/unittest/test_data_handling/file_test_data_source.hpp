#ifndef DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__FILE_TEST_DATA_SOURCE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_DATA_HANDLING__FILE_TEST_DATA_SOURCE_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/unittest/test_system/test_data_source.hpp>

// used in the implementation by value
#include <map>

// used in the implementation by value
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

class File_Test_Data_Source :
    public Test_Data_Source
{
public:
    /**
     * @throw never
     */
    virtual ~File_Test_Data_Source();

    /**
     * @throw never
     */
    File_Test_Data_Source();
    
    /**
     * @throw never
     */
    void init(::std::string const & file_name);

    /**
     * @throw Test_System_Exception
     */
    void load(::std::string const & file_name);

    /**
     * @throw Test_System_Exception
     */
    void save(::std::string const & file_name);

    /**
     * @throw never
     */
    bool is_initialized() const { return m_initialized; }

    /**
     * @throw Test_System_Exception
     */
    virtual bool exists_entry(::std::string const & id) const;
    
    /**
     * @throw Test_System_Exception
     * @throw Test_Exception
     */
    virtual ::std::string const & get_entry(::std::string const & id) const;
    
    /**
     * @throw Test_System_Exception
     */
    virtual void set_entry(::std::string const & id, ::std::string const & value);
    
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
