/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */


#include "gucefBEHAVETREE_CBehaveConfigSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CBehaveConfigSupport::ReadFloat( const CORE::CDataNode& node, const char* name, const Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

Int32
CBehaveConfigSupport::ReadInt32( const CORE::CDataNode& node, const char* name, const Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaveConfigSupport::ReadUInt32( const CORE::CDataNode& node, const char* name, const UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt64
CBehaveConfigSupport::ReadUInt64( const CORE::CDataNode& node, const char* name, const UInt64 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsUInt64( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::ReadBool( const CORE::CDataNode& node, const char* name, const bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsBool( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

CString
CBehaveConfigSupport::ReadString( const CORE::CDataNode& node, const char* name, const CString& defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsString( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CBehaveConfigSupport::ReadVector( const CORE::CDataNode& node, const char* name, const MATH::TFloat32Vector3D& defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.FindChild( CString( name ) );
    if ( GUCEF_NULL == child )
        return defaultValue;
    return MATH::TFloat32Vector3D( ReadFloat( *child, "x", defaultValue.x ) ,
                                   ReadFloat( *child, "y", defaultValue.y ) ,
                                   ReadFloat( *child, "z", defaultValue.z ) );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteFloat( CORE::CDataNode& node, const char* name, const Float32 value, const Float32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteInt32( CORE::CDataNode& node, const char* name, const Int32 value, const Int32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteUInt32( CORE::CDataNode& node, const char* name, const UInt32 value, const UInt32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteUInt64( CORE::CDataNode& node, const char* name, const UInt64 value, const UInt64 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteBool( CORE::CDataNode& node, const char* name, const bool value, const bool defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteString( CORE::CDataNode& node, const char* name, const CString& value )
{GUCEF_TRACE;

    return value.IsNULLOrEmpty() || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteText( CORE::CDataNode& node, const char* name, const CString& value, const CString& defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteVector( CORE::CDataNode& node, const char* name, const MATH::TFloat32Vector3D& value, const MATH::TFloat32Vector3D& defaultValue )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return true;
    CORE::CDataNode* child = node.AddChild( CString( name ), GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == child )
        return false;
    return child->SetAttribute( "x", value.x ) && child->SetAttribute( "y", value.y ) && child->SetAttribute( "z", value.z );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveConfigSupport::WriteTree( CORE::CDataNode& node, const char* name, const CORE::CDataNode& source )
{GUCEF_TRACE;

    if ( 0 == source.GetAttCount() && 0 == source.GetNrOfDirectChildNodes() && source.GetValue().IsNULLOrEmpty() )
        return true;
    CORE::CDataNode* child = node.AddChild( source );
    if ( GUCEF_NULL == child )
        return false;
    child->SetName( CString( name ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBehaveConfigSupport::ReadTree( const CORE::CDataNode& node, const char* name, CORE::CDataNode& target )
{GUCEF_TRACE;

    target.Clear();
    const CORE::CDataNode* child = node.FindChild( CString( name ) );
    if ( GUCEF_NULL != child )
        target = *child;
    target.SetName( CString( name ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
