/**
 * @file 
 * $Id: test_data_adaptor.hpp,v 1.3 2003/04/21 19:17:21 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @brief Test_Data_Adaptor interface
 */
#ifndef DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__TEST_SYSTEM__TEST_DATA_ADAPTOR_HPP__INCLUDE_GUARD

#include <diagnostics/unittest/test_data.hpp>
#include <diagnostics/unittest/test_system/test_data_source.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

/**
 * @brief a Test_Data_Adaptor adapts a @ref Test_Data_Source to @ref
 * Test_Data interface.
 *
 * Different Test_Data_Adaptors correspond to different interactions
 * with the user of the unittest environment. For example, in a batch
 * run, the user might wish a read-only Test_Data interface, but in an
 * interactive run, the user might want to have manual control in case
 * of conflicts (a missing entry, or a mismatching entry). 
 */
class Test_Data_Adaptor :
    public Test_Data
{
public:
    /**
     * @throw never
     */
    virtual ~Test_Data_Adaptor();
    
    /** 
     * @brief attaches @a test_data_source to the adaptor -- ownership is NOT changed.
     *
     * @throw Test_System_Exception if test_data_source==NULL
     */
    virtual void attatch(Test_Data_Source * const test_data_source)
	=0;
};

UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
