/**
 * @file diagnostics/marcos/throwing_block_annotation.hpp
 *
 * $Id: throwing_block_annotation.hpp,v 1.6 2003/06/15 01:33:46 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER
 * and @ref DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT 
 */
#ifndef DIAGNOSTICS__MACROS__THROWING_BLOCK_ANNOTATION_INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__THROWING_BLOCK_ANNOTATION_INCLUDE_GUARD

// ::diagnostics::logging_facility::log
#include <diagnostics/frame/logging_facility.hpp>

// DIAGNOSTICS_BASE_CONCAT
#include <diagnostics/macros/util.hpp>

/**
 * @brief opens a @ref DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT
 */
#define DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER \
     do { bool internal__caught_exception=false; \
       try { 


#define DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER(EXCEP,PRED,TAIL)
                           ("expected.name=\"" #EXCEP "\" expected.predicate=\"" #PRED "\" " + TAIL)

#define DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER1(EXCEP,PRED)
                           ("expected.name=\"" #EXCEP "\" expected.predicate=\"" #PRED "\"")


#define DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE0(LEVEL,NR_WHAT,RETHROW,EXCEP,PRED) 

#define DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE1(LEVEL,NR_WHAT,RETHROW,EXCEP,PRED) \
    catch(::diagnostics::unittest::Test_Exception & e) { \
      DIAGNOSTICS_BASE_LOG(LEVEL, \
                           ::diagnostics::TYPE_WRONG_EXCEPTION, \
                           NR_WHAT, \
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER(EXCEP,PRED,\
                           (e.name() + "\" excep.what=\"" + e.what() + "\""))); \
      if(RETHROW) throw; else internal__caught_exception=true;  \
    } 


/**
 * @brief Closes a block which is expected to throw an exception of
 * type @a EXCEP.
 * 
 * If an exception of type @a EXCEP occurs which satisfies @a PRED,
 * no log message is generated.
 *
 * If an exception e of type @a EXCEP occurs which does not satisfy @a
 * PRED, then a (@a LEVEL, @ref TYPE_WRONG_EXCEPTION, @a PRED_NAME(e), @a
 * PRED_WHAT(e) + " [does not satisfy " #PRED " ]") is logged.
 *
 * If an exception e of a type not being convertible to @a EXCEP but
 * of type @a BASE occurs, a (@a LEVEL, @ref TYPE_WRONG_EXCEPTION, @a
 * NAME(e) + " [expected " # @a EXCEP "]", @a WHAT(e)) message is
 * logged.
 *
 * If an exception e of a type not being convertible to @a EXCEP and
 * not convertible to @a BASE occurs, a (@a LEVEL, @ref
 * TYPE_WRONG_EXCEPTION, "Unknown Exception [expected " # @a EXCEP
 * "]", "") message is logged.
 *
 * If an exception e of type @ref Test_Exception is raised and @a
 * HANDLE_TE_EXLPLICITLY == 1) then a (@ a LEVEL, @ref
 * TYPE_WRONG_EXCEPTION, e.name() + "[exception " # @a EXCEP
 * "]",e.what()) message is logged.
 *
 * In all three of the above cases, if @a RETHROW is true, the
 * exception is rethrown, elsewise it is dropped.
 *
 * If no exception is raised, then (@a LEVEL, @ref
 * TYPE_MISSING_EXCEPTION, # @a EXCEP, "") message is logged.
 *
 * @test library/internal/macros/throwing_block_annotation.t.cpp
 */

#if 0

#define DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL,NR_WHAT,EXCEP,PRED,PRED_STR_WHAT,RETHROW,HANDLE_TE_EXLPLICITLY,BASE,STR_WHAT) \
} catch(...) {throw;}

#define DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL,NR_WHAT,EXCEP,PRED,PRED_STR_WHAT,RETHROW,HANDLE_TE_EXLPLICITLY,BASE,STR_WHAT) \
    } \
    catch(EXCEP & e) { \
      if(!(PRED)) { \
        DIAGNOSTICS_BASE_LOG((LEVEL), \
                             ::diagnostics::TYPE_WRONG_EXCEPTION, \
                             (NR_WHAT), \
                             DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER(EXCEP,PRED,PRED_STR_WHAT(e))); \
        if(RETHROW) throw; else internal__caught_exception=true; \
      } \
      else { \
       if(RETHROW) throw; else internal__caught_exception=true;  \
      } \
    } \
    DIAGNOSTICS_BASE_CONCAT(DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE,HANDLE_TE_EXLPLICITLY)((LEVEL),(NR_WHAT),(RETHROW),EXCEP,PRED) \
    catch(BASE & e) { \
      DIAGNOSTICS_BASE_LOG((LEVEL), \
                           ::diagnostics::TYPE_WRONG_EXCEPTION, \
                           (NR_WHAT), \
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER(EXCEP,PRED,STR_WHAT(e))); \
      if(RETHROW) throw; else internal__caught_exception=true; \
    } \
     catch(...) { \
      DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_WRONG_EXCEPTION,(NR_WHAT),
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER1(EXCEP,PRED)); \
      if(RETHROW) throw; else internal__caught_exception=true;  \
    } \
    if(!internal__caught_exception) { \
      DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_MISSING_EXCEPTION,(NR_WHAT),
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER1(EXCEP,PRED)); \
    } } while(false)



#else

#define DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL,NR_WHAT,EXCEP,PRED,PRED_STR_WHAT,RETHROW,HANDLE_TE_EXLPLICITLY,BASE,STR_WHAT) \
    } \
    catch(EXCEP & e) { \
      if(!(PRED)) { \
        DIAGNOSTICS_BASE_LOG((LEVEL), \
                             ::diagnostics::TYPE_WRONG_EXCEPTION, \
                             (NR_WHAT), \
                             DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER(EXCEP,PRED,PRED_STR_WHAT(e))); \
        if(RETHROW) throw; else internal__caught_exception=true; \
      } \
      else { \
       if(RETHROW) throw; else internal__caught_exception=true;  \
      } \
    } \
    DIAGNOSTICS_BASE_CONCAT(DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE,HANDLE_TE_EXLPLICITLY)((LEVEL),(NR_WHAT),(RETHROW),EXCEP,PRED) \
    catch(BASE & e) { \
      DIAGNOSTICS_BASE_LOG((LEVEL), \
                           ::diagnostics::TYPE_WRONG_EXCEPTION, \
                           (NR_WHAT), \
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER(EXCEP,PRED,STR_WHAT(e))); \
      if(RETHROW) throw; else internal__caught_exception=true; \
    } \
     catch(...) { \
      DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_WRONG_EXCEPTION,(NR_WHAT), \
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER1(EXCEP,PRED)); \
      if(RETHROW) throw; else internal__caught_exception=true;  \
    } \
    if(!internal__caught_exception) { \
      DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_MISSING_EXCEPTION,(NR_WHAT), \
                           DIAGNOSTICS_INTERNAL_WHAT_STRING_BUILDER1(EXCEP,PRED)); \
    } } while(false)

#endif

#endif
