/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/namespace.hpp
 *
 * @brief [LEVEL: beta] unittest namespace
 *
 * $Id: namespace.hpp,v 1.5 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__UNITTEST__NAMESPACE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__NAMESPACE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>

#define UNITTEST_NAMESPACE unittest
#define UNITTEST_NAMESPACE_BEGIN namespace UNITTEST_NAMESPACE { void dummy_for_semicolon_do_not_use()
#define UNITTEST_NAMESPACE_END } void dummy_for_semicolon_do_not_use()

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif
// vim:ts=4:sw=4
