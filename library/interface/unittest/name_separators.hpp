/**
 * @file diagnostics/unittest/name_separators.hpp 
 *
 * @brief [LEVEL: alpha] @ref name_adheres_convention and @ref
 * path_adheres_convention
 *
 * $Id: name_separators.hpp,v 1.1 2003/04/27 13:23:20 christian Exp $
 * 
 * @author Christian Schallhart
 *
 * @todo test
 */

#ifndef DIAGNOSTICS__UNITTEST__NAME_SEPARATORS_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__UNITTEST__NAME_SEPARATORS_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/unittest/namespace.hpp>

#include <string>

#define DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR "/"
#define DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR "//"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief checks whether @a name can be used as a name for a @ref
 * Test_Suite or a @ref Test_Case.
 *
 * @returns true iff name does neither contain a @ref
 * DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR nor a @ref
 * DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR.
 */
bool name_adheres_convention(::std::string const & name);

/**
 * @brief checks whether @a path can be used as a path to a @ref
 * Test_Suite or a @ref Test_Case.
 *
 * @returns true iff name starts with a @ref
 * DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR, contains neither
 * @ref DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR nor a '*', and
 * contains no DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR directly
 * following each other.
 */
bool path_adheres_convention(::std::string const & path);

INTERNAL_NAMESPACE_END;
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif

