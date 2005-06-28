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
 * diagnostics::unittest::Diff_Generator
 *
 * $Id:$
 * 
 * @author Piotr Esden-Tempski
 */

#include <diagnostics/util/diff_generator.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Diff_Generator::Diff_Generator()
{
}

Diff_Generator::~Diff_Generator(){
}

/* The actual interface diff method
 */
::std::string Diff_Generator::diff(::std::string const &texta, ::std::string const &textb, bool const use_color)
{
	/* Preparing texta */
	vtexta.clear();
	split(vtexta, texta);
	hasha.clear();
	hashmap_gen(hasha, vtexta);
	
	/* Preparing textb */
	vtextb.clear();
	split(vtextb, textb);
	hashb.clear();
	hashmap_gen(hashb, vtextb);

	/* Create diff data */
	do_diff(use_color);
	
	/* Create diff text */
	do_diff_text(use_color);

	return diff_text;
}

void Diff_Generator::split(::std::vector< ::std::string> &vtext, ::std::string const &text){
	int i;

	vtext.push_back(::std::string());
	for(i=0; i<text.size(); i++){
		if(text[i]=='\n'){
			vtext.push_back(::std::string());
		}else{
			vtext[vtext.size()-1] += text[i];
		}
	}
}

/* Creating very simple string hashes.
 *
 * note that ABC != ACB due to
 * 'A'*1+'B'*2+'C'*3 != 'A'*1+'C'*2+'B'*3
 *
 * We may have to use a better hashing algorithm for future?
 */
void Diff_Generator::hashmap_gen(::std::vector<unsigned long int> &hashmap, ::std::vector< ::std::string> const &text){
	int i, j;
	
	hashmap.resize(text.size());
	for(i=0; i<text.size(); i++){
		for(j=0; j<text[i].size(); j++){
			hashmap[i] += static_cast<unsigned long int>(text[i][j]) * 
						  static_cast<unsigned long int>(j);
		}
	}
}

/* Use Largest Common Subsequence algorithm to create a diff
 * aka vdiff
 */
void Diff_Generator::do_diff(bool const use_color){
	int i, j, k;
	int m = hasha.size();
	int n = hashb.size();
	bool *bit_matrix = new bool[(m+2)*(n+2)];
	::std::vector<int> ci, ci1;

	// Prepare the bit_matrix
	for(i=0; i<=m; i++){
		for(j=0; j<=n; j++){
			bit_matrix[i+j*(n+2)] = true;
		}
	}

	// Prepare two rows of a virtual matrix to save memory
	for(k=0; k<=n; k++){
		ci.push_back(0);
		ci1.push_back(0);
	}

	// Prepare LCS matrix
	for(i=m; i>=0; i--){
		// Move one row down in the virtual matrix
		for(k=0; k<=n; k++){
			ci1[k] = ci[k];
		}

		for(k=0; k<=n; k++){
			ci[k] = 0;
		}

		// Populate the bit_matrix
		for(j=n; j>=0; j--){
			if(hasha[i] == hashb[j]){
				ci[j] = 1 + ci1[j+1];
			}else{
				if(ci1[j] > ci[j+1]){
					bit_matrix[i+j*(n+2)] = true;
					ci[j] = ci1[j];
				}else{
					bit_matrix[i+j*(n+2)] = false;
					ci[j] = ci1[j+1];
				}
			}
		}
	}

	// Create diff tupel
	diff_tupel.clear();
	i=0;
	j=0;
	
	while(i<m && j<n){
		if(hasha[i] == hashb[j]){
			diff_tupel.push_back( ::std::pair<int, int>(i, j));
			i++;
			j++;
		}else{
			if(bit_matrix[i+j*(n+2)]){
				i++;
			}else{
				j++;
			}
		}
	}

}

void Diff_Generator::do_diff_text(bool const use_color){
	int i, j;
	int pre_first, pre_second;
	int first, second;
	int block_first, block_second, block_big;

	diff_text = "";

	pre_first = pre_second = 0;
	first = second = -1;
	for(i = 0; i < diff_tupel.size(); i++){
		first = diff_tupel[i].first;
		second = diff_tupel[i].second;
		block_first = first-pre_first;
		block_second = second-pre_second;

		// Added
		if((block_first == 1) && (block_second > 1)){
			for(j=1; j<block_second; j++){
				append_composed_line(diff_text, '+', vtextb[j+pre_second], use_color);
			}
		// Deleted
		}else if((block_first > 1) && (block_second == 1)){
			for(j=1; j<block_first; j++){
				append_composed_line(diff_text, '-', vtexta[j+pre_first], use_color);
			}
		// Big change
		}else{
			if(block_first>block_second){
				block_big = block_first;
			}else{
				block_big = block_second;
			}
			for(j=1; j+pre_first<first; j++){
				append_composed_line(diff_text, '-', vtexta[j+pre_first], use_color);
			}
			for(j=1; j+pre_second<second; j++){
				append_composed_line(diff_text, '+', vtextb[j+pre_second], use_color);
			}

		}
		
		append_composed_line(diff_text, ' ', vtextb[first], use_color);

		pre_first = first;
		pre_second = second;
	}

	for(i=first+1; i<vtexta.size(); i++){
		append_composed_line(diff_text, '-', vtexta[i], use_color);
	}
	for(i=second+1; i<vtextb.size(); i++){
		append_composed_line(diff_text, '+', vtextb[i], use_color);
	}
		
}

void Diff_Generator::append_composed_line(::std::string &target, char prefix, ::std::string const &line, bool const use_color){
	char prefixs[2];

	prefixs[0] = prefix;
	prefixs[1] = '\0';

	if(use_color){
		switch(prefix){
			case '+':
				target += ansi_green + prefixs + line + "\n" + ansi_reset;
				break;
			case '-':
				target += ansi_red + prefixs + line + "\n" + ansi_reset;
				break;
			case ' ':
				target += prefixs + line + "\n";
				break;
		}
	}else{
		target += prefixs + line + "\n";
	}
}

::std::string const Diff_Generator::ansi_red = "\033[31m";
::std::string const Diff_Generator::ansi_green = "\033[32m";
::std::string const Diff_Generator::ansi_reset = "\033[0m";

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

// vim:ts=4:sw=4
