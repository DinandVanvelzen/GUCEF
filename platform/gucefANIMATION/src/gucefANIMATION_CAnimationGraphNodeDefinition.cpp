/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <math.h>

#include "gucefANIMATION_CAnimationGraphNodeDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationGraphNodeDefinition::CAnimationGraphNodeDefinition( void )
    : id()
    , kind()
    , scope()
    , settings( CORE::CString( "node" ), GUCEF_DATATYPE_OBJECT )
    , inputs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationGraphNodeDefinition::CAnimationGraphNodeDefinition( const CORE::CString& nodeId, const CORE::CString& nodeKind, const CORE::CDataNode& nodeSettings )
    : id( nodeId )
    , kind( nodeKind )
    , scope()
    , settings( nodeSettings )
    , inputs()
{GUCEF_TRACE;

    settings.SetAttribute( "id", nodeId );
    settings.SetAttribute( "kind", nodeKind );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphNodeDefinition::HasMember( const char* name ) const
{GUCEF_TRACE;

    return GUCEF_NULL != settings.GetAttribute( CORE::CString( name ) ) || GUCEF_NULL != settings.FindChild( CORE::CString( name ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationGraphNodeDefinition::GetString( const char* name ) const
{GUCEF_TRACE;

    return settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphNodeDefinition::GetFloat( const char* name, Float32 fallback, Float32& value ) const
{GUCEF_TRACE;

    const CORE::CVariant& member = settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    if ( member.IsNULLOrEmpty() )
    {
        value = fallback;
        return true;
    }
    const Float64 number = member.AsFloat64( 1.0e300, true );
    if ( !( fabs( number ) <= 3.0e38 ) )
        return false;
    value = static_cast< Float32 >( number );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphNodeDefinition::GetBool( const char* name, bool fallback ) const
{GUCEF_TRACE;

    const CORE::CVariant& member = settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return member.IsNULLOrEmpty() ? fallback : member.AsBool( fallback, true );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CAnimationGraphNodeDefinition::GetChild( const char* name ) const
{GUCEF_TRACE;

    return settings.FindChild( CORE::CString( name ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
