/**
 * @file diagnostics/logger/stream_logger.hpp
 *
 * @brief [LEVEL: pre-alpha] The @ref diagnostics::Stream_Logger class
 *
 * $Id: stream_logger.hpp,v 1.10 2003/07/28 19:28:49 christian Exp $
 *
 * @author Christian Schallhart
 */

#ifndef DIAGNOSTICS__STREAM_LOGGER_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__STREAM_LOGGER_HPP__INCLUDE_GUARD

// used as base class
#include <diagnostics/frame/logger.hpp>

// used in the interface by reference
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

/**
 * @class Stream_Logger diagnostics/logger/stream_logger.hpp
 *
 * @brief logs each @ref Record into a ::std::ostream by using the
 * standard operator<< of @ref Record. 
 *
 * @test library/interface/logger/stream_logger.t.cpp
 *
 * @nosubgrouping
 */
class Stream_Logger :
    public Logger
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Creation
     * @{
     */
public:
    /**
     * @brief noop
     *
     * @throw never
     */
    virtual ~Stream_Logger();
    

    /**
     * @brief constructs the logger to write onto @a stream
     *
     * @throw never
     */
    explicit Stream_Logger(::std::ostream & stream);
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Implementation of the @ref Logger Interface
     * @{
     */
public:
    /**
     * @brief write @a record onto the internal stream by using
     * operator<<, in case of an error @ref DIAGNOSTICS_PANIC_LOG is
     * invoked.
     *
     * @throw never
     */
    virtual void log(Record const & record);

    /**
     * @brief noop
     *
     * @throw never
     */
    virtual void close();
    // @}

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Encapsulated State
     * @{
     */
private:
    ::std::ostream & m_stream;
    // @}
};


DIAGNOSTICS_NAMESPACE_END;

#endif
