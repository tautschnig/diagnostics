/**
 * @file diagnostics/marcos/throwing_block_annotation.hpp
 *
 * $Id: throwing_block_annotation.hpp,v 1.5 2003/06/09 23:21:34 christian Exp $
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


#define DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE0(LEVEL,CUSTOM,RETHROW,EXCEP) 

#define DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE1(LEVEL,CUSTOM,RETHROW,EXCEP) \
    catch(::diagnostics::unittest::Test_Exception & e) { \
      DIAGNOSTICS_BASE_LOG(LEVEL, \
                           ::diagnostics::TYPE_WRONG_EXCEPTION, \
                           CUSTOM, \
                           e.name() + ::std::string(" [expected " #EXCEP "]"),\
                           e.what()); \
      if(RETHROW) throw; else internal__caught_exception=true;  \
    } \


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
#define DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL,CUSTOM,EXCEP,PRED,PRED_NAME,PRED_WHAT,RETHROW,HANDLE_TE_EXLPLICITLY,BASE,NAME,WHAT) \
    } \
    catch(EXCEP & e) { \
      if(!(PRED)) { \
        DIAGNOSTICS_BASE_LOG((LEVEL), \
                             ::diagnostics::TYPE_WRONG_EXCEPTION, \
                             (CUSTOM), \
                             PRED_NAME(e), \
                             PRED_WHAT(e) + ::std::string(" [does not satisfy " DIAGNOSTICS_BASE_STRINGIZE(PRED) " ]")); \
        if(RETHROW) throw; else internal__caught_exception=true; \
      } \
      else { \
       if(RETHROW) throw; else internal__caught_exception=true;  \
      } \
    } \
    DIAGNOSTICS_BASE_CONCAT(DIAGNOSTICS_INTERNAL_THROWING_HANDLE_TE,HANDLE_TE_EXLPLICITLY)((LEVEL),(CUSTOM),(RETHROW),EXCEP) \
    catch(BASE & e) { \
      DIAGNOSTICS_BASE_LOG((LEVEL), \
                           ::diagnostics::TYPE_WRONG_EXCEPTION, \
                           (CUSTOM), \
                           NAME(e) + ::std::string(" [expected " #EXCEP "]"),\
                           WHAT(e)); \
      if(RETHROW) throw; else internal__caught_exception=true; \
    } \
     catch(...) { \
      DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_WRONG_EXCEPTION,(CUSTOM),"Unknown Exception [expected " #EXCEP "]",""); \
      if(RETHROW) throw; else internal__caught_exception=true;  \
    } \
    if(!internal__caught_exception) { \
      DIAGNOSTICS_BASE_LOG((LEVEL),::diagnostics::TYPE_MISSING_EXCEPTION,(CUSTOM),#EXCEP,""); \
    } } while(false)


#endif
