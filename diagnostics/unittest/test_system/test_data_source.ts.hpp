/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/test_data_source.ts.hpp
 *
 * @brief [LEVEL: alpha] compliance test for @ref
 * diagnostics::unittest::Test_Data_Source
 *
 * $Id: test_data_source.ts.hpp,v 1.5 2005/06/23 09:54:26 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/testing_namespaces.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// diagnostics/unittest/test_system/test_data_source.hpp
class Test_Data_Source;

// used in the interface by reference
// diagnostics/unittest/test_data.hpp
class Test_Data;

TEST_NAMESPACE_BEGIN;

/**
 * @brief Compliance test for @ref Test_Data_Source 
 */
class Test_Data_Source_Compliance
{
private:
    typedef Test_Data_Source_Compliance Self;
public:
    /**
     * @brief does not take ownership of @a source
     *
     * @pre @a source.is_initialized()==false
     * @pre @a source_init.is_initialized()==true
     * @pre forall A @a source_init.exists_entry(A)==false
     */
    Test_Data_Source_Compliance(Test_Data_Source * const source_init,
				Test_Data_Source * const source);

    Test_Data_Source_Compliance(Self const &);
    Self & operator=(Self const &);

    void operator()(Test_Data & test_data) const;
private:
    Test_Data_Source * m_source_init;
    Test_Data_Source * m_source;
};


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
