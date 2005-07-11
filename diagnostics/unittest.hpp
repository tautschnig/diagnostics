/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest.hpp
 *
 * $Id: unittest.hpp,v 1.12 2005/06/23 09:54:19 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Use-Case: The include-files for building test suites
 * and executing them. 
 *
 * All headers which are necessary to build a unittest are included by
 * this header. Do not use this header in production code, i.e., code
 * which should be tested but which is not the testing code. 
 */
#ifndef DIAGNOSTICS__UNITTEST_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST_HPP__INCLUDE_GUARD

#include <diagnostics/macros/test_front_end.hpp>
#include <diagnostics/unittest/test_case_cstr.hpp>
#include <diagnostics/unittest/test_data.hpp>
#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/unittest/stream_test_system_main.hpp>

#endif
// vim:ts=4:sw=4
