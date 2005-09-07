/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/preprocessor.hpp
 *
 * $Id: util.hpp,v 1.5 2005/06/23 09:54:23 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref DIAGNOSTICS_BASE_CONCAT and @ref
 * DIAGNOSTICS_BASE_STRINGIZE
 *
 * @test none
 */
#ifndef DIAGNOSTICS__UTIL__PREPROCESSOR__INCLUDE_GUARD
#define DIAGNOSTICS__UTIL__PREPROCESSOR__INCLUDE_GUARD

#define DIAGNOSTICS_INTERNAL_BASE_CONCAT(A,B) A ## B
/**
 * @brief evaluabes @a A and @a B and concats the respective results
 */ 
#define DIAGNOSTICS_BASE_CONCAT(A,B) DIAGNOSTICS_INTERNAL_BASE_CONCAT(A,B)

#define DIAGNOSTICS_INTERNAL_BASE_STRINGIZE(A) #A
/**
 * @brief evaluates @a A and transforms the result into a string
 */ 
#define DIAGNOSTICS_BASE_STRINGIZE(A) DIAGNOSTICS_INTERNAL_BASE_STRINGIZE(A)

#endif

// vim:ts=4:sw=4
