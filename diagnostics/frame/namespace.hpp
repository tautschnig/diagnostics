/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/namespace.hpp
 *
 * @brief [LEVEL: beta] The used namespaces as macros: diagnostics, internal and unnamed
 *
 * $Id: namespace.hpp,v 1.7 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @test none
 */

#ifndef DIAGNOSTICS__FRAME__NAMESPACE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__NAMESPACE_HPP__INCLUDE_GUARD

#define DIAGNOSTICS_NAMESPACE diagnostics
#define DIAGNOSTICS_NAMESPACE_BEGIN namespace DIAGNOSTICS_NAMESPACE { void dummy_for_semicolon_do_not_use()
#define DIAGNOSTICS_NAMESPACE_END } void dummy_for_semicolon_do_not_use()

#ifndef INTERNAL_NAMESPACE
#  define INTERNAL_NAMESPACE internal
#  define INTERNAL_NAMESPACE_BEGIN namespace INTERNAL_NAMESPACE { void dummy_for_semicolon_do_not_use()
#  define INTERNAL_NAMESPACE_END } void dummy_for_semicolon_do_not_use()
#endif

#ifndef UNNAMED_NAMESPACE_BEGIN
#  define UNNAMED_NAMESPACE_BEGIN namespace { void dummy_for_semicolon_do_not_use()
#  define UNNAMED_NAMESPACE_END } void dummy_for_semicolon_do_not_use()
#endif

/**
 * @brief The root namespace of the diagnostics package
 */
DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @brief Internals of the diagnostics package -- the interfaces
 * occurring within this namespace are private to the diagnostics
 * package.
 */ 
INTERNAL_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_END;

DIAGNOSTICS_NAMESPACE_END;

#endif

// vim:ts=4:sw=4
