
#ifndef DIAGNOSTICS__MACROS__BASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__BASE_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/logging_facility.hpp>

#include <diagnostics/macros/config.hpp>


#define DIAGNOSTICS_LOGGING_FACILITY_LOG_(LEVEL,TYPE,NAME,WHAT) \
::DIAGNOSTICS_NAMESPACE::Logging_Facility::log( \
LEVEL, \
TYPE,  \
 NAME, \
 WHAT, \
DIAGNOSTICS_BASE_FILE, \
__FILE__, \
__LINE__)


#define DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,TYPE,NAME,WHAT) \
DIAGNOSTICS_LOGGING_FACILITY_LOG_(::DIAGNOSTICS_NAMESPACE::LEVEL, ::DIAGNOSTICS_NAMESPACE::TYPE,NAME,WHAT)



#if DEBUG__LEVEL__ > 1
#  define DIAGNOSTICS_AUDIT_LOG(TYPE,NAME,WHAT) \
          DIAGNOSTICS_LOGGING_FACILITY_LOG(level_audit,TYPE,NAME,WHAT)
#else 
#  define DIAGNOSTICS_AUDIT_LOG(TYPE,NAME,WHAT) ((void)0)
#endif

#if DEBUG__LEVEL__ > 0
#  define DIAGNOSTICS_DEBUG_LOG(TYPE,NAME,WHAT) \
          DIAGNOSTICS_LOGGING_FACILITY_LOG(level_debug,TYPE,NAME,WHAT)
#else 
#  define DIAGNOSTICS_DEBUG_LOG(TYPE,NAME,WHAT) ((void)0)
#endif

#define DIAGNOSTICS_PROD_LOG(TYPE,NAME,WHAT) \
        DIAGNOSTICS_LOGGING_FACILITY_LOG(level_production,TYPE,NAME,WHAT)

#define DIAGNOSTICS_TEST_LOG(TYPE,NAME,WHAT) \
        DIAGNOSTICS_LOGGING_FACILITY_LOG(level_test,TYPE,NAME,WHAT)

////////////////////////////////////////////////////////////////////////////////

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<Type_t TYPE_ENTER,Type_t TYPE_EXIT,Level_t LEVEL,int LINE>
class Block_Guard
{
public:
    inline Block_Guard(::std::string const & name,
		       ::std::string const & what,
		       char const * const base_file_name,
		       char const * const file_name) :
	m_name(name),
	m_what(what),
	m_base_file_name(base_file_name),
	m_file_name(file_name)
    {
	::DIAGNOSTICS_NAMESPACE::Logging_Facility::log
	      (LEVEL, 
	       TYPE_ENTER,
	       m_name,
	       m_what,
	       m_base_file_name,
	       m_file_name,
	       LINE);
    }
    inline ~Block_Guard()
    {
	::DIAGNOSTICS_NAMESPACE::Logging_Facility::log
	      (LEVEL, 
	       TYPE_EXIT,
	       m_name,
	       m_what,
	       m_base_file_name,
	       m_file_name,
	       LINE);
    }
private:
    ::std::string const m_name;
    ::std::string const m_what;
    char const * const m_base_file_name;
    char const * const m_file_name;
};


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#define DIAGNOSTICS_BLOCK_ENTER(LEVEL,TYPE_ENTER,TYPE_EXIT,NAME,WHAT) \
          { ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Block_Guard< \
                          ::DIAGNOSTICS_NAMESPACE::TYPE_ENTER, \
                          ::DIAGNOSTICS_NAMESPACE::TYPE_EXIT, \
                          ::DIAGNOSTICS_NAMESPACE::LEVEL, \
                          __LINE__ > \
				internal__block_guard(NAME,WHAT, DIAGNOSTICS_BASE_FILE, __FILE__); { 
#define DIAGNOSTICS_BLOCK_EXIT } }


#if DEBUG__LEVEL__ > 1
#  define DIAGNOSTICS_AUDIT_BLOCK_ENTER(TYPE_ENTER,TYPE_EXIT,NAME,WHAT) \
             DIAGNOSTICS_BLOCK_ENTER(level_audit,TYPE_ENTER,TYPE_EXIT,NAME,WHAT)
#else 
#  define DIAGNOSTICS_AUDIT_BLOCK_ENTER(TYPE_ENTER,TYPE_EXIT,NAME,WHAT) { {
#endif

#  define DIAGNOSTICS_AUDIT_BLOCK_EXIT } }



#if DEBUG__LEVEL__ > 1
#  define DIAGNOSTICS_DEBUG_BLOCK_ENTER(TYPE_ENTER,TYPE_EXIT,NAME,WHAT) \
             DIAGNOSTICS_BLOCK_ENTER(level_debug,TYPE_ENTER,TYPE_EXIT,NAME,WHAT)
#else 
#  define DIAGNOSTICS_DEBUG_BLOCK_ENTER(TYPE_ENTER,TYPE_EXIT,NAME,WHAT) { {
#endif

#  define DIAGNOSTICS_DEBUG_BLOCK_EXIT } }




#define DIAGNOSTICS_PROD_BLOCK_ENTER(TYPE_ENTER,TYPE_EXIT,NAME,WHAT) \
             DIAGNOSTICS_BLOCK_ENTER(level_prod,TYPE_ENTER,TYPE_EXIT,NAME,WHAT)
#define DIAGNOSTICS_PROD_BLOCK_EXIT } }


#define DIAGNOSTICS_TEST_BLOCK_ENTER(TYPE_ENTER,TYPE_EXIT,NAME,WHAT) \
             DIAGNOSTICS_BLOCK_ENTER(level_test,TYPE_ENTER,TYPE_EXIT,NAME,WHAT)
#define DIAGNOSTICS_TEST_BLOCK_EXIT } }


////////////////////////////////////////////////////////////////////////////////


#define DIAGNOSTICS_ASSERT(LEVEL,NAME,COND) \
    { if(!(COND)) { \
         DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,type_failed_assertion,#NAME,#COND); \
         DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND); \
      } \
    }


#define DIAGNOSTICS_ASSERT1(LEVEL,NAME,COND,WHAT) \
    { if(!(COND)) { \
         DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,type_failed_assertion,#NAME,WHAT); \
         DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT); \
      } \
    }


////////////////////////////////////////////////////////////////////////////////

#define DIAGNOSTICS_EXCEPTIONLESS_BLOCK_ENTER(LEVEL) \
     {  \
       try { 

#define DIAGNOSTICS_EXCEPTIONLESS_BLOCK_EXIT(LEVEL,RETHROW) \
    } \
    catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { \
      DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,type_unexpected_exception,DIAGNOSTICS_EXCEPTION_NAME(e),DIAGNOSTICS_EXCEPTION_WHAT(e)); \
      if(RETHROW) throw; \
    } \
     catch(...) { \
      DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,type_unexpected_exception,"Unknown Exception",""); \
      if(RETHROW) throw; \
    } }



#define DIAGNOSTICS_THROWING_BLOCK_ENTER(LEVEL) \
     { bool internal__caught_exception=false; \
       try { 

#define DIAGNOSTICS_THROWING_BLOCK_EXIT(LEVEL,EXCEP,RETHROW) \
    } \
    catch(EXCEP & e) { internal__caught_exception=true; if(RETHROW) throw;  } \
    catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { internal__caught_exception=true; \
      DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL, \
                                       type_wrong_exception, \
                                       DIAGNOSTICS_EXCEPTION_NAME(e),\
                                       DIAGNOSTICS_EXCEPTION_WHAT(e) + " [expected " #EXCEP "]"); \
      if(RETHROW) throw; \
    } \
     catch(...) { internal__caught_exception=true; \
      DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,type_wrong_exception,"Unknown Exception",""); \
      if(RETHROW) throw; \
    } \
    if(!internal__caught_exception) { \
      DIAGNOSTICS_LOGGING_FACILITY_LOG(LEVEL,type_missing_exception,#EXCEP,""); \
    } }


DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<typename CLASS>
class Class_Invariance_Guard
{
   typedef void (CLASS::*Class_Invariance_t)() const;
public:
   inline Class_Invariance_Guard(CLASS const * const object,Class_Invariance_t const invariance) :
       m_object(*object),
       m_invariance(invariance)
    {
       (m_object.*m_invariance)();
    }
    inline ~Class_Invariance_Guard()
    {
        (m_object.*m_invariance)();
    }
private:
    CLASS const & m_object;
    Class_Invariance_t const m_invariance;
};


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#define DIAGNOSTICS_CLASS_INVARIANCE_ENTER \
          { ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Class_Invariance_Guard<Self> \
	    internal__invariance_guard(this,&Self::m_class_invariance); { 
#define DIAGNOSTICS_CLASS_INVARIANCE_EXIT } }


#endif

