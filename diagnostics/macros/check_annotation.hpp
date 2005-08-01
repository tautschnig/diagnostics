/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/macros/check_annotation.hpp
 *
 * $Id: check_annotation.hpp,v 1.8 2005/06/23 09:54:21 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] @ref DIAGNOSTICS_BASE_CHECK
 *
 * @test diagnostics/macros/check_annotation.t.cpp
 */
#ifndef DIAGNOSTICS__MACROS__CHECK_ANNOTATION_INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__CHECK_ANNOTATION_INCLUDE_GUARD

// DIAGNOSTICS_BASE_LOG
#include <diagnostics/frame/logging_facility.hpp>

/**
 * @brief Stating a Check. 
 *
 * @param LEVEL is the level of the assertion of type @ref diagnostics::Level_t
 * @param NR_WHAT is a client-specific numerical field.
 * @param STR_WHAT is a client-specific string field.  
 * @param COND The condition which to be asserted. This condition will
 * be evaluated exactly once.
 *
 * @param ACTION can be statement (not entailed by a semi-colon) which
 * has to be executed in the case of a failing assertion. 
 */
#define DIAGNOSTICS_BASE_CHECK(LEVEL,NR_WHAT,STR_WHAT,COND,ACTION) \
    do { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_FAILED_CHECK,(NR_WHAT),(STR_WHAT)); \
         ACTION; \
      } \
    } while(false)


#endif

// vim:ts=4:sw=4
