/**
 * @file diagnostics/marcos/invariance_annotation.hpp
 *
 * $Id: invariance_annotation.hpp,v 1.5 2003/06/09 23:21:30 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] @ref DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
 * and @ref DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT
 */
#ifndef DIAGNOSTICS__MACROS__INVARIANCE_GUARD_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__INVARIANCE_GUARD_HPP__INCLUDE_GUARD

// ::diagnostics::logging_facility::log
#include <diagnostics/frame/logging_facility.hpp>

// DIAGNOSTICS_BASE_CONCAT
#include <diagnostics/macros/util.hpp>

////////////////////////////////////////////////////////////////////////////////

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

/**
 * @brief Helper for Class-Invariance Checking. On construction and
 * description, the invariance is checked. The check is performed by
 * calling an argumentless void method. 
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
 * throws an exception, then the invariance's exception (if of type @a
 * BASE) is logged with (@a LEVEL,@ref TYPE_TRACE,@a NAME,@a WHAT),
 * and is discared afterwards. Execptions of type @ref Test_Exception
 * can be handled explicitly -- all other exceptions are unkown and
 * coresponding message is generated. The exception of the method is
 * rethrown.  This might lead to counter-intuitive behaviors:
 * Depending on whether an excpetion is thrown or not by the method,
 * invariance violations lead to different behaviors. However, since
 * invariance checking is used for mainly for debuging purposes, and
 * any exception thrown by an invariance check is accompanied by a
 * corresponding log-message, which indicates failure anyhow, this is
 * acceptable.  BUT IT IS NOT ACCEPTABLE TO EXPOSE SUCH A BEHAVIOR TO
 * A CLIENT OF A MODULE.
 */
#define DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER \
          do { ::DIAGNOSTICS_NAMESPACE::INTERNAL_NAMESPACE::Class_Invariance_Guard<Self> \
	    internal__invariance_guard(this,&Self::m_class_invariance); try { 


#define DIAGNOSTICS_INTERNAL_INVARIANCE_HANDLE_TE1(LEVEL,CUSTOM) \
	      catch(::diagnostics::unittest::Test_Exception & e) { \
		  DIAGNOSTICS_BASE_LOG(LEVEL, \
				       ::diagnostics::TYPE_TRACE, \
                                       CUSTOM, \
				       ::std::string("Exit by Exception -- Invariance check produced: ") + e.name(), \
				       e.what()); \
	      } 
#define DIAGNOSTICS_INTERNAL_INVARIANCE_HANDLE_TE0(LEVEL,CUSTOM) 

#define DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT(LEVEL,CUSTOM,HANDLE_TE_EXLPLICITLY,BASE,NAME,WHAT) \
          } \
          catch(...) { \
              internal__invariance_guard.no_final_check(); \
	      try { \
		  this->m_class_invariance(); \
	      } \
              DIAGNOSTICS_BASE_CONCAT(DIAGNOSTICS_INTERNAL_INVARIANCE_HANDLE_TE,HANDLE_TE_EXLPLICITLY)((LEVEL),(CUSTOM)) \
	      catch(BASE & e) { \
		  DIAGNOSTICS_BASE_LOG((LEVEL), \
				       ::diagnostics::TYPE_TRACE, \
                                       (CUSTOM), \
				       ::std::string("Exit by Exception -- Invariance check produced: ") \
                                       + NAME(e), \
				       WHAT(e)); \
	      } \
	      catch(...){ \
		  DIAGNOSTICS_BASE_LOG((LEVEL), \
				       ::diagnostics::TYPE_TRACE, \
                                       (CUSTOM), \
				       "Exit by Exception -- Invariance check produced: Unknown Exception", \
				       ""); \
	      } \
	      throw; \
	  } \
	  } while(false)


#endif
