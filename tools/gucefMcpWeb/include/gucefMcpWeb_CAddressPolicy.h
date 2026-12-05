/*
 *  gucefMcpWeb: MCP server with tools that search the web and read pages
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_MCPWEB_CADDRESSPOLICY_H
#define GUCEF_MCPWEB_CADDRESSPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpWeb {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Which IPv4 addresses a page may be fetched from: those of the public internet. Refused are this host, private and
 *  carrier networks, link local (cloud metadata services), multicast and the other special purpose ranges of RFC 6890,
 *  and the ranges added with Deny().
 */
class CAddressPolicy
{
    public:

    CAddressPolicy( void );

    /** Refuses a range too, "203.0.113.0/24" or one address. False when it is not a range */
    bool Deny( const GUCEF::CORE::CString& range );

    /** An exception that is allowed whatever else says, for tests that serve pages on this host. False when it is not a range */
    bool AllowForTesting( const GUCEF::CORE::CString& range );

    /** False with the reason when the address is not one of the public internet, or is not an IPv4 address in dotted form */
    bool IsAllowed( const GUCEF::CORE::CString& address, GUCEF::CORE::CString& reason ) const;

    /** Four decimal numbers separated by dots, nothing else. The result is in host byte order */
    static bool ParseIPv4( const GUCEF::CORE::CString& text, GUCEF::UInt32& address );

    private:

    struct SRange
    {
        GUCEF::UInt32 network;
        GUCEF::UInt32 mask;
    };
    typedef std::vector< SRange > TRangeVector;

    static bool ParseRange( const GUCEF::CORE::CString& text, SRange& range );
    static bool Covers( const TRangeVector& ranges, GUCEF::UInt32 address );

    TRangeVector m_denied;
    TRangeVector m_allowed;
};

/*-------------------------------------------------------------------------*/

/** Finds the IPv4 addresses of a host name */
class IHostResolver
{
    public:

    virtual ~IHostResolver() {}

    /** False when the name has no address. Called from several threads */
    virtual bool Resolve( const GUCEF::CORE::CString& host, GUCEF::CORE::CString::StringVector& addresses ) = 0;
};

/*-------------------------------------------------------------------------*/

/** The resolver of the system */
class CDnsHostResolver : public IHostResolver
{
    public:

    virtual bool Resolve( const GUCEF::CORE::CString& host, GUCEF::CORE::CString::StringVector& addresses ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPWEB_CADDRESSPOLICY_H ? */
