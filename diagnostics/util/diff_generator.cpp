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
}

void Diff_Generator::textb(::std::string const & textb)
{
	m_diff_done=false;

	/* Preparing textb */
	m_vtextb.clear();
	m_hashb.clear();
	p_split(m_vtextb, textb);
	p_hashmap_gen(m_hashb, m_vtextb);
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
 * Using hashpjw algorithm by P. J. Weinberg
 */
void Diff_Generator::p_hashmap_gen(Hash_t & hashmap, VText_t const & text)
{
	unsigned long int i(0);
	unsigned long int h, g;
	unsigned long int const hash_prime(211);
	VText_t::const_iterator begin(text.begin());
	VText_t::const_iterator const end(text.end());

	hashmap.resize(text.size());
	for(;begin!=end;++begin,++i){
		::std::string::const_iterator b(begin->begin());
		::std::string::const_iterator const e(begin->end());
		h = 0;
		for(;b!=e;++b){
			h = (h << 4) + *b;
			if((g=h&0xF0000000)){
				h ^= g>>24;
				h ^= g;
			}
		}
		hashmap[i] = h%hash_prime;
	}
}

/* Use Largest Common Subsequence algorithm to create a diff
 */
void Diff_Generator::p_do_diff() const 
{
	if(m_diff_done) return;

	// reset data immediately
	m_diff_tupel.clear();

	// at the end of this procedure, the diff will be done
	m_diff_done=true;
	
	// in either case, m_diff_tupel must be empty:
	// m_diff_tupel contains matches and in these two cases,
	// there are no matches.
	if(m_vtexta.size() == 0) return;
	if(m_vtextb.size() == 0) return;

	// local variables
	int i, j, k;
	int const m(m_hasha.size());
	int const n(m_hashb.size());
	int const size((m+1)*(n+1));
	bool * const bit_matrix(new bool[size]);
	::std::vector<unsigned int> ci, ci1;
	
	// Prepare the bit_matrix
	bool * bmi_begin = bit_matrix;
	bool * const bmi_end = &bit_matrix[size];
	for(; bmi_begin!=bmi_end; ++bmi_begin) *bmi_begin = true;

	// Prepare two rows of a virtual matrix to save memory
	for(k=0; k<=n; ++k){
		ci.push_back(0);
		ci1.push_back(0);
	}

	// Create ci and ci1 iterators
	::std::vector<unsigned int>::iterator cib;
	::std::vector<unsigned int>::const_iterator const cie(ci.end());
	::std::vector<unsigned int>::iterator ci1b;

	// Create hash map iterators
	Hash_t::const_iterator hasha_e(m_hasha.end());
	Hash_t::const_iterator hashb_e;

	// Prepare LCS matrix
	for(i=m; i>=0; --i, --hasha_e){
		// Move one row down in the virtual matrix
		cib = ci.begin();
		ci1b = ci1.begin();
		for(; cib!=cie; ++cib, ++ci1b){
			*ci1b = *cib;
			*cib = 0;
		}

		// Populate the bit_matrix
		hashb_e = m_hashb.end();
		for(j=n; j>=0; --j, --hashb_e) {
			if(*hasha_e == *hashb_e) 
				ci[j] = 1 + ci1[j+1];
			else {
				if(ci1[j] > ci[j+1]) {
					bit_matrix[i+j*(m+1)] = true;
					ci[j] = ci1[j];
				} else {
					bit_matrix[i+j*(m+1)] = false;
					ci[j] = ci1[j+1];
				}
			}
		}
	}

	// Create diff tupel
	i=0;
	j=0;
	Hash_t::const_iterator hasha_b(m_hasha.begin());
	hasha_e = m_hasha.end();
	Hash_t::const_iterator hashb_b(m_hashb.begin());
	hashb_e = m_hashb.end();
	
	while(hasha_b != hasha_e && hashb_b != hashb_e) {
		if(*hasha_b == *hashb_b) {
			m_diff_tupel.push_back(Match_t(i, j));
			++i; ++hasha_b;
			++j; ++hashb_b;
		} else {
			if(bit_matrix[i+j*(m+1)]) {
				++i; ++hasha_b;
			} else {
				++j; ++hashb_b;
			}
		}
	}

	// Cleanup
	delete[] bit_matrix;
}

void Diff_Generator::diff_text(::std::string & diff_text, bool const use_color) const
{
	p_do_diff();

	unsigned int i, j;
	unsigned int pre_first, pre_second;
	unsigned int block_first, block_second, block_big;
	unsigned int first, second;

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
	VMatch_t::const_iterator dt_b(m_diff_tupel.begin());
	VMatch_t::const_iterator const dt_e(m_diff_tupel.end());
	for(; dt_b!=dt_e; ++dt_b){
		first = dt_b->first;
		second = dt_b->second;
		block_first = first-pre_first;
		block_second = second-pre_second;

		// Added
		if((block_first == 1) && (block_second > 1)){
			for(j=1; j<block_second; ++j){
				p_append_composed_line(diff_text, '+', m_vtextb[j+pre_second], use_color);
			}
		// Deleted
		}else if((block_first > 1) && (block_second == 1)){
			for(j=1; j<block_first; ++j){
				p_append_composed_line(diff_text, '-', m_vtexta[j+pre_first], use_color);
			}
		// Big change
		}else{
			if(block_first>block_second){
				block_big = block_first;
			}else{
				block_big = block_second;
			}
			for(j=1; j+pre_first<first; ++j){
				p_append_composed_line(diff_text, '-', m_vtexta[j+pre_first], use_color);
			}
			for(j=1; j+pre_second<second; ++j){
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
	for(i=first+1; i<m_vtexta.size(); ++i){
		p_append_composed_line(diff_text, '-', m_vtexta[i], use_color);
	}
	for(i=second+1; i<m_vtextb.size(); ++i){
		p_append_composed_line(diff_text, '+', m_vtextb[i], use_color);
	}

	// Remove the last newline in the text. It is one too much
	if(!diff_text.empty()) diff_text.erase(diff_text.size()-1,1);
	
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
				break;
			case '-':
				target += ansi_red;
				target += prefixs + line + ansi_reset + "\n";
				break;
			case ' ':
				target += prefixs + line + "\n";
				break;
		}
	}else{
		target += prefixs + line + "\n";
	}
}


INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
