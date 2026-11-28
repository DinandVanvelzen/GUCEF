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

#include "gucefPRODMAN_CStoreLaunchPlan.h"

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

CStoreLaunchPlan::CStoreLaunchPlan( void )
    : CORE::CIDataNodeSerializable()
    , m_kind()
    , m_uri()
    , m_arguments()
    , m_environment()
    , m_detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreLaunchPlan::CStoreLaunchPlan( const CStoreLaunchPlan& src )
    : CORE::CIDataNodeSerializable( src )
    , m_kind( src.m_kind )
    , m_uri( src.m_uri )
    , m_arguments( src.m_arguments )
    , m_environment( src.m_environment )
    , m_detail( src.m_detail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreLaunchPlan::~CStoreLaunchPlan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreLaunchPlan&
CStoreLaunchPlan::operator=( const CStoreLaunchPlan& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_kind = src.m_kind;
        m_uri = src.m_uri;
        m_arguments = src.m_arguments;
        m_environment = src.m_environment;
        m_detail = src.m_detail;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CStoreLaunchPlan::operator==( const CStoreLaunchPlan& other ) const
{GUCEF_TRACE;

    return m_kind == other.m_kind &&
           m_uri == other.m_uri &&
           m_arguments == other.m_arguments &&
           m_environment == other.m_environment &&
           m_detail == other.m_detail;
}

/*-------------------------------------------------------------------------*/

bool
CStoreLaunchPlan::operator!=( const CStoreLaunchPlan& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CStoreLaunchPlan::SetKind( const CORE::CString& value )
{GUCEF_TRACE;

    m_kind = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreLaunchPlan::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CStoreLaunchPlan::SetUri( const CORE::CString& value )
{GUCEF_TRACE;

    m_uri = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreLaunchPlan::GetUri( void ) const
{GUCEF_TRACE;

    return m_uri;
}

/*-------------------------------------------------------------------------*/

void
CStoreLaunchPlan::SetArguments( const CORE::CString::StringVector& value )
{GUCEF_TRACE;

    m_arguments = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CStoreLaunchPlan::GetArguments( void ) const
{GUCEF_TRACE;

    return m_arguments;
}

/*-------------------------------------------------------------------------*/

void
CStoreLaunchPlan::SetEnvironment( const CORE::CString::StringMap& value )
{GUCEF_TRACE;

    m_environment = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CStoreLaunchPlan::GetEnvironment( void ) const
{GUCEF_TRACE;

    return m_environment;
}

/*-------------------------------------------------------------------------*/

void
CStoreLaunchPlan::SetDetail( const CORE::CString& value )
{GUCEF_TRACE;

    m_detail = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreLaunchPlan::GetDetail( void ) const
{GUCEF_TRACE;

    return m_detail;
}

/*-------------------------------------------------------------------------*/

const CORE::CString CStoreLaunchPlan::KindDirect = "direct";
const CORE::CString CStoreLaunchPlan::KindStoreUri = "store-uri";
const CORE::CString CStoreLaunchPlan::KindChildProcess = "child-process";

/*-------------------------------------------------------------------------*/

bool CStoreLaunchPlan::IsDirect( void ) const {GUCEF_TRACE; return m_kind == KindDirect; }
bool CStoreLaunchPlan::IsStoreUri( void ) const {GUCEF_TRACE; return m_kind == KindStoreUri; }
bool CStoreLaunchPlan::IsChildProcess( void ) const {GUCEF_TRACE; return m_kind == KindChildProcess; }

/*-------------------------------------------------------------------------*/

void
CStoreLaunchPlan::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !IsDirect() && !IsStoreUri() && !IsChildProcess() )
        CProductDocumentRules::AddProblem( problems, where, "the kind of the launch plan is \"" + m_kind + "\"" );
    if ( IsStoreUri() && !CProductDocumentRules::IsText( m_uri, CProductDocumentRules::MaxUrlBytes, false ) )
        CProductDocumentRules::AddProblem( problems, where, "a launch plan through the store needs a URI" );
}

/*-------------------------------------------------------------------------*/

bool
CStoreLaunchPlan::Serialize( CORE::CDataNode& domRootNode                        ,
                    const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_kind.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "kind", m_kind );
    if ( !m_uri.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "uri", m_uri );
    if ( !CProductDocumentRules::WriteList( domRootNode, "arguments", m_arguments ) )
        return false;
    PATCHER::CReleaseDocumentRules::WriteStringMap( domRootNode, "environment", m_environment );
    if ( !m_detail.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "detail", m_detail );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStoreLaunchPlan::Deserialize( const CORE::CDataNode& domRootNode                  ,
                    const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CStoreLaunchPlan value;
    value.m_kind = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "kind" );
    value.m_uri = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "uri" );
    if ( !CProductDocumentRules::ReadList( domRootNode, "arguments", 256, value.m_arguments ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadStringMap( domRootNode, "environment", 256, value.m_environment ) )
        return false;
    value.m_detail = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "detail" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CStoreLaunchPlan::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CStoreLaunchPlan( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreLaunchPlan::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CStoreLaunchPlan";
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
