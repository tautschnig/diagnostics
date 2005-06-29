/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/util/diff_generator.cpp
 *
 * @brief [LEVEL: alpha] Implementation of @ref
 * diagnostics::internal::Diff_Generator
 *
 * $Id$
 * 
 * @author Piotr Esden-Tempski
 */

#include <diagnostics/util/diff_generator.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Diff_Generator::Diff_Generator()
	: m_diff_done(false)
{
}

Diff_Generator::~Diff_Generator()
{
}

/* Interface methods */
void Diff_Generator::texta(::std::string const & texta)
{
	m_diff_done=false;

	/* Preparing texta */
	m_vtexta.clear();
	m_hasha.clear();
	p_split(m_vtexta, texta);
	p_hashmap_gen(m_hasha, m_vtexta);

#if 0
	{
		int i;
		::std::cout << "# m_vtexta #################" << ::std::endl;
		for(i=0; i<m_vtexta.size(); i++){
			::std::cout << m_vtexta[i] << ::std::endl;
		}
	}
#endif
}

void Diff_Generator::textb(::std::string const & textb)
{
	m_diff_done=false;

	/* Preparing textb */
	m_vtextb.clear();
	m_hashb.clear();
	p_split(m_vtextb, textb);
	p_hashmap_gen(m_hashb, m_vtextb);

#if 0
	{
		int i;
		::std::cout << "# m_vtextb #################" << ::std::endl;
		for(i=0; i<m_vtextb.size(); i++){
			::std::cout << m_vtextb[i] << ::std::endl;
		}
	}
#endif
}

/* Private methods */
void Diff_Generator::p_split(VText_t & vtext, ::std::string const &text)
{
	::std::string::const_iterator begin(text.begin());
	::std::string::const_iterator const end(text.end());

	// @todo slow loop -- improve
	vtext.push_back(::std::string());
	for(;begin!=end;++begin) {
		if(*begin=='\n')
			vtext.push_back(::std::string());
		else
			vtext[vtext.size()-1] += *begin;
	}
}

/* Creating very simple string hashes.
 *
 * note that ABC != ACB due to
 * 'A'*1+'B'*2+'C'*3 != 'A'*1+'C'*2+'B'*3
 *
 * We may have to use a better hashing algorithm for future?
 * hashpjw for example
 */
void Diff_Generator::p_hashmap_gen(Hash_t & hashmap, VText_t const & text)
{
	unsigned long int i(0);
	VText_t::const_iterator begin(text.begin());
	VText_t::const_iterator const end(text.end());

	hashmap.resize(text.size());
	for(;begin!=end;++begin,++i){
		unsigned long int j(1);
		::std::string::const_iterator b(begin->begin());
		::std::string::const_iterator const e(begin->end());
		for(;b!=e;++b,++j)
			hashmap[i] += static_cast<unsigned long int>(*b) *j;
	}
}

/* Use Largest Common Subsequence algorithm to create a diff
 * aka vdiff
 */
void Diff_Generator::p_do_diff() const 
{
	if(m_diff_done) return;

	// reset data immediately
	m_diff_tupel.clear();
	
	// @todo THIS IS A BUG -- I DO NOT KNOW WHAT TO DO FOR THE NEXT 2 RETURNS
	m_diff_done=true;
	
	/* 
	 * Check if we have something to diff
	 * Stop if we have nothing to check
	 */
	if(m_vtexta.size() == 0) return;
	if(m_vtextb.size() == 0) return;


	int i, j, k;
	int const m(m_hasha.size());
	int const n(m_hashb.size());
	int const size((m+2)*(n+2)); // isn't it (m+1)*(n+1) ?
	bool * const bit_matrix(new bool[size]);
	::std::vector<unsigned int> ci, ci1;

	
	// Prepare the bit_matrix
	// for(i=0; i<=m; i++){
	// 	for(j=0; j<=n; j++){
	// 		// bit_matrix[i+j*(n+2)] = true; // m+n*(n+2)
	// 		bit_matrix[i+j*(m+2)] = true; // m+n*(m+2)
	// 	}
	// }

	// Prepare the bit_matrix
	for(i=0; i<size; ++i) bit_matrix[i] = true;

	// Prepare two rows of a virtual matrix to save memory
	for(k=0; k<=n; ++k){
		ci.push_back(0);
		ci1.push_back(0);
	}

	// Prepare LCS matrix
	for(i=m; i>=0; --i){
		// Move one row down in the virtual matrix
		for(k=0; k<=n; ++k) ci1[k] = ci[k];

		for(k=0; k<=n; ++k) ci[k] = 0;

		// Populate the bit_matrix
		for(j=n; j>=0; --j) {
			if(m_hasha[i] == m_hashb[j]) 
				ci[j] = 1 + ci1[j+1];
			else {
				if(ci1[j] > ci[j+1]) {
					bit_matrix[i+j*(m+2)] = true;
					ci[j] = ci1[j];
				} else {
					bit_matrix[i+j*(m+2)] = false;
					ci[j] = ci1[j+1];
				}
			}
		}
	}

	// Create diff tupel
	i=0;
	j=0;
	
	while(i<m && j<n) {
		if(m_hasha[i] == m_hashb[j]) {
			m_diff_tupel.push_back( ::std::pair<unsigned int, unsigned int>(i, j));
			++i;
			++j;
		} else {
			if(bit_matrix[i+j*(m+2)]) 
				++i;
			else
				++j;
		}
	}
	delete[] bit_matrix;
}

void Diff_Generator::diff_text(::std::string & diff_text, bool const use_color) const
{
	p_do_diff();

	unsigned int i, j;
	unsigned int pre_first, pre_second;
	unsigned int block_first, block_second, block_big;
	unsigned int first, second;

//::std::cout << "# do_diff_text #################" << ::std::endl;

	diff_text = "";

	pre_first = pre_second = 0;

	/* 
	 * Here doing some magic so that when there is no match between the two
	 * files we still get a diff
	 */
	first = second = 0;
	--first;
	--second;

	/*
	 * Check if the first line is matching, if not then print it.
	 *
	 * We need it because the main loop prints out lines tupel+1.
	 */

	if(m_diff_tupel.size() > 0){
		if(m_diff_tupel[0].first > 0){
			p_append_composed_line(diff_text, '-', m_vtexta[0], use_color);
		}
		if(m_diff_tupel[0].second > 0){
			p_append_composed_line(diff_text, '+', m_vtextb[0], use_color);
		}
	}

	/*
	 * Main loop running through the matches and generating the appropriate +
	 * and - lines.
	 * 
	 * It is possible that this loop is not entered when there is no match
	 * between the two files.
	 */
	for(i = 0; i < m_diff_tupel.size(); i++){
		first = m_diff_tupel[i].first;
		second = m_diff_tupel[i].second;
		block_first = first-pre_first;
		block_second = second-pre_second;
//::std::cout << "pre[" << pre_first << "," << pre_second << "] " 
//			<< "tupel[" << first << "," << second << "] " 
//			<< "block[" << block_first << "," << block_second << "]" << ::std::endl;

		// Added
		if((block_first == 1) && (block_second > 1)){
			for(j=1; j<block_second; j++){
				p_append_composed_line(diff_text, '+', m_vtextb[j+pre_second], use_color);
			}
		// Deleted
		}else if((block_first > 1) && (block_second == 1)){
			for(j=1; j<block_first; j++){
				p_append_composed_line(diff_text, '-', m_vtexta[j+pre_first], use_color);
			}
		// Big change
		}else{
			if(block_first>block_second){
				block_big = block_first;
			}else{
				block_big = block_second;
			}
			for(j=1; j+pre_first<first; j++){
				p_append_composed_line(diff_text, '-', m_vtexta[j+pre_first], use_color);
			}
			for(j=1; j+pre_second<second; j++){
				p_append_composed_line(diff_text, '+', m_vtextb[j+pre_second], use_color);
			}

		}
		
		p_append_composed_line(diff_text, ' ', m_vtexta[first], use_color);

		pre_first = first;
		pre_second = second;
	}

	/*
	 * Finishing up. If there are still lines that we have not printed in one
	 * of the files we do so.
	 */
	for(i=first+1; i<m_vtexta.size(); i++){
		p_append_composed_line(diff_text, '-', m_vtexta[i], use_color);
	}
	for(i=second+1; i<m_vtextb.size(); i++){
		p_append_composed_line(diff_text, '+', m_vtextb[i], use_color);
	}

	// Remove the last newline in the text. It is one too much
	if(!diff_text.empty()) diff_text.erase(diff_text.size()-1,1);
	
//::std::cout << "# do_diff_text end #################" << ::std::endl;
	
}

void Diff_Generator::p_append_composed_line(::std::string &target, char prefix, ::std::string const &line, bool const use_color)
{
	char const * const ansi_red = "\033[31m";
	char const * const ansi_green = "\033[32m";
	char const * const ansi_reset = "\033[0m";

	char prefixs[2];

	prefixs[0] = prefix;
	prefixs[1] = '\0';

	if(use_color){
		switch(prefix){
			case '+':
				target += ansi_green;
				target += prefixs + line + ansi_reset + "\n";
				//::std::cout << ansi_green + prefixs + line + "\n" + ansi_reset << ::std::endl;
				break;
			case '-':
				target += ansi_red;
				target += prefixs + line + ansi_reset + "\n";
				//::std::cout << ansi_red + prefixs + line + "\n" + ansi_reset << ::std::endl;
				break;
			case ' ':
				target += prefixs + line + "\n";
				//::std::cout << prefixs + line + "\n" << ::std::endl;
				break;
		}
	}else{
		target += prefixs + line + "\n";
		//::std::cout << prefixs + line + "\n" << ::std::endl;
	}
}


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
