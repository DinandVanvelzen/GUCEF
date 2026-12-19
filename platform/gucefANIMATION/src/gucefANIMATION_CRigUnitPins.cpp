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

#include "gucefANIMATION_CRigUnitPins.h"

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

CRigUnitPins::CRigUnitPins( void )
    : m_inputs()
    , m_outputs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitPins::~CRigUnitPins()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigUnitPins::FindType( const CORE::CString& token, TRigValueType& type )
{GUCEF_TRACE;

    static const char* const names[] = { "bool", "int", "float", "name", "vector", "quat", "transform", "item", "items", "array", "spline" };
    static const TRigValueType types[] = { RIGVALUE_BOOL, RIGVALUE_INT, RIGVALUE_FLOAT, RIGVALUE_NAME, RIGVALUE_VECTOR, RIGVALUE_QUATERNION, RIGVALUE_TRANSFORM, RIGVALUE_ITEM, RIGVALUE_ITEMARRAY, RIGVALUE_ARRAY, RIGVALUE_SPLINE };
    for ( UInt32 i=0; i<sizeof( types ) / sizeof( types[ 0 ] ); ++i )
    {
        if ( token == names[ i ] )
        {
            type = types[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitPins::FindSignatureType( const CORE::CString& unitText, const char* pin, TRigValueType& type, TRigValueType& elementType )
{GUCEF_TRACE;

    const Int32 separator = unitText.HasSubstr( "::" );
    if ( separator < 0 )
        return false;
    const CORE::CString signature = unitText.SubstrFromRange( (UInt32) separator + 2, unitText.Length() );
    CORE::CString::StringVector parts = signature.ParseElements( ',', false );
    for ( size_t i=0; i<parts.size(); ++i )
    {
        const Int32 colon = parts[ i ].HasChar( ':' );
        if ( colon < 0 || parts[ i ].SubstrToIndex( (UInt32) colon ) != pin )
            continue;
        return CRigValue::FindType( parts[ i ].SubstrFromRange( (UInt32) colon + 1, parts[ i ].Length() ), type, elementType );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitPins::BindInputs( CRigProgramInstance& program, const CRigProgramDefinition::SNode& node, const char* inputs, CORE::CString& problem )
{GUCEF_TRACE;

    m_inputs.clear();
    if ( GUCEF_NULL == inputs || '\0' == *inputs )
        return true;
    CORE::CString::StringVector items = CORE::CString( inputs ).ParseElements( ';', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString item = items[ i ];
        CORE::CString defaultText;
        bool hasDefault = false;
        const Int32 equals = item.HasChar( '=' );
        if ( equals >= 0 )
        {
            hasDefault = true;
            defaultText = item.SubstrFromRange( (UInt32) equals + 1, item.Length() );
            item = item.SubstrToIndex( (UInt32) equals );
        }
        CORE::CString::StringVector parts = item.ParseElements( ':', false );
        TRigValueType type = RIGVALUE_NONE;
        if ( parts.size() < 2 || !FindType( parts[ 1 ], type ) )
        {
            problem = "the pin description \"" + items[ i ] + "\" of the unit is not valid";
            return false;
        }
        CRigProgramInstance::TLiteralKind kind = CRigProgramInstance::LITERALKIND_PLAIN;
        if ( parts.size() > 2 )
            kind = parts[ 2 ] == "len" ? CRigProgramInstance::LITERALKIND_LENGTH : CRigProgramInstance::LITERALKIND_DIRECTION;
        const CRigValue* value = GUCEF_NULL;
        if ( !program.ResolveInput( node, parts[ 0 ].C_String(), type, kind, hasDefault ? defaultText.C_String() : GUCEF_NULL, value, problem ) )
            return false;
        m_inputs.push_back( value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitPins::BindOutputs( CRigProgramInstance& program, const CRigProgramDefinition::SNode& node, const char* outputs, CORE::CString& problem )
{GUCEF_TRACE;

    m_outputs.clear();
    if ( GUCEF_NULL == outputs || '\0' == *outputs )
        return true;
    CORE::CString::StringVector items = CORE::CString( outputs ).ParseElements( ';', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString::StringVector parts = items[ i ].ParseElements( ':', false );
        TRigValueType type = RIGVALUE_NONE;
        if ( parts.size() < 2 || !FindType( parts[ 1 ], type ) )
        {
            problem = "the pin description \"" + items[ i ] + "\" of the unit is not valid";
            return false;
        }
        m_outputs.push_back( program.ResolveOutput( node, parts[ 0 ].C_String(), type ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigUnitPins::GetInputCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_inputs.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigUnitPins::GetOutputCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_outputs.size() );
}

/*-------------------------------------------------------------------------*/

const CRigValue&
CRigUnitPins::In( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return *m_inputs[ index ];
}

/*-------------------------------------------------------------------------*/

CRigValue&
CRigUnitPins::Out( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return *m_outputs[ index ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
