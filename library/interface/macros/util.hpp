/**
 * @file diagnostics/marcos/util.hpp
 *
 * $Id: util.hpp,v 1.1 2003/05/17 23:25:38 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref DIAGNOSTICS_BASE_CONCAT
 */
#ifndef DIAGNOSTICS__MACROS__UTIL__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__UTIL__INCLUDE_GUARD

#define DIAGNOSTICS_BASE_CONCAT1(A,B) A ## B
#define DIAGNOSTICS_BASE_CONCAT(A,B) DIAGNOSTICS_BASE_CONCAT1(A,B)

#endif

