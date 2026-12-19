/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginUSD_CUsdLayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdLayer::CUsdLayer( void )
    : m_isCrate( false )
    , m_crateMajor( 0 )
    , m_crateMinor( 0 )
    , m_cratePatch( 0 )
    , m_textVersion()
    , m_paths()
    , m_specs()
    , m_pathIndex()
    , m_warnings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::Clear( void )
{GUCEF_TRACE;

    m_isCrate = false;
    m_crateMajor = m_crateMinor = m_cratePatch = 0;
    m_textVersion.Clear();
    m_paths.clear();
    m_specs.clear();
    m_pathIndex.clear();
    m_warnings.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayer::IsCrate( void ) const
{GUCEF_TRACE;

    return m_isCrate;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::SetIsCrate( bool isCrate )
{GUCEF_TRACE;

    m_isCrate = isCrate;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::GetCrateVersion( UInt8& major, UInt8& minor, UInt8& patch ) const
{GUCEF_TRACE;

    major = m_crateMajor;
    minor = m_crateMinor;
    patch = m_cratePatch;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::SetCrateVersion( UInt8 major, UInt8 minor, UInt8 patch )
{GUCEF_TRACE;

    m_crateMajor = major;
    m_crateMinor = minor;
    m_cratePatch = patch;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdLayer::GetTextVersion( void ) const
{GUCEF_TRACE;

    return m_textVersion;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::SetTextVersion( const CORE::CString& version )
{GUCEF_TRACE;

    m_textVersion = version;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdLayer::GetSpecCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_specs.size();
}

/*-------------------------------------------------------------------------*/

const CUsdPath&
CUsdLayer::GetSpecPathAt( UInt32 index ) const
{GUCEF_TRACE;

    static const CUsdPath empty;
    return index < m_paths.size() ? m_paths[ index ] : empty;
}

/*-------------------------------------------------------------------------*/

const CUsdSpec&
CUsdLayer::GetSpecAt( UInt32 index ) const
{GUCEF_TRACE;

    static const CUsdSpec empty;
    return index < m_specs.size() ? m_specs[ index ] : empty;
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayer::HasSpec( const CUsdPath& path ) const
{GUCEF_TRACE;

    return m_pathIndex.find( path.GetText() ) != m_pathIndex.end();
}

/*-------------------------------------------------------------------------*/

const CUsdSpec*
CUsdLayer::FindSpec( const CUsdPath& path ) const
{GUCEF_TRACE;

    TPathIndexMap::const_iterator i = m_pathIndex.find( path.GetText() );
    return i == m_pathIndex.end() ? GUCEF_NULL : &m_specs[ i->second ];
}

/*-------------------------------------------------------------------------*/

CUsdSpec&
CUsdLayer::GetOrAddSpec( const CUsdPath& path, CUsdSpec::ESpecType specType )
{GUCEF_TRACE;

    TPathIndexMap::const_iterator i = m_pathIndex.find( path.GetText() );
    if ( i != m_pathIndex.end() )
        return m_specs[ i->second ];
    m_pathIndex[ path.GetText() ] = (UInt32) m_specs.size();
    m_paths.push_back( path );
    m_specs.push_back( CUsdSpec() );
    m_specs.back().SetSpecType( specType );
    return m_specs.back();
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayer::GetField( const CUsdPath& path, const CORE::CString& field, CUsdValue& out ) const
{GUCEF_TRACE;

    const CUsdSpec* spec = FindSpec( path );
    const CUsdValue* value = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( field );
    if ( GUCEF_NULL == value )
        return false;
    out = *value;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::GetChildren( const CUsdPath& prim, CORE::CString::StringVector& primChildren ) const
{GUCEF_TRACE;

    primChildren.clear();
    const CUsdSpec* spec = FindSpec( prim );
    const CUsdValue* children = GUCEF_NULL == spec ? GUCEF_NULL : spec->FindField( "primChildren" );
    if ( GUCEF_NULL == children )
        return;
    for ( UInt32 i=0; i<children->GetListItemCount(); ++i )
        primChildren.push_back( children->GetListItem( i ).GetString() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUsdLayer::GetWarnings( void ) const
{GUCEF_TRACE;

    return m_warnings;
}

/*-------------------------------------------------------------------------*/

void
CUsdLayer::AddWarning( const CORE::CString& warning )
{GUCEF_TRACE;

    m_warnings.push_back( warning );
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayer::IsEquivalentTo( const CUsdLayer& other, CORE::CString& difference ) const
{GUCEF_TRACE;

    if ( m_specs.size() != other.m_specs.size() )
    {
        difference = "the layers have " + CORE::UInt32ToString( (UInt32) m_specs.size() ) + " and " + CORE::UInt32ToString( (UInt32) other.m_specs.size() ) + " specs";
        return false;
    }
    for ( size_t i=0; i<m_specs.size(); ++i )
    {
        const CUsdSpec* found = other.FindSpec( m_paths[ i ] );
        if ( GUCEF_NULL == found )
        {
            difference = "the spec " + m_paths[ i ].GetText() + " is missing in the other layer";
            return false;
        }
        if ( found->GetSpecType() != m_specs[ i ].GetSpecType() || found->GetFieldCount() != m_specs[ i ].GetFieldCount() )
        {
            difference = "the spec " + m_paths[ i ].GetText() + " differs in spec type or number of fields";
            return false;
        }
        for ( UInt32 f=0; f<m_specs[ i ].GetFieldCount(); ++f )
        {
            const CUsdValue* otherValue = found->FindField( m_specs[ i ].GetFieldName( f ) );
            if ( GUCEF_NULL == otherValue )
            {
                difference = "the field " + m_specs[ i ].GetFieldName( f ) + " of " + m_paths[ i ].GetText() + " is missing in the other layer";
                return false;
            }
            if ( !( *otherValue == m_specs[ i ].GetFieldValue( f ) ) )
            {
                difference = "the field " + m_specs[ i ].GetFieldName( f ) + " of " + m_paths[ i ].GetText() + " differs: " + m_specs[ i ].GetFieldValue( f ).ToDebugString() + " and " + otherValue->ToDebugString();
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
