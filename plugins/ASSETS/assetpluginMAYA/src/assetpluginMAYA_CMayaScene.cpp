/*
 *  assetpluginMAYA: CMayaScene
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

#include "assetpluginMAYA_CMayaScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaScene::CMayaScene( void )
    : m_nodes()
    , m_byPath()
    , m_byName()
    , m_sources()
    , m_destinations()
    , m_linearUnit( "centimeter" )
    , m_angularUnit( "degree" )
    , m_timeUnit( "film" )
    , m_version()
    , m_infoKeys()
    , m_infoValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaScene::~CMayaScene()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CMayaScene::AddNode( const CORE::CString& type, const CORE::CString& name, const CORE::CString& parent )
{GUCEF_TRACE;

    const UInt32 index = (UInt32) m_nodes.size();
    m_nodes.push_back( CMayaNode( type, name, parent ) );
    UpdatePath( index, 0 );
    // the key is the name without the root namespace, the form that FindNode looks for
    CORE::CString key = name;
    while ( !key.IsNULLOrEmpty() && ':' == key.C_String()[ 0 ] )
        key = key.CutChars( 1, true );
    if ( m_byName.find( key ) == m_byName.end() )
        m_byName[ key ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

void
CMayaScene::UpdatePath( UInt32 index, UInt32 depth )
{GUCEF_TRACE;

    CMayaNode& node = m_nodes[ index ];
    CORE::CString path;
    if ( node.GetParentName().IsNULLOrEmpty() || depth > 64 )
    {
        path = "|" + node.GetName();
    }
    else
    {
        const Int32 parent = FindNode( node.GetParentName() );
        path = ( parent >= 0 && (UInt32) parent != index ? m_nodes[ parent ].GetPath() : "|" + node.GetParentName() ) + "|" + node.GetName();
    }
    node.SetPath( path );
    m_byPath[ path ] = index;
}

/*-------------------------------------------------------------------------*/

UInt32 CMayaScene::GetNodeCount( void ) const {GUCEF_TRACE; return (UInt32) m_nodes.size(); }
const CMayaNode& CMayaScene::GetNode( UInt32 index ) const {GUCEF_TRACE; return m_nodes[ index ]; }
CMayaNode& CMayaScene::GetNode( UInt32 index ) {GUCEF_TRACE; return m_nodes[ index ]; }

/*-------------------------------------------------------------------------*/

Int32
CMayaScene::FindNode( const CORE::CString& nameOrPath ) const
{GUCEF_TRACE;

    CORE::CString name = nameOrPath;
    // the root namespace of a name, ":lambert1"
    while ( !name.IsNULLOrEmpty() && ':' == name.C_String()[ 0 ] )
        name = name.CutChars( 1, true );
    if ( name.IsNULLOrEmpty() )
        return -1;
    if ( '|' == name.C_String()[ 0 ] )
    {
        GUCEF::map< CORE::CString, UInt32 >::const_iterator path = m_byPath.find( name );
        if ( path != m_byPath.end() )
            return (Int32) (*path).second;
    }
    // a path of a parent that the file gave by name only, or a name: the last part
    const Int32 bar = name.HasChar( '|', false );
    if ( bar >= 0 )
        name = name.SubstrFromRange( (UInt32) bar + 1, name.Length() );
    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_byName.find( name );
    return found != m_byName.end() ? (Int32) (*found).second : -1;
}

/*-------------------------------------------------------------------------*/

void
CMayaScene::RenameNode( UInt32 index, const CORE::CString& newName )
{GUCEF_TRACE;

    const CORE::CString oldName = m_nodes[ index ].GetName();
    m_nodes[ index ].SetName( newName );
    GUCEF::map< CORE::CString, UInt32 >::iterator old = m_byName.find( oldName );
    if ( old != m_byName.end() && (*old).second == index )
        m_byName.erase( old );
    m_byName[ newName ] = index;
    for ( size_t n=0; n<m_nodes.size(); ++n )
        if ( m_nodes[ n ].GetParentName() == oldName )
            m_nodes[ n ].SetParentName( newName );
    for ( UInt32 n=0; n<m_nodes.size(); ++n )
        UpdatePath( n, 0 );
}

/*-------------------------------------------------------------------------*/

void
CMayaScene::SetParent( UInt32 index, const CORE::CString& parent )
{GUCEF_TRACE;

    m_nodes[ index ].SetParentName( parent );
    UpdatePath( index, 0 );
}

/*-------------------------------------------------------------------------*/

void
CMayaScene::AddConnection( const CORE::CString& source, const CORE::CString& destination )
{GUCEF_TRACE;

    m_sources.push_back( source );
    m_destinations.push_back( destination );
}

/*-------------------------------------------------------------------------*/

UInt32 CMayaScene::GetConnectionCount( void ) const {GUCEF_TRACE; return (UInt32) m_sources.size(); }
const CORE::CString& CMayaScene::GetConnectionSource( UInt32 index ) const {GUCEF_TRACE; return m_sources[ index ]; }
const CORE::CString& CMayaScene::GetConnectionDestination( UInt32 index ) const {GUCEF_TRACE; return m_destinations[ index ]; }
const CORE::CString& CMayaScene::GetLinearUnit( void ) const {GUCEF_TRACE; return m_linearUnit; }
const CORE::CString& CMayaScene::GetAngularUnit( void ) const {GUCEF_TRACE; return m_angularUnit; }
const CORE::CString& CMayaScene::GetTimeUnit( void ) const {GUCEF_TRACE; return m_timeUnit; }
const CORE::CString& CMayaScene::GetVersion( void ) const {GUCEF_TRACE; return m_version; }
void CMayaScene::SetVersion( const CORE::CString& version ) {GUCEF_TRACE; m_version = version; }

/*-------------------------------------------------------------------------*/

void
CMayaScene::SetUnits( const CORE::CString& linear, const CORE::CString& angular, const CORE::CString& time )
{GUCEF_TRACE;

    if ( !linear.IsNULLOrEmpty() )
        m_linearUnit = linear;
    if ( !angular.IsNULLOrEmpty() )
        m_angularUnit = angular;
    if ( !time.IsNULLOrEmpty() )
        m_timeUnit = time;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaScene::GetUnitsPerMetre( void ) const
{GUCEF_TRACE;

    const CORE::CString unit = m_linearUnit.Lowercase();
    if ( unit == "millimeter" || unit == "mm" ) return 1000.0;
    if ( unit == "centimeter" || unit == "cm" ) return 100.0;
    if ( unit == "meter" || unit == "m" ) return 1.0;
    if ( unit == "kilometer" || unit == "km" ) return 0.001;
    if ( unit == "inch" || unit == "in" ) return 39.37007874015748;
    if ( unit == "foot" || unit == "ft" ) return 3.280839895013123;
    if ( unit == "yard" || unit == "yd" ) return 1.0936132983377078;
    if ( unit == "mile" || unit == "mi" ) return 0.0006213711922373339;
    return 0.0;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaScene::GetRadiansPerAngleUnit( void ) const
{GUCEF_TRACE;

    const CORE::CString unit = m_angularUnit.Lowercase();
    if ( unit == "radian" || unit == "rad" )
        return 1.0;
    return 3.141592653589793 / 180.0;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaScene::GetFramesPerSecond( void ) const
{GUCEF_TRACE;

    const CORE::CString unit = m_timeUnit.Lowercase();
    if ( unit == "film" ) return 24.0;
    if ( unit == "ntsc" ) return 30.0;
    if ( unit == "pal" ) return 25.0;
    if ( unit == "game" ) return 15.0;
    if ( unit == "show" ) return 48.0;
    if ( unit == "palf" ) return 50.0;
    if ( unit == "ntscf" ) return 60.0;
    if ( unit == "hour" ) return 1.0 / 3600.0;
    if ( unit == "min" ) return 1.0 / 60.0;
    if ( unit == "sec" ) return 1.0;
    if ( unit == "millisec" ) return 1000.0;
    // "12fps", "2400fps"
    const char* chars = unit.C_String();
    if ( GUCEF_NULL != chars && *chars >= '0' && *chars <= '9' )
    {
        char* end = GUCEF_NULL;
        const Float64 value = strtod( chars, &end );
        if ( GUCEF_NULL != end && 0 == strcmp( end, "fps" ) )
            return value;
    }
    return 0.0;
}

/*-------------------------------------------------------------------------*/

void
CMayaScene::AddFileInfo( const CORE::CString& key, const CORE::CString& value )
{GUCEF_TRACE;

    m_infoKeys.push_back( key );
    m_infoValues.push_back( value );
}

/*-------------------------------------------------------------------------*/

UInt32 CMayaScene::GetFileInfoCount( void ) const {GUCEF_TRACE; return (UInt32) m_infoKeys.size(); }
const CORE::CString& CMayaScene::GetFileInfoKey( UInt32 index ) const {GUCEF_TRACE; return m_infoKeys[ index ]; }
const CORE::CString& CMayaScene::GetFileInfoValue( UInt32 index ) const {GUCEF_TRACE; return m_infoValues[ index ]; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
