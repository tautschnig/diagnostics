/**
 * @file library/interface/unittest/test_system/internal_code_guard.cpp
 * @brief [LEVEL: pre-alpha] implementation of class @ref Internal_Code_Guard
 *
 * $Id: internal_code_guard.cpp,v 1.3 2003/05/21 11:37:40 christian Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

////////////////////////////////////////////////////////////////////////////////

class Internal_Code_Guard_Implementation
{
private:
    static int m_nesting_level;
public:
    static inline void enter()
    {
	++m_nesting_level;
    }

    static inline void exit()
    {
	--m_nesting_level;
    }

    static inline bool is_in_internal_code()
    {
	return m_nesting_level!=0;
    }
};

int Internal_Code_Guard_Implementation::m_nesting_level=0;

////////////////////////////////////////////////////////////////////////////////

Internal_Code_Guard::Internal_Code_Guard()
{
    Internal_Code_Guard_Implementation::enter();
}

Internal_Code_Guard::~Internal_Code_Guard()
{
    Internal_Code_Guard_Implementation::exit();
}

bool Internal_Code_Guard::is_in_internal_code()
{
    return Internal_Code_Guard_Implementation::is_in_internal_code();
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

