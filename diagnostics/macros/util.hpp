/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/macros/util.hpp
 *
 * $Id: util.hpp,v 1.5 2005/06/23 09:54:23 esdentem Exp $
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

//#define DIAGNOSTICS_BASE_STRING_CONCAT1(A,B,C) A B C
//#define DIAGNOSTICS_BASE_STRING_CONCAT(A,B,C) DIAGNOSTICS_BASE_STRING_CONCAT1(A,B,C)

#endif

// vim:ts=4:sw=4
