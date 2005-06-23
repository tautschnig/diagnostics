/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/interface/unittest/name_separators.cpp 
 *
 * @brief [LEVEL: alpha] Implementation of @ref
 * diagnostics::unittest::name_adheres_convention, @ref
 * diagnostics::unittest::path_adheres_convention, and @ref
 * diagnostics::unittest::mask_adheres_convention
 *
 * $Id: name_separators.cpp,v 1.5 2005/06/23 09:54:24 esdentem Exp $
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/name_separators.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

bool name_adheres_convention(::std::string const & name)
{
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0]))
	return false;
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR))
	return false;
    if(::std::string::npos!=name.find(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK[0]))
	return false;
    return true;
}


bool path_adheres_convention(::std::string const & path)
{
    // must begin with a '/' (DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)
    if(path.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0])!=0) 
	return false;
    
    // is not allowed to conatain '//' (DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)
    if(path.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)!= ::std::string::npos)
	return false;

    // is not allowed to conatain '*' (DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK)
    if(path.find(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK[0])!= ::std::string::npos)
	return false;

    // is not allowed to end with '/' (DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)
    if(path.rfind(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0])==path.size()-1)
	return false;

    // is not allowed to contain a CASE_SEPERATOR directly followed by another one.
    // at the moment, that's the same as the previous check -- but who knows.... the future.
    //if(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR !=
    // DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)
    //    if(path.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR 
    //		     DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)!= ::std::string::npos)
    //return false;

    return true;
}

bool mask_adheres_convention(::std::string const & mask)
{
    // must begin with a '/' (DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)
    if(mask.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0])!=0) 
	return false;
    
    // is not allowed to conatain '//' (DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)
    if(mask.find(DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)!= ::std::string::npos)
	return false;

    ::std::string::size_type const size(mask.size()-1);

    // is not allowed to end with '/' (DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)
    if(mask.rfind(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0])==size)
	return false;

    ::std::string::size_type pos(mask.find(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK[0]));
    for(;pos!= ::std::string::npos ; pos=mask.find(DIAGNOSTICS_UNITTEST_TEST_CASE_ASTERISK[0],pos+1)){
	// it can't be the first string, the
	// DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR must come
	// first
	if(mask[pos-1]!=DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0])
	    return false;
	if(pos<size){
	    if(mask[pos+1]!=DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR[0])
		return false;
	}
    }
    

    //// is not allowed to contain a CASE_SEPERATOR directly followed by another one.
    //// at the moment, that's the same as the previous check -- but who knows.... the future.
    //if(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR !=
    //   DIAGNOSTICS_UNITTEST_TEST_DATA_NAME_SEPARATOR)
    //	if(mask.find(DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR 
    //		     DIAGNOSTICS_UNITTEST_TEST_CASE_NAME_SEPARATOR)!= ::std::string::npos)
    //     return false;
    //

    return true;
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
