
#include <diagnostics/std_exception.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Std_Exception::~Std_Exception()
{
}

::std::string const & Std_Exception::what() const throw()
{
    return m_what;
}



DIAGNOSTICS_NAMESPACE_END;
