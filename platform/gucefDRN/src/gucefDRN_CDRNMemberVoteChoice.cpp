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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefDRN_CDRNMemberVoteChoice.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNMemberVoteChoice::CDRNMemberVoteChoice( void )
    : m_name()
    , m_effect( EFFECT_NONE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteChoice::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteString( m_name );
    writer.WriteUInt8( (UInt8) m_effect );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteChoice::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, m_name, DRN_MAX_LEADERSHIP_NAME ) )
        return false;
    UInt8 effectCode = 0;
    if ( !reader.ReadUInt8( effectCode ) || effectCode > EFFECT_END_SESSION )
        return false;
    m_effect = (TEffect) effectCode;
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNMemberVoteChoice::CDRNMemberVoteChoice( const CORE::CString& choiceName, TEffect choiceEffect )
    : m_name( choiceName )
    , m_effect( choiceEffect )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CDRNMemberVoteChoice::EffectToString( TEffect effect )
{GUCEF_TRACE;

    switch ( effect )
    {
        case EFFECT_DROP_MISSING:   return "drop_missing";
        case EFFECT_END_SESSION:    return "end_session";
        default:                    return "none";
    }
}

/*-------------------------------------------------------------------------*/

CDRNMemberVoteChoice::TEffect
CDRNMemberVoteChoice::StringToEffect( const CORE::CString& text, TEffect defaultEffect )
{GUCEF_TRACE;

    CORE::CString lower = text.Lowercase();
    if ( lower == "none" )
        return EFFECT_NONE;
    if ( lower == "drop_missing" )
        return EFFECT_DROP_MISSING;
    if ( lower == "end_session" )
        return EFFECT_END_SESSION;
    return defaultEffect;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
