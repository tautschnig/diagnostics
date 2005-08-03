/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/unittest/test_system/stream_test_data_adaptor.cpp
 *
 * @brief [LEVEL: alpha] implementation of @ref
 * diagnostics::unittest::Stream_Test_Data_Adaptor class
 *
 * $Id$
 * 
 * @author Christian Schallhart
 */

#include <diagnostics/unittest/test_system/stream_test_data_adaptor.hpp>

#include <diagnostics/unittest/test_exception.hpp>
#include <diagnostics/util/diff.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Stream_Test_Data_Adaptor::~Stream_Test_Data_Adaptor()
{
}

Stream_Test_Data_Adaptor::Stream_Test_Data_Adaptor(::std::istream & input,
						   ::std::ostream & output) 
    : m_input(input),
      m_output(output),
      m_mode(MODE_INTERACTIVE)
{
}

Stream_Test_Data_Adaptor::Mode_t Stream_Test_Data_Adaptor::mode() const
{
    return m_mode;
}

void Stream_Test_Data_Adaptor::mode(Mode_t const mode)
{
    m_mode=mode;
}


bool Stream_Test_Data_Adaptor::p_missing_test_data(::std::string const & id, 
						   ::std::string & data) const
{
    if(m_mode==MODE_ACCEPT) return true;
    if(m_mode==MODE_REJECT) return false;
		
    m_output << "MISSING ENTRY: ID='" << id << "'\n"
	     << "--------------------------------------------------------------------------------\n"
	     << data << "\n"
	     << "--------------------------------------------------------------------------------"
	     << ::std::endl;
	
    m_output << "Possible entries:\n" 
	     << " 'a': Accept the difference and save.\n"
	     << " 'r': Reject the difference and do not save.\n"
	     << "Proceed? [a|r]: ";

    char c_prev, c = '\n';
    bool first_run = true;
    for(;;){
	c_prev = c;
	m_input.get(c);
		
	// Remove all the newline trash that may stick in the input stream
	if(first_run && c == '\n'){
	    m_input.get(c);
	    first_run = false;
	}else if(first_run){
	    first_run = false;
	}
		
	if(m_input.eof())
	    break;

	if((c_prev=='\n') && (c=='A' || c=='a')){
	    if(m_input.get() == '\n'){
		m_output << "Accepting. As soon as you quit data will be saved to the database." << ::std::endl;
		return true;
	    }
	}else if((c_prev=='\n') && (c=='R' || c=='r')){
	    if(m_input.get() == '\n'){
		m_output << "Rejecting. Data will not be saved to the database." << ::std::endl;
		return false;
	    }
	}else if(c=='\n'){
	    m_output << "Possible entries:\n" 
		     << " 'a': Accept the difference and save.\n"
		     << " 'r': Reject the difference and do not save.\n"
		     << "Proceed? [a|r]: ";
	}
    }

    m_output << "This must not happen!" << ::std::endl;
    return false;
}
	
bool Stream_Test_Data_Adaptor::p_mismatching_test_data(::std::string const & id,
						       ::std::string const & data,
						       ::std::string & new_data) const
{
    using ::diagnostics::internal::diff_text;

    if(m_mode==MODE_ACCEPT) return true;
    if(m_mode==MODE_REJECT) return false;

    m_output << "MISSMATCHING ENTRY: ID='" << id << "'\n"
	     << "Diff:\n"
	     << "--------------------------------------------------------------------------------\n"
	     << diff_text(data, new_data, true) << "\n"
	     << "--------------------------------------------------------------------------------"
	     << ::std::endl;
    
    m_output << "Proceed? [a|r|o|n|d]: ";
    
    char c_prev, c = '\n';
    bool first_run = true;
    for(;;){
	c_prev = c;
	m_input.get(c);
	
	// Remove all the newline trash that may stick in the input stream
	if(first_run && c == '\n'){
	    m_input.get(c);
	    first_run = false;
	}else if(first_run){
	    first_run = false;
	}
		
	if(m_input.eof())
	    break;

	if((c_prev=='\n') && (c=='A' || c=='a')){
	    if(m_input.get() == '\n'){
		m_output << "Accepting. As soon as you quit data will be saved to the database." << ::std::endl;
		return true;
	    }
	}else if((c_prev=='\n') && (c=='R' || c=='r')){
	    if(m_input.get() == '\n'){
		m_output << "Rejecting. Data will not be saved to the database." << ::std::endl;
		return false;
	    }
	}else if((c_prev=='\n') && (c=='O' || c=='o')){
	    c_prev = c;
	    m_input.get(c);
	    if(c == '\n'){
		m_output << "MISSMATCHING ENTRY: ID='" << id << "'\n"
			 << "Old output:\n"
			 << "--------------------------------------------------------------------------------\n"
			 << data << "\n"
			 << "--------------------------------------------------------------------------------"
			 << ::std::endl;
		    	
		m_output << "Proceed? [a|r|o|n|d]: ";
	    }
	}else if((c_prev=='\n') && (c=='N' || c=='n')){
	    c_prev = c;
	    m_input.get(c);
	    if(c == '\n'){
		m_output << "MISSMATCHING ENTRY: ID='" << id << "'\n"
			 << "New output:\n"
			 << "--------------------------------------------------------------------------------\n"
			 << new_data << "\n"
			 << "--------------------------------------------------------------------------------"
			 << ::std::endl;
		    	
		m_output << "Proceed? [a|r|o|n|d]: ";
	    }
	}else if((c_prev=='\n') && (c=='D' || c=='d')){
	    c_prev = c;
	    m_input.get(c);
	    if(c == '\n'){
		m_output << "MISSMATCHING ENTRY: ID='" << id << "'\n"
			 << "Diff:\n"
			 << "--------------------------------------------------------------------------------\n"
			 << diff_text(data, new_data, true) << "\n"
			 << "--------------------------------------------------------------------------------"
			 << ::std::endl;
		    	
		m_output << "Proceed? [a|r|o|n|d]: ";
	    }
	}else if(c=='\n'){
	    m_output << "Possible entries:\n" 
		     << " 'a': Accept the difference and save.\n"
		     << " 'r': Reject the difference and do not save.\n"
		     << " 'o': Print the old output.\n"
		     << " 'n': Print the new output.\n"
		     << " 'd': Print the diff between the old and new output\n"
		     << "Proceed? [a|r|o|n|d]: ";
	}
    }

    m_output << "This must not happen!" << ::std::endl;
    return false;
}
	
UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;


// vim:ts=4:sw=4
