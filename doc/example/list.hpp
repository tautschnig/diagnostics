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
 * @brief [Level: alpha] An example class list.hpp
 *
 * $Id: logging_facility.t.cpp,v 1.16 2005/06/23 09:54:20 esdentem Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__EXAMPLE__LIST_HPP
#define DIAGNOSTICS__EXAMPLE__LIST_HPP

#include "example.hpp"

EXAMPLE_NAMESPACE_BEGIN;


INTERNAL_NAMESPACE_BEGIN;

// forward declaration for operator declaration
template<typename T> class Iterator;
// forward declaration for friend declaration
template<typename T> bool operator==(Iterator<T> const & left,Iterator<T> const & right);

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
	inline Self * next() { return m_next; }
	inline void next(Self * const next) { m_next=next; }
private:
	Value_Type_t m_value;
	Self * m_next;
};

template<typename T>
class Iterator
{
public:
	typedef T Value_Type_t;
private:
	typedef Iterator Self;
public:
	inline Iterator() : m_next(NULL) {}
	inline Iterator(Self const & other) : m_next(other.m_next) {}
	inline explicit Iterator(Node<T> * const next) : m_next(next) {}
	inline ~Iterator() {}
	inline Self & operator=(Self const & other) { m_next=other.m_next;}
	inline Self & operator++() { m_next=m_next->next(); return *this; }
	inline Value_Type_t & operator*() const { return m_next->value(); }
	inline bool is_end() const { return m_next==NULL; }
	friend bool operator==<>(Iterator const & lhs, Iterator const & rhs);
private:
	Node<T> * m_next;
};

INTERNAL_NAMESPACE_END;

// forward declaration for operator declaration
template<typename T> class List;
// forward declaration for friend declaration
template<typename T> bool operator==(List<T> const & left, List<T> const & right);


template<typename T>
class List
{
public:
	typedef T Value_Type_t;
	typedef internal::Node<Value_Type_t> Node_t;
	typedef internal::Iterator<Value_Type_t> iterator;
private:
	typedef List Self;

public:
	inline List();
	~List();
	List(Self const & other);
	Self & operator=(Self const & other);
	friend bool operator==<>(Self const & lhs, Self const & rhs);

public:
	void push_front(Value_Type_t const & value);
	inline iterator begin();
	inline iterator end();	
	
private:
	Node_t * m_start;
};

////////////////////////////////////////////////////////////////////////////////

INTERNAL_NAMESPACE_BEGIN;

template<typename T>
inline bool operator==(Iterator<T> const & lhs, Iterator<T> const & rhs)
{
	return lhs.m_next==rhs.m_next;
}

template<typename T>
inline bool operator!=(Iterator<T> const & lhs,Iterator<T> const & rhs)
{
	return !operator==(lhs,rhs);
}

INTERNAL_NAMESPACE_END;

////////////////////////////////////////////////////////////////////////////////

template<typename T>
List<T>::List()
	: m_start(NULL)
{
}

template<typename T>
List<T>::~List()
{
	Node_t * cur(m_start);
	while(cur!=NULL){
		Node_t * const next(cur->next());
		delete cur;
		cur=next;
	}
}

template<typename T>
List<T>& List<T>::operator=(Self const & other)
{
	Node_t * cur(m_start);
	while(cur!=NULL){
		Node_t * const next(cur->next());
		delete cur;
		cur=next;
	}
	Node_t * other_cur(other->m_start);

	if(other_cur==NULL) {
		m_start=NULL;
		return;
	}

	m_start=cur=new Node_t(other_cur->value());
	other_cur=other_cur->next();

	while(other_cur!=NULL){
		Node_t * const new_node(new Node_t(other_cur->value()));
		cur->next(new_node);
		cur=new_node;
		other_cur=other_cur->next();
	}
	
}

template<typename T>
typename List<T>::iterator List<T>::begin()
{
	return iterator(m_start);
}

template<typename T>
typename List<T>::iterator List<T>::end()
{
	return iterator(NULL);
}

template<typename T>
void List<T>::push_front(Value_Type_t const & value)
{
	m_start=new Node_t(value,m_start);
}


template<typename T>
bool operator==(List<T> const & lhs, List<T> const & rhs)
{
	typename List<T>::Node_t * lhs_cur(lhs->m_start);
	typename List<T>::Node_t * rhs_cur(rhs->m_start);
	for(;;){
		if(lhs_cur==NULL) return rhs_cur==NULL;
		if(rhs_cur==NULL) return false;
		if(lhs_cur->value()!=rhs_cur->value()) return false;
	}

	return true;
}

template<typename T>
inline bool operator!=(List<T> const & lhs, List<T> const & rhs)
{
	return !operator==(lhs,rhs);
}
 
EXAMPLE_NAMESPACE_END;

#endif
