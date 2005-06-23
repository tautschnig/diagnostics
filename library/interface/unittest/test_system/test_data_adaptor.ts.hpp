/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/test_data_adaptor.ts.hpp
 *
 * @brief [LEVEL: alpha] compliance test for @ref
 * diagnostics::unittest::Test_Data_Adaptor
 *
 * $Id: test_data_adaptor.ts.hpp,v 1.6 2005/06/23 09:54:26 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>
#include <diagnostics/unittest/testing_namespaces.hpp>


DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

// used in the interface by reference
// diagnostics/unittest/test_system/test_data_adaptor.hpp
class Test_Data_Adaptor;

// used in the interface by reference
// diagnostics/unittest/test_data.hpp
class Test_Data;


TEST_NAMESPACE_BEGIN;
/**
 * @brief Compliance test for @ref Test_Data_Adaptor 
 */
class Test_Data_Adaptor_Compliance
{
private:
    typedef Test_Data_Adaptor_Compliance Self;
public:
    /**
     * @brief does not take ownership of @a adaptor
     *
     * @pre @a adaptor.backend()==NULL
     */
    Test_Data_Adaptor_Compliance(Test_Data_Adaptor * const adaptor);

    Test_Data_Adaptor_Compliance(Self const &);
    Self & operator=(Self const &);

    void operator()(Test_Data & test_data) const;
private:
    Test_Data_Adaptor * m_adaptor;
};


TEST_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
// vim:ts=4:sw=4
