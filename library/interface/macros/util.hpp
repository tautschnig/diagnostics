/**
 * @file diagnostics/marcos/util.hpp
 *
 * $Id: util.hpp,v 1.2 2003/05/18 15:23:04 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref DIAGNOSTICS_BASE_CONCAT
 */
#ifndef DIAGNOSTICS__MACROS__UTIL__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__UTIL__INCLUDE_GUARD

#define DIAGNOSTICS_BASE_CONCAT1(A,B) A ## B
#define DIAGNOSTICS_BASE_CONCAT(A,B) DIAGNOSTICS_BASE_CONCAT1(A,B)

#define DIAGNOSTICS_BASE_STRINGIZE1(A) #A
#define DIAGNOSTICS_BASE_STRINGIZE(A) DIAGNOSTICS_BASE_STRINGIZE1(A)


#endif

