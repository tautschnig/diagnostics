#ifndef DIAGNOSTICS__MACROS__BLOCK_GUARD_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__BLOCK_GUARD_HPP__INCLUDE_GUARD

#include <diagnostics/namespace.hpp>
#include <diagnostics/macros/base.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

template<Type_t TYPE_ENTER,Type_t TYPE_EXIT,Level_t LEVEL>
class Block_Guard
{
public:
    Block_Guard(::std::string const & name,
		::std::string const & what) :
	m_name(name),
	m_what(what)
    {
	DIAGNOSTICS_LOGGING_FACILITY_LOG_(LEVEL,TYPE_ENTER,m_name,m_what);
    }
    ~Block_Guard()
    {
	DIAGNOSTICS_LOGGING_FACILITY_LOG_(LEVEL,TYPE_EXIT,m_name,m_what);
    }
private:
    ::std::string const m_name;
    ::std::string const m_what;
};


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


#endif
