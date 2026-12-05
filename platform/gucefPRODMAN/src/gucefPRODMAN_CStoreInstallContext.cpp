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

#include "gucefPRODMAN_CStoreInstallContext.h"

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

CStoreInstallContext::CStoreInstallContext( void )
    : CORE::CIDataNodeSerializable()
    , m_installRoot()
    , m_nativeInstallRoot()
    , m_platform()
    , m_architecture()
    , m_arguments()
    , m_environment()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreInstallContext::CStoreInstallContext( const CStoreInstallContext& src )
    : CORE::CIDataNodeSerializable( src )
    , m_installRoot( src.m_installRoot )
    , m_nativeInstallRoot( src.m_nativeInstallRoot )
    , m_platform( src.m_platform )
    , m_architecture( src.m_architecture )
    , m_arguments( src.m_arguments )
    , m_environment( src.m_environment )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreInstallContext::~CStoreInstallContext()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreInstallContext&
CStoreInstallContext::operator=( const CStoreInstallContext& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_installRoot = src.m_installRoot;
        m_nativeInstallRoot = src.m_nativeInstallRoot;
        m_platform = src.m_platform;
        m_architecture = src.m_architecture;
        m_arguments = src.m_arguments;
        m_environment = src.m_environment;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::operator==( const CStoreInstallContext& other ) const
{GUCEF_TRACE;

    return m_installRoot == other.m_installRoot &&
           m_nativeInstallRoot == other.m_nativeInstallRoot &&
           m_platform == other.m_platform &&
           m_architecture == other.m_architecture &&
           m_arguments == other.m_arguments &&
           m_environment == other.m_environment;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::operator!=( const CStoreInstallContext& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::SetInstallRoot( const CORE::CString& value )
{GUCEF_TRACE;

    m_installRoot = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInstallContext::GetInstallRoot( void ) const
{GUCEF_TRACE;

    return m_installRoot;
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::SetNativeInstallRoot( const CORE::CString& value )
{GUCEF_TRACE;

    m_nativeInstallRoot = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInstallContext::GetNativeInstallRoot( void ) const
{GUCEF_TRACE;

    return m_nativeInstallRoot;
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::SetPlatform( const CORE::CString& value )
{GUCEF_TRACE;

    m_platform = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInstallContext::GetPlatform( void ) const
{GUCEF_TRACE;

    return m_platform;
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::SetArchitecture( const CORE::CString& value )
{GUCEF_TRACE;

    m_architecture = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInstallContext::GetArchitecture( void ) const
{GUCEF_TRACE;

    return m_architecture;
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::SetArguments( const CORE::CString::StringVector& value )
{GUCEF_TRACE;

    m_arguments = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CStoreInstallContext::GetArguments( void ) const
{GUCEF_TRACE;

    return m_arguments;
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::SetEnvironment( const CORE::CString::StringMap& value )
{GUCEF_TRACE;

    m_environment = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CStoreInstallContext::GetEnvironment( void ) const
{GUCEF_TRACE;

    return m_environment;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::GetEnvironmentValue( const CORE::CString& name, CORE::CString& value ) const
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator i = m_environment.find( name );
    if ( i == m_environment.end() )
        return false;
    value = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::HasArgument( const CORE::CString& argument ) const
{GUCEF_TRACE;

    return CProductDocumentRules::Contains( m_arguments, argument );
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::FindArgumentValue( const CORE::CString& prefix, CORE::CString& value ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_arguments.size(); ++i )
    {
        if ( m_arguments[ i ].StartsWith( prefix ) )
        {
            value = m_arguments[ i ].CutChars( prefix.Length(), true );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CStoreInstallContext::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsRelativePath( m_installRoot, false ) )
        CProductDocumentRules::AddProblem( problems, where, "the install root is not a relative VFS path" );
    if ( !m_platform.IsNULLOrEmpty() && !CProductDocumentRules::IsPlatformKey( m_platform ) )
        CProductDocumentRules::AddProblem( problems, where, "the platform \"" + m_platform + "\" is not a platform key" );
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_installRoot.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "installRoot", m_installRoot );
    if ( !m_nativeInstallRoot.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "nativeInstallRoot", m_nativeInstallRoot );
    if ( !m_platform.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "platform", m_platform );
    if ( !m_architecture.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "architecture", m_architecture );
    if ( !CProductDocumentRules::WriteList( domRootNode, "arguments", m_arguments ) )
        return false;
    PATCHER::CReleaseDocumentRules::WriteStringMap( domRootNode, "environment", m_environment );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInstallContext::Deserialize( const CORE::CDataNode& domRootNode                  ,
                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CStoreInstallContext value;
    value.m_installRoot = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "installRoot" );
    value.m_nativeInstallRoot = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "nativeInstallRoot" );
    value.m_platform = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "platform" );
    value.m_architecture = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "architecture" );
    if ( !CProductDocumentRules::ReadList( domRootNode, "arguments", 256, value.m_arguments ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadStringMap( domRootNode, "environment", 256, value.m_environment ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CStoreInstallContext::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CStoreInstallContext( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInstallContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CStoreInstallContext";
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
