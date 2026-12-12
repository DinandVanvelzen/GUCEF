/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include "gucefINPUT_CInputConfigSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CInputConfigSupport::ReadFloat( const CORE::CDataNode& node, const char* name, const Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

Int32
CInputConfigSupport::ReadInt32( const CORE::CDataNode& node, const char* name, const Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputConfigSupport::ReadUInt32( const CORE::CDataNode& node, const char* name, const UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
CInputConfigSupport::ReadBool( const CORE::CDataNode& node, const char* name, const bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsBool( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

CString
CInputConfigSupport::ReadString( const CORE::CDataNode& node, const char* name, const CString& defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsString( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
CInputConfigSupport::WriteFloat( CORE::CDataNode& node, const char* name, const Float32 value, const Float32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CInputConfigSupport::WriteInt32( CORE::CDataNode& node, const char* name, const Int32 value, const Int32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CInputConfigSupport::WriteUInt32( CORE::CDataNode& node, const char* name, const UInt32 value, const UInt32 defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CInputConfigSupport::WriteBool( CORE::CDataNode& node, const char* name, const bool value, const bool defaultValue )
{GUCEF_TRACE;

    return value == defaultValue || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CInputConfigSupport::WriteString( CORE::CDataNode& node, const char* name, const CString& value )
{GUCEF_TRACE;

    return value.IsNULLOrEmpty() || node.SetAttribute( CString( name ), value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
