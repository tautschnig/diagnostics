/**
 * @file diagnostics/marcos/check_annotations.hpp
 *
 * $Id: check_annotation.hpp,v 1.5 2003/06/15 10:58:32 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref DIAGNOSTICS_BASE_CHECK
 */
#ifndef DIAGNOSTICS__MACROS__CHECK_ANNOTATION_INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__CHECK_ANNOTATION_INCLUDE_GUARD

// DIAGNOSTICS_BASE_LOG
#include <diagnostics/frame/logging_facility.hpp>

/**
 * @brief Stating a Check. 
 *
 * @param LEVEL is the level of the assertion of type @ref Level_t
 * @param ACTION_PARAM is an additional parameter for the @a ACTION parameter
 * @param NR_WHAT is a client-specific numerical field.
 * @param STR_NAME is a client-specific string field.  
 * @param COND The condition which to be asserted. This condition will
 * be evaluated exactly once.
 *
 * @param ACTION can be statement (not entailed by a semi-colon) which
 * has to be executed in the case of a failing assertion. 
 *
 * @test library/interface/macrs/check_annotation.t.cpp
 */
#define DIAGNOSTICS_BASE_CHECK(LEVEL,ACTION_PARAM,NR_WHAT,STR_WHAT,COND,ACTION) \
    do { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_FAILED_CHECK,(NR_WHAT),(STR_WHAT)); \
         ACTION; \
      } \
    } while(false)


#endif
