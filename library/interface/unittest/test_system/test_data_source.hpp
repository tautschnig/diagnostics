/**
 * @file diagnostics/unittest/test_system/test_data_source.hpp
 * @brief [LEVEL: alpha] Test_Data_Source interface
 *
 * $Id: test_data_source.hpp,v 1.5 2003/04/23 20:58:24 christian Exp $
 * 
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_SOURCE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_SOURCE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

// used in the interface by reference
#include <string>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @class Test_Data_Source diagnostics/unittest/test_system/test_data_source.hpp
 *
 * @brief a Test_Data_Source allows to maintain a map
 * ::std::string->::std::string as underlying database for a @ref
 * Test_Data implementation. However, the implementation details are
 * hidden and access is limited. 
 *
 * There are only three access methods: @ref exists_entry checks
 * whether an entry exists, @ref get_entry returns an existing entry
 * and @ref set_entry sets a new entry or modifies an existing one.
 *
 * @test Interface Compliance Test-Suite: executables/unittest/unittest/test_system/test_data_source_compliance.t.hpp
 * 
 * @nosubgrouping
 */
class Test_Data_Source 
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Data_Source();

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Accessors
     * @{
     */
public:
    /**
     * @brief true iff an entry with @a id exists.
     *
     * @throw Test_System_Exception if the underlying implementation
     * is unable to server the request, e.g., it is not initialized
     * properly.
     */
    virtual bool exists_entry(::std::string const & id) const 
	=0;

    /**
     * @brief retuns the entry with @a id 
     *
     * @throw Test_System_Exception if the underlying implementation
     * is unable to server the request, e.g., it is not initialized
     * properly.
     *
     * @throw Test_Exception if no entry with @a id exists.
     */
    virtual ::std::string const & get_entry(::std::string const & id) const 
	=0;
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Modifiers
     * @{
     */
public:
    /**
     * @brief sets the string with @a id to @a value
     *
     * @throw Test_System_Exception  if the underlying implementation
     * is unable to server the request, e.g., it is not initialized
     * properly or it is read-only.
     */
    virtual void set_entry(::std::string const & id, ::std::string const & value) 
	=0;
    //@}
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
