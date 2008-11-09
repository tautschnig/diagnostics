/*
 * Diagnostics - a unified framework for code annotation, logging,
 * program monitoring, and unit-testing.
 *
 * Copyright (C) 2002-2005 Christian Schallhart
 *               2006-2007 model.in.tum.de group
 *  
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

/**
 * @file diagnostics/doc/example/list.hpp
 *
 * @brief [Level: alpha] An example class List
 *
 * $Id: logging_facility.t.cpp,v 1.16 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__EXAMPLE__LIST_HPP
#define DIAGNOSTICS__EXAMPLE__LIST_HPP

#include "example.hpp"

#include <iostream>

EXAMPLE_NAMESPACE_BEGIN;

// forward declaration for operator declaration
template<typename T> class List;
// forward declaration for friend declaration
template<typename T> void swap(List<T> & left, List<T>  & right);


////////////////////////////////////////////////////////////////////////////////

INTERNAL_NAMESPACE_BEGIN;

// forward declaration for operator declaration
template<typename T,typename V> class Iterator;
// forward declaration for friend declaration
template<typename T,typename V> bool operator==(Iterator<T,V> const & left,Iterator<T,V> const & right);

template<typename T>
class Node
{
public:
	typedef T Value_Type_t;
private:
	typedef Node Self;
private:
	Node();
	Node(Self const & other);
	Self & operator=(Self const & other);
public:
	inline Node(Value_Type_t const & value,Self * const next)
		: m_value(value),m_next(next){}
	inline explicit Node(Value_Type_t const & value)
		: m_value(value),m_next(NULL){}
	inline ~Node() {}
	inline Value_Type_t & value() { return m_value; }
	inline void value(Value_Type_t const & value) { m_value=value; }
	inline Self * next() { return m_next; }
	inline void next(Self * const next) { m_next=next; }
private:
	Value_Type_t m_value;
	Self * m_next;
};

template<typename T,typename V>
class Iterator
{
public:
	typedef V Value_Type_t;
private:
	typedef Iterator Self;
	friend class List<Value_Type_t>;
	friend bool operator==<>(Iterator const & lhs, Iterator const & rhs);
public:
	inline Iterator() : m_next(NULL) {}
	inline Iterator(Self const & other) : m_next(other.m_next) {}
	inline explicit Iterator(Node<T> * const next) : m_next(next) {}
	inline ~Iterator() {}
	inline Self & operator=(Self const & other) { m_next=other.m_next;}
	inline Self & operator++() { m_next=m_next->next(); return *this; }
	inline Value_Type_t & operator*() const { return m_next->value(); }
private:
	Node<T> * m_next;
};

INTERNAL_NAMESPACE_END;

////////////////////////////////////////////////////////////////////////////////

/**
 * @class List<T>
 *
 * @brief A linked list to demonstrate diagnostics
 *
 * class external procedures: operator==, operator!=, swap
 * 
 * @nosubgrouping
 */
template<typename T>
class List
{
	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Types and Friends
     * @{
     */
public:
	typedef T Value_Type_t;
	typedef internal::Iterator<Value_Type_t,Value_Type_t> iterator;
	typedef internal::Iterator<Value_Type_t,Value_Type_t const> const_iterator;
private:
	typedef internal::Node<Value_Type_t> Node_t;
	typedef List Self;
	friend void swap<>(Self& lhs, Self & rhs);
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Object as a Whole
     * @{
     */
public:
	inline List();
	inline ~List();
	inline List(Self const & other);
	inline Self & operator=(Self const & other);
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Element Access and Manipulation
     * @{
     */
public:
	inline iterator begin();
	inline iterator end();	
	inline const_iterator begin() const;
	inline const_iterator end() const;
	int size() const;
	void push_front(Value_Type_t const & value);
	void insert(iterator const & iterator,Value_Type_t const & value);
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name State
     * @{
     */
private:
	Node_t * m_start;
	int m_size;
	// @}

	////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Audit Code
     * @{
     */
#if EXP_DEBUG__LEVEL__ > 1
public:
	void m_class_invariance() const
	{
		Node_t * cur(m_start);
		int count(0);
		for(;cur!=NULL;cur=cur->next(),++count);
		EXP_AUDIT_ASSERT_LOG1(Violated_Invariance,m_size==count,to_string("checekd for ", m_size,"==",count));		
	}
#endif
	// @}
};

////////////////////////////////////////////////////////////////////////////////

INTERNAL_NAMESPACE_BEGIN;

template<typename T,typename V>
inline bool operator==(Iterator<T,V> const & lhs, Iterator<T,V> const & rhs)
{
	return lhs.m_next==rhs.m_next;
}

template<typename T,typename V>
inline bool operator!=(Iterator<T,V> const & lhs,Iterator<T,V> const & rhs)
{
	return !operator==(lhs,rhs);
}

INTERNAL_NAMESPACE_END;

////////////////////////////////////////////////////////////////////////////////


template<typename T>
void swap(List<T> & lhs, List<T> & rhs)
{
	EXP_AUDIT_PROCEDURE_GUARD("");
	typename List<T>::Node_t * const start(lhs.m_start);
	int const size(lhs.m_size);
	lhs.m_start=rhs.m_start;
	lhs.m_size=rhs.m_size;
	rhs.m_start=start;
	rhs.m_size=size;
}


template<typename T>
::std::ostream & operator<<(::std::ostream & out, List<T> const & data)
{
	EXP_AUDIT_PROCEDURE_GUARD("");
	typename List<T>::const_iterator begin(data.begin());
	typename List<T>::const_iterator end(data.end());
	
	if(begin==end) 
		out << "[]";
	else {
		out << '[' << (*begin); 
		for(++begin;begin!=end;++begin) 
			out << ',' << (*begin);
		out << ']';
	}
	return out;
}


////////////////////////////////////////////////////////////////////////////////

template<typename T>
List<T>::List()
	: m_start(NULL),
	  m_size(0)
{
	EXP_AUDIT_METHOD_GUARD("");
	
	EXP_AUDIT_CLASS_INVARIANCE_ASSERT;
}

template<typename T>
List<T>::~List()
{
	EXP_AUDIT_METHOD_GUARD("");
	EXP_AUDIT_CLASS_INVARIANCE_ASSERT;
	Node_t * cur(m_start);
	while(cur!=NULL){
		Node_t * const next(cur->next());
		delete cur;
		cur=next;
	}
}

template<typename T>
List<T>::List(Self const & other)
	: m_start(NULL),
	  m_size(other.m_size)
{
	EXP_AUDIT_METHOD_GUARD("");
	Node_t * other_cur(other.m_start);

	if(other_cur==NULL) return;

	Node_t * cur(m_start=new Node_t(other_cur->value()));
	other_cur=other_cur->next();

	while(other_cur!=NULL){
		Node_t * const new_node(new Node_t(other_cur->value()));
		cur->next(new_node);
		cur=new_node;
		other_cur=other_cur->next();
	}

	EXP_AUDIT_CLASS_INVARIANCE_ASSERT;
}

template<typename T>
List<T>& List<T>::operator=(Self const & other)
{
	EXP_METHOD_GUARD("");
	List tmp(other);
	swap(tmp,*this);
	return *this;
}

template<typename T>
typename List<T>::iterator List<T>::begin()
{
	EXP_METHOD_GUARD("");
	return iterator(m_start);
}

template<typename T>
typename List<T>::iterator List<T>::end()
{
	EXP_METHOD_GUARD("");
	return iterator(NULL);
}

template<typename T>
typename List<T>::const_iterator List<T>::begin() const
{
	EXP_METHOD_GUARD("");
	return const_iterator(m_start);
}

template<typename T>
typename List<T>::const_iterator List<T>::end() const
{
	EXP_METHOD_GUARD("");
	return const_iterator(NULL);
}

template<typename T>
int List<T>::size() const
{
	EXP_METHOD_GUARD("");
	return m_size;
}


template<typename T>
void List<T>::push_front(Value_Type_t const & value)
{
	EXP_METHOD_GUARD("");
	m_start=new Node_t(value,m_start);
	++m_size;
}

template<typename T>
void List<T>::insert(iterator const & iterator, Value_Type_t const & value)
{
	EXP_METHOD_GUARD("");
	Node_t * const cur(iterator.m_next);
	cur->next(new Node_t(cur->value(),cur->next()));
	cur->value(value);
	++m_size;
}


template<typename T>
bool operator==(List<T> const & lhs, List<T> const & rhs)
{
	EXP_AUDIT_PROCEDURE_GUARD("");
	typename List<T>::const_iterator lhs_begin(lhs.begin());
	typename List<T>::const_iterator rhs_begin(rhs.begin());
	typename List<T>::const_iterator const lhs_end(lhs.end());
	typename List<T>::const_iterator const rhs_end(rhs.end());
	for(;;++lhs_begin,++rhs_begin){
		if(lhs_begin==lhs_end) return rhs_begin==rhs_end;
		if(rhs_begin==rhs_end) return false;
		if(*lhs_begin!=*rhs_begin) return false;
	}
	return true;
}

template<typename T>
inline bool operator!=(List<T> const & lhs, List<T> const & rhs)
{
	EXP_AUDIT_PROCEDURE_GUARD("");
	return !operator==(lhs,rhs);
}
 
EXAMPLE_NAMESPACE_END;

#endif
