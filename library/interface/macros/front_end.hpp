#ifndef DIAGNOSTICS__MACROS__FRONT_END_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__FRONT_END_HPP__INCLUDE_GUARD

#include <diagnostics/macros/base.hpp>

#if DEBUG__LEVEL__ > 1
#  define AUDIT_TRACE(NAME,WHAT)        DIAGNOSTICS_BASE_LOG(level_audit,type_trace,NAME,WHAT)
#  define AUDIT_BINARY_TRACE(NAME,WHAT) DIAGNOSTICS_BASE_LOG(level_audit,type_trace_binary,NAME,WHAT)

#  define AUDIT_BLOCK_ENTER(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(level_audit,\
                                 type_block_enter,\
                                 type_block_exit,\
                                 NAME,\
                                 WHAT)
#  define AUDIT_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#  define AUDIT_PROCEDURE_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(level_audit,\
                                 type_procedure_enter,\
                                 type_procedure_exit,\
                                 DIAGNOSTICS_FUNC_NAME,\
                                 WHAT)
#  define AUDIT_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#  define AUDIT_METHOD_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(level_audit,\
                                 type_method_enter,\
                                 type_method_exit,\
                                 DIAGNOSTICS_FUNC_NAME,\
                                 WHAT)
#  define AUDIT_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#  define AUDIT_ASSERT(NAME,COND)       DIAGNOSTICS_BASE_ASSERT(level_audit,NAME,COND)
#  define AUDIT_ASSERT1(NAME,COND,WHAT) DIAGNOSTICS_BASE_ASSERT1(level_audit,NAME,COND,WHAT)

#  define AUDIT_CHECK(NAME,COND)       DIAGNOSTICS_BASE_CHECK(level_audit,NAME,COND)
#  define AUDIT_CHECK1(NAME,COND,WHAT) DIAGNOSTICS_BASE_CHECK1(level_audit,NAME,COND,WHAT)

#  define AUDIT_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define AUDIT_CLASS_INVARINACE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#else
#  define AUDIT_TRACE(NAME,WHAT)        ((void)0)
#  define AUDIT_BINARY_TRACE(NAME,WHAT) ((void)0)

#  define AUDIT_BLOCK_ENTER(NAME,WHAT) {
#  define AUDIT_BLOCK_EXIT             }

#  define AUDIT_PROCEDURE_ENTER(WHAT) {
#  define AUDIT_PROCEDURE_EXIT        }

#  define AUDIT_METHOD_ENTER(WHAT) {
#  define AUDIT_METHOD_EXIT        }

#  define AUDIT_ASSERT(NAME,COND)       ((void)0)
#  define AUDIT_ASSERT1(NAME,COND,WHAT) ((void)0)

#  define AUDIT_CHECK(NAME,COND)       ((void)0)
#  define AUDIT_CHECK1(NAME,COND,WHAT) ((void)0)

#  define AUDIT_CLASS_INVARINACE_ENTER {
#  define AUDIT_CLASS_INVARINACE_EXIT  }
#endif


////////////////////////////////////////////////////////////////////////////////

#if DEBUG__LEVEL__ > 0
#  define DEBUG_TRACE(NAME,WHAT)        DIAGNOSTICS_BASE_LOG(level_debug,type_trace,NAME,WHAT)
#  define DEBUG_BINARY_TRACE(NAME,WHAT) DIAGNOSTICS_BASE_LOG(level_debug,type_trace_binary,NAME,WHAT)

#  define DEBUG_BLOCK_ENTER(NAME,WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(level_debug,\
                                 type_block_enter,\
                                 type_block_exit,\
                                 NAME,\
                                 WHAT)
#  define DEBUG_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#  define DEBUG_PROCEDURE_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(level_debug,\
                                 type_procedure_enter,\
                                 type_procedure_exit,\
                                 DIAGNOSTICS_FUNC_NAME,\
                                 WHAT)
#  define DEBUG_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#  define DEBUG_METHOD_ENTER(WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(level_debug,\
                                 type_method_enter,\
                                 type_method_exit,\
                                 DIAGNOSTICS_FUNC_NAME,\
                                 WHAT)
#  define DEBUG_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#  define DEBUG_ASSERT(NAME,COND)       DIAGNOSTICS_BASE_ASSERT(level_debug,NAME,COND)
#  define DEBUG_ASSERT1(NAME,COND,WHAT) DIAGNOSTICS_BASE_ASSERT1(level_debug,NAME,COND,WHAT)

#  define DEBUG_CHECK(NAME,COND)       DIAGNOSTICS_BASE_CHECK(level_debug,NAME,COND)
#  define DEBUG_CHECK1(NAME,COND,WHAT) DIAGNOSTICS_BASE_CHECK1(level_debug,NAME,COND,WHAT)

#  define DEBUG_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define DEBUG_CLASS_INVARINACE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#else
#  define DEBUG_TRACE(NAME,WHAT)        ((void)0)
#  define DEBUG_BINARY_TRACE(NAME,WHAT) ((void)0)

#  define DEBUG_BLOCK_ENTER(NAME,WHAT) {
#  define DEBUG_BLOCK_EXIT             }

#  define DEBUG_PROCEDURE_ENTER(WHAT) {
#  define DEBUG_PROCEDURE_EXIT        }

#  define DEBUG_METHOD_ENTER(WHAT) {
#  define DEBUG_METHOD_EXIT        }

#  define DEBUG_ASSERT(NAME,COND)       ((void)0)
#  define DEBUG_ASSERT1(NAME,COND,WHAT) ((void)0)

#  define DEBUG_CHECK(NAME,COND)       ((void)0)
#  define DEBUG_CHECK1(NAME,COND,WHAT) ((void)0)

#  define DEBUG_CLASS_INVARINACE_ENTER {
#  define DEBUG_CLASS_INVARINACE_EXIT  }
#endif

////////////////////////////////////////////////////////////////////////////////


#define PROD_TRACE(NAME,WHAT)        DIAGNOSTICS_BASE_LOG(level_prod,type_trace,NAME,WHAT)
#define PROD_BINARY_TRACE(NAME,WHAT) DIAGNOSTICS_BASE_LOG(level_prod,type_trace_binary,NAME,WHAT)

#define PROD_BLOCK_ENTER(NAME,WHAT)  \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_prod,\
                               type_block_enter,\
                               type_block_exit,\
                               NAME,\
                               WHAT)
#define PROD_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#define PROD_PROCEDURE_ENTER(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_prod,\
                               type_procedure_enter,\
                               type_procedure_exit,\
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)
#define PROD_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#define PROD_METHOD_ENTER(WHAT) \
  DIAGNOSTICS_BASE_BLOCK_ENTER(level_prod,\
                               type_method_enter,\
                               type_method_exit,\
                               DIAGNOSTICS_FUNC_NAME,\
                               WHAT)
#define PROD_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT

#define PROD_ASSERT(NAME,COND)       DIAGNOSTICS_BASE_ASSERT(level_prod,NAME,COND)
#define PROD_ASSERT1(NAME,COND,WHAT) DIAGNOSTICS_BASE_ASSERT1(level_prod,NAME,COND,WHAT)

#define PROD_CHECK(NAME,COND)       DIAGNOSTICS_BASE_CHECK(level_prod,NAME,COND)
#define PROD_CHECK1(NAME,COND,WHAT) DIAGNOSTICS_BASE_CHECK1(level_prod,NAME,COND,WHAT)

#define PROD_CLASS_INVARINACE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#define PROD_CLASS_INVARINACE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#endif
