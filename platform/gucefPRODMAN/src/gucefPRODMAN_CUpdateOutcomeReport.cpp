/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CUpdateOutcomeReport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateOutcomeReport::CUpdateOutcomeReport( void )
    : CORE::CIDataNodeSerializable()
    , m_productId()
    , m_channel()
    , m_jobKind()
    , m_success( false )
    , m_cancelled( false )
    , m_outcome()
    , m_error()
    , m_fromSequence( 0 )
    , m_toSequence( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateOutcomeReport::CUpdateOutcomeReport( const CUpdateOutcomeReport& src )
    : CORE::CIDataNodeSerializable( src )
    , m_productId( src.m_productId )
    , m_channel( src.m_channel )
    , m_jobKind( src.m_jobKind )
    , m_success( src.m_success )
    , m_cancelled( src.m_cancelled )
    , m_outcome( src.m_outcome )
    , m_error( src.m_error )
    , m_fromSequence( src.m_fromSequence )
    , m_toSequence( src.m_toSequence )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateOutcomeReport::~CUpdateOutcomeReport()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateOutcomeReport&
CUpdateOutcomeReport::operator=( const CUpdateOutcomeReport& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_productId = src.m_productId;
        m_channel = src.m_channel;
        m_jobKind = src.m_jobKind;
        m_success = src.m_success;
        m_cancelled = src.m_cancelled;
        m_outcome = src.m_outcome;
        m_error = src.m_error;
        m_fromSequence = src.m_fromSequence;
        m_toSequence = src.m_toSequence;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOutcomeReport::operator==( const CUpdateOutcomeReport& other ) const
{GUCEF_TRACE;

    return m_productId == other.m_productId &&
           m_channel == other.m_channel &&
           m_jobKind == other.m_jobKind &&
           m_success == other.m_success &&
           m_cancelled == other.m_cancelled &&
           m_outcome == other.m_outcome &&
           m_error == other.m_error &&
           m_fromSequence == other.m_fromSequence &&
           m_toSequence == other.m_toSequence;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOutcomeReport::operator!=( const CUpdateOutcomeReport& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetProductId( const CORE::CString& value )
{GUCEF_TRACE;

    m_productId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOutcomeReport::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetChannel( const CORE::CString& value )
{GUCEF_TRACE;

    m_channel = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOutcomeReport::GetChannel( void ) const
{GUCEF_TRACE;

    return m_channel;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetJobKind( const CORE::CString& value )
{GUCEF_TRACE;

    m_jobKind = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOutcomeReport::GetJobKind( void ) const
{GUCEF_TRACE;

    return m_jobKind;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetSuccess( bool value )
{GUCEF_TRACE;

    m_success = value;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOutcomeReport::GetSuccess( void ) const
{GUCEF_TRACE;

    return m_success;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetCancelled( bool value )
{GUCEF_TRACE;

    m_cancelled = value;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOutcomeReport::GetCancelled( void ) const
{GUCEF_TRACE;

    return m_cancelled;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetOutcome( const CORE::CString& value )
{GUCEF_TRACE;

    m_outcome = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOutcomeReport::GetOutcome( void ) const
{GUCEF_TRACE;

    return m_outcome;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetError( const CORE::CString& value )
{GUCEF_TRACE;

    m_error = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOutcomeReport::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetFromSequence( UInt64 value )
{GUCEF_TRACE;

    m_fromSequence = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CUpdateOutcomeReport::GetFromSequence( void ) const
{GUCEF_TRACE;

    return m_fromSequence;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::SetToSequence( UInt64 value )
{GUCEF_TRACE;

    m_toSequence = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CUpdateOutcomeReport::GetToSequence( void ) const
{GUCEF_TRACE;

    return m_toSequence;
}

/*-------------------------------------------------------------------------*/

void
CUpdateOutcomeReport::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_productId ) )
        CProductDocumentRules::AddProblem( problems, where, "the product id \"" + m_productId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsMultilineText( m_error, 4096, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the error is not valid text" );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOutcomeReport::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_productId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "productId", m_productId );
    if ( !m_channel.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "channel", m_channel );
    if ( !m_jobKind.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "jobKind", m_jobKind );
    domRootNode.SetAttribute( "success", m_success );
    domRootNode.SetAttribute( "cancelled", m_cancelled );
    if ( !m_outcome.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "outcome", m_outcome );
    if ( !m_error.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "error", m_error );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "fromSequence", m_fromSequence );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "toSequence", m_toSequence );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOutcomeReport::Deserialize( const CORE::CDataNode& domRootNode                  ,
                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CUpdateOutcomeReport value;
    value.m_productId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "productId" );
    value.m_channel = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    value.m_jobKind = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "jobKind" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "success", false, value.m_success ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "cancelled", false, value.m_cancelled ) )
        return false;
    value.m_outcome = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "outcome" );
    value.m_error = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "error" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "fromSequence", false, 0, value.m_fromSequence ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "toSequence", false, 0, value.m_toSequence ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CUpdateOutcomeReport::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CUpdateOutcomeReport( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOutcomeReport::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateOutcomeReport";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
