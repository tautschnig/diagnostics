/**
 * @file diagnostics/marcos/base.hpp
 *
 * $Id: base.hpp,v 1.13 2003/05/11 15:54:41 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] The base macros for logging -- to be wrapped
 * again in usually conditional logging/debuging/auditing/testing
 * macros.
 */
#ifndef DIAGNOSTICS__MACROS__BASE_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__BASE_HPP__INCLUDE_GUARD

// fundamental macros such as DIAGNOSTICS_BASE_FILE.
#include <diagnostics/macros/config.hpp>

// ::diagnostics::logging_facility::log
#include <diagnostics/frame/logging_facility.hpp>


/**
 * @brief basis for all logging -- adds the basefile, file and line
 * and sends calls @ref Logging_Facility::log.
 *
 * @param LEVEL must be of type @ref Level_t
 * @param TYPE must of type @ref Type_t
 * @param NAME must be convertible to ::std::string (should represent static information)
 * @param WHAT must be convertible to ::std::string (should represent dynamic information)
 */
#define DIAGNOSTICS_BASE_LOG_(LEVEL,TYPE,NAME,WHAT) \
::DIAGNOSTICS_NAMESPACE::Logging_Facility::log( \
(LEVEL), \
(TYPE),  \
(NAME), \
(WHAT), \
DIAGNOSTICS_BASE_FILE, \
__FILE__, \
__LINE__)


/**
 * @brief differing from @ref DIAGNOSTICS_BASE_LOG_ only in that this
 * marcor adds ::DIAGNOSTICS_NAMESPACE:: to @a LEVEL and @a TYPE.
 */
#define DIAGNOSTICS_BASE_LOG(LEVEL,TYPE,NAME,WHAT) \
DIAGNOSTICS_BASE_LOG_(::DIAGNOSTICS_NAMESPACE::LEVEL, ::DIAGNOSTICS_NAMESPACE::TYPE,(NAME),(WHAT))


////////////////////////////////////////////////////////////////////////////////

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief helper for enter/exit log-messages. Constructor sends the enter,
 * destructor sends the exit record.
 */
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


/**
 * @brief Sets up block enter/exit combination. Parameters are the
 * same as in the case of @ref DIAGNOSTICS_BASE_LOG, but instead of
 * having one type, there is @a TYPE_ENTER and a @a TYPE_EXIT. OPENS A
 * NEW BLOCK.
 */
#define DIAGNOSTICS_BASE_BLOCK_ENTER(LEVEL,TYPE_ENTER,TYPE_EXIT,NAME,WHAT) \
          { ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Block_Guard< \
                          ::DIAGNOSTICS_NAMESPACE::TYPE_ENTER, \
                          ::DIAGNOSTICS_NAMESPACE::TYPE_EXIT, \
                          ::DIAGNOSTICS_NAMESPACE::LEVEL, \
                          __LINE__ > \
				internal__block_guard(NAME,WHAT, DIAGNOSTICS_BASE_FILE, __FILE__); { 
/**
 * @brief closes a DIAGNOSTICS_BASE_BLOCK_ENTER.
 */
#define DIAGNOSTICS_BASE_BLOCK_EXIT } }


////////////////////////////////////////////////////////////////////////////////

/**
 * @brief for assertions. 
 *
 * The @a COND is evaluated once, and if it is false, then (@a
 * LEVEL,@ref TYPE_FAILED_ASSERTION, # @a NAME, # @a COND) is logged
 * and @ref DIAGNOSTICS_FAILED_ASSERT_ACTION(@a LEVEL,@a NAME,@a COND)
 * is executed.
 */
#define DIAGNOSTICS_BASE_ASSERT(LEVEL,NAME,COND) \
    { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_FAILED_ASSERTION,#NAME,#COND); \
         DIAGNOSTICS_FAILED_ASSERT_ACTION(LEVEL,NAME,COND); \
      } \
    }

/**
 * @brief Differing from @ref DIAGNOSTICS_BASE_ASSERT in that it
 * allows to explicitly specify the what field.
 *
 * (@a LEVEL,@ref TYPE_FAILED_ASSERTION, # @a NAME, @a WHAT) is logged.
 */
#define DIAGNOSTICS_BASE_ASSERT1(LEVEL,NAME,COND,WHAT) \
    { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_FAILED_ASSERTION,#NAME,WHAT); \
         DIAGNOSTICS_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,WHAT); \
      } \
    }

////////////////////////////////////////////////////////////////////////////////

/**
 * @brief for cheks. Symmetric to @ref DIAGNOSTICS_BASE_ASSERT.
 */
#define DIAGNOSTICS_BASE_CHECK(LEVEL,NAME,COND) \
    { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_FAILED_CHECK,#NAME,#COND); \
         DIAGNOSTICS_FAILED_CHECK_ACTION(LEVEL,NAME,COND); \
      } \
    }

/**
 * @brief for cheks. Symmetric to @ref DIAGNOSTICS_BASE_ASSERT1.
 */
#define DIAGNOSTICS_BASE_CHECK1(LEVEL,NAME,COND,WHAT) \
    { if(!(COND)) { \
         DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_FAILED_CHECK,#NAME,WHAT); \
         DIAGNOSTICS_FAILED_CHECK_ACTION1(LEVEL,NAME,COND,WHAT); \
      } \
    }


////////////////////////////////////////////////////////////////////////////////

/**
 * @brief A block which is alleged to be non-throwing. 
 *
 * If an exception occurs a @ref TYPE_UNEXPECTED_EXCEPTION record is
 * logged. More specifically,
 * (@a LEVEL,@ref TYPE_UNEXPECTED_EXCEPTION, @ref DIAGNOSTICS_EXCEPTION_NAME, @ref DIAGNOSTICS_EXCEPTION_WHAT)
 * is logged. If @a RETHROW is true, the exception is rethrown.
 *
 */
#define DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER \
     {  \
       try { 

#if DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY == 0
#  define DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(LEVEL,RETHROW) \
    } \
    catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_UNEXPECTED_EXCEPTION,DIAGNOSTICS_EXCEPTION_NAME(e),DIAGNOSTICS_EXCEPTION_WHAT(e)); \
      if(RETHROW) throw; \
    } \
     catch(...) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_UNEXPECTED_EXCEPTION,"Unknown Exception",""); \
      if(RETHROW) throw; \
    } }
#else 
#  define DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(LEVEL,RETHROW) \
    } \
    catch(::diagnostics::unittest::Test_Exception & e) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_UNEXPECTED_EXCEPTION,e.name(),e.what()); \
      if(RETHROW) throw; \
    } \
    catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_UNEXPECTED_EXCEPTION,DIAGNOSTICS_EXCEPTION_NAME(e),DIAGNOSTICS_EXCEPTION_WHAT(e)); \
      if(RETHROW) throw; \
    } \
     catch(...) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_UNEXPECTED_EXCEPTION,"Unknown Exception",""); \
      if(RETHROW) throw; \
    } }
#endif

/**
 * @brief entering a block which is expected to throw an exception of type @a EXCEP.
 * 
 * If an exception of type @ref EXCEP occurs, no log message is
 * generated. 
 *
 * If an exception of a type not being convertible to @ref EXCEP but
 * of type @ref DIAGNOSTICS_EXCEPTION_TYPE occurs, a (@a LEVEL, @ref
 * TYPE_WRONG_EXCEPTION, @ref DIAGNOSTICS_EXCEPTION_NAME + " [expected " #EXCEP "]", @ref
 * DIAGNOSTICS_EXCEPTION_WHAT) message is logged.
 *
 * If an exception of a type not being convertible to @ref EXCEP and
 * not convertible to @ref DIAGNOSTICS_EXCEPTION_TYPE occurs, a (@a
 * LEVEL, @ref TYPE_WRONG_EXCEPTION, "Unknown Exception [expected " #EXCEP "]", "") message
 * is logged.
 *
 * In all three of the above cases, if @a RETHROW is true, the
 * exception is rethrown, elsewise it is dropped.
 *
 * If no exception is raised, then (@a LEVEL, @ref
 * TYPE_MISSING_EXCEPTION, # @a EXCEP, "") message is logged.
 *
 */
#define DIAGNOSTICS_BASE_THROWING_BLOCK_ENTER \
     { bool internal__caught_exception=false; \
       try { 

#if DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY == 0
#  define DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL,EXCEP,RETHROW) \
    } \
    catch(EXCEP & e) { internal__caught_exception=true; if(RETHROW) throw;  } \
    catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { internal__caught_exception=true; \
      DIAGNOSTICS_BASE_LOG(LEVEL, \
                           TYPE_WRONG_EXCEPTION, \
                           DIAGNOSTICS_EXCEPTION_NAME(e) + ::std::string(" [expected " #EXCEP "]"),\
                           DIAGNOSTICS_EXCEPTION_WHAT(e)); \
      if(RETHROW) throw; \
    } \
     catch(...) { internal__caught_exception=true; \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected " #EXCEP "]",""); \
      if(RETHROW) throw; \
    } \
    if(!internal__caught_exception) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_MISSING_EXCEPTION,#EXCEP,""); \
    } }
#else
#  define DIAGNOSTICS_BASE_THROWING_BLOCK_EXIT(LEVEL,EXCEP,RETHROW) \
    } \
    catch(EXCEP & e) { internal__caught_exception=true; if(RETHROW) throw;  } \
    catch(::diagnostics::unittest::Test_Exception & e) { internal__caught_exception=true; \
      DIAGNOSTICS_BASE_LOG(LEVEL, \
                           TYPE_WRONG_EXCEPTION, \
                           e.name() + ::std::string(" [expected " #EXCEP "]"),\
                           e.what()); \
      if(RETHROW) throw; \
    } \
    catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { internal__caught_exception=true; \
      DIAGNOSTICS_BASE_LOG(LEVEL, \
                           TYPE_WRONG_EXCEPTION, \
                           DIAGNOSTICS_EXCEPTION_NAME(e) + ::std::string(" [expected " #EXCEP "]"),\
                           DIAGNOSTICS_EXCEPTION_WHAT(e)); \
      if(RETHROW) throw; \
    } \
     catch(...) { internal__caught_exception=true; \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_WRONG_EXCEPTION,"Unknown Exception [expected " #EXCEP "]",""); \
      if(RETHROW) throw; \
    } \
    if(!internal__caught_exception) { \
      DIAGNOSTICS_BASE_LOG(LEVEL,TYPE_MISSING_EXCEPTION,#EXCEP,""); \
    } }
#endif

////////////////////////////////////////////////////////////////////////////////

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief Helper for Class-Invariance Checking. On construction and
 * description, the invariance is checked. The check is performed by
 * calling an argumentless void method. 
 *
 * In the case of construction, all exceptions are uncaught, in the
 * case of destruction, all exceptions are caught and a log message is
 * generated. If the exception matches @ref
 * DIAGNOSTICS_EXCEPTION_TYPE, then (@ref LEVEL_PROD, @ref
 * TYPE_TRACE,"Class_Invariance_Guard Destructor caught: " + @ref
 * DIAGNOSTICS_EXCEPTION_NAME, @ref DIAGNOSTICS_EXCEPTION_WHAT) is
 * logged. Otherwise (@ref LEVEL_PROD, @ref
 * TYPE_TRACE,"Class_Invariance_Guard Destructor caught: Unknown
 * exception,"") is logged. The concrete error case should have been
 * logged anyhow.
 *
 */
template<typename CLASS>
class Class_Invariance_Guard
{
   typedef void (CLASS::*Class_Invariance_t)() const;
public:
   inline Class_Invariance_Guard(CLASS const * const object,Class_Invariance_t const invariance);
   inline ~Class_Invariance_Guard();
   inline void no_final_check() { m_final_check=false; }
    
private:
    CLASS const & m_object;
    Class_Invariance_t const m_invariance;
    bool m_final_check;
};

template<typename CLASS>
Class_Invariance_Guard<CLASS>::Class_Invariance_Guard(CLASS const * const object,Class_Invariance_t const invariance) 
    : m_object(*object),
      m_invariance(invariance),
      m_final_check(true)
{
    (m_object.*m_invariance)();
}

template<typename CLASS>
Class_Invariance_Guard<CLASS>::~Class_Invariance_Guard()
{
    if(m_final_check) (m_object.*m_invariance)();
}


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

/**
 * @brief an invariance block. The type Self must be defined in this
 * context and has to refer to the current class. Self must have a
 * method void Self::m_class_invariance() const. This method must
 * implement the invariance check. A new block is opened.
 *
 * @attention If the block is left by an exception AND the invariance
 * throws an exception, then the invariance's exception is logged with
 * (LEVEL_TEST,TYPE_TRACE,NAME,WHAT), and is discared afterwards. The
 * exception of the method is rethrown.  This might lead to
 * counter-intuitive behaviors: Depending on whether an excpetion is
 * thrown or not by the method, invariance violations lead to
 * different behaviors. However, since invariance checking is used for
 * mainly for debuging purposes, and any exception thrown by an
 * invariance check is accompanied by a corresponding log-message,
 * which indicates failure anyhow, this is acceptable.  BUT IT IS NOT
 * ACCEPTABLE TO EXPOSE SUCH A BEHAVIOR TO A CLIENT OF A MODULE.
 */
#define DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER \
          { ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Class_Invariance_Guard<Self> \
	    internal__invariance_guard(this,&Self::m_class_invariance); try { 

#if DIAGNOSTICS_HANDLE_TEST_EXCEPTION_EXPLICITLY == 0
#  define DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT \
          } \
          catch(...) { \
              internal__invariance_guard.no_final_check(); \
	      try { \
		  this->m_class_invariance(); \
	      } \
	      catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { \
		  DIAGNOSTICS_BASE_LOG(LEVEL_TEST, \
				       TYPE_TRACE, \
				       ::std::string("Exit by Exception -- Invariance violated: ") + DIAGNOSTICS_EXCEPTION_NAME(e), \
				       DIAGNOSTICS_EXCEPTION_WHAT(e)); \
	      } \
	      catch(...){ \
		  DIAGNOSTICS_BASE_LOG(LEVEL_TEST, \
				       TYPE_TRACE, \
				       "Exit by Exception -- Invariance violated: Unknown Exception", \
				       ""); \
	      } \
	      throw; \
	  } \
	  } 
#else 
#  define DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT \
          } \
          catch(...) { \
              internal__invariance_guard.no_final_check(); \
	      try { \
		  this->m_class_invariance(); \
	      } \
	      catch(::diagnostics::unittest::Test_Exception & e) { \
		  DIAGNOSTICS_BASE_LOG(LEVEL_TEST, \
				       TYPE_TRACE, \
				       ::std::string("Exit by Exception -- Invariance violated: ") + e.name(), \
				       e.what()); \
	      } \
	      catch(DIAGNOSTICS_EXCEPTION_TYPE & e) { \
		  DIAGNOSTICS_BASE_LOG(LEVEL_TEST, \
				       TYPE_TRACE, \
				       ::std::string("Exit by Exception -- Invariance violated: ") + DIAGNOSTICS_EXCEPTION_NAME(e), \
				       DIAGNOSTICS_EXCEPTION_WHAT(e)); \
	      } \
	      catch(...){ \
		  DIAGNOSTICS_BASE_LOG(LEVEL_TEST, \
				       TYPE_TRACE, \
				       "Exit by Exception -- Invariance violated: Unknown Exception", \
				       ""); \
	      } \
	      throw; \
	  } \
	  } 
#endif

#endif

