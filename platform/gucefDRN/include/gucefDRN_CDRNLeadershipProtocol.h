/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Peer ids, or numbers that belong to them */
typedef GUCEF::vector< UInt32 > TDRNPeerIdVector;

/*-------------------------------------------------------------------------*/

/**
 *  What the messages of the leader election, the member vote and the reconnect mode have in common (class SESSION,
 *  opcodes from DRN_SESSION_ROSTER, protocol 2.6): the limits and the encoding of lists. Everything read is bounded
 *  before memory is taken for it.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeadershipProtocol
{
    public:

    /** Whether the opcode is one of the parts of a session (CIDRNSessionPart), or DRN_SESSION_FORWARDED */
    static bool IsLeadershipOpcode( UInt32 opcode );

    /** Whether a member passes messages of the opcode on for another one (DRN_SESSION_FORWARDED) */
    static bool IsForwardable( UInt32 opcode );

    /** Text for a code of a CHECK, for logs and reports */
    static const char* CheckCodeToString( TDRNLeaderCheckCode code );

    /** The number of entries that follow: false above the limit, or when there are not that many bytes left */
    static bool ReadCount( CDRNWireReader& reader, UInt32& count, UInt32 maxCount );

    /** False, without taking anything, when the text is longer than maxLength bytes */
    static bool ReadBoundedString( CDRNWireReader& reader, CORE::CString& str, UInt32 maxLength );

    static bool ReadBoundedBytes( CDRNWireReader& reader, CORE::CDynamicBuffer& bytes, UInt32 maxSize );

    static void WriteNumbers( CDRNWireWriter& writer, const TDRNPeerIdVector& numbers );
    static bool ReadNumbers( CDRNWireReader& reader, TDRNPeerIdVector& numbers, UInt32 maxCount );

    static void WriteStrings( CDRNWireWriter& writer, const CORE::CString::StringVector& strings );
    static bool ReadStrings( CDRNWireReader& reader, CORE::CString::StringVector& strings, UInt32 maxCount, UInt32 maxLength );

    /** In ascending order of name; a name that comes twice is refused */
    static void WriteNamedNumbers( CDRNWireWriter& writer, const GUCEF::map< CORE::CString, UInt32 >& numbers );
    static bool ReadNamedNumbers( CDRNWireReader& reader, GUCEF::map< CORE::CString, UInt32 >& numbers, UInt32 maxCount );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */
