/**
 * @file diagnostics/marcos/assert_annotations.hpp
 *
 * $Id: assert_annotation.hpp,v 1.4 2003/06/09 23:21:21 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref DIAGNOSTICS_BASE_ASSERT
 */
#ifndef DIAGNOSTICS__MACROS__ASSERT_ANNOTATION_INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__ASSERT_ANNOTATION_INCLUDE_GUARD

// DIAGNOSTICS_BASE_LOG
#include <diagnostics/frame/logging_facility.hpp>

/**
 * @brief Stating an Assertion. 
 *
 * @param LEVEL is the level of the assertion of type @ref Level_t
 * @param NAME can be any expression. I usually use it to name an
 * exception. It should be a static description of the assertion. 
 * @param COND The condition which to be asserted. This condition will
 * be evaluated exactly once.
 * @param WHAT is a dynamic description of the error cause. Mostly I use #COND. 
 * @param ACTION must be a macro which takes three parameters, namely
 * @a LEVEL, @a NAME and @a WHAT. It can do whatever the client likes
 * it to do -- most of the time I let it throw @a NAME(@a WHAT).
 *
 * @test library/interface/macros/assert_annotation.t.cpp
 *
 */
#define DIAGNOSTICS_BASE_ASSERT(LEVEL,CUSTOM,NAME,COND,WHAT,ACTION) \
    do { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_FAILED_ASSERTION,(CUSTOM),#NAME,(WHAT)); \
         ACTION((LEVEL),(CUSTOM),NAME,(WHAT)); \
      } \
    } while(false)


#endif
