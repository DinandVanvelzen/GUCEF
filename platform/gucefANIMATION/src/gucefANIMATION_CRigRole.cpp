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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "gucefANIMATION_CRigRole.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CRigRole::DefaultChainMaximum;

/** How far the length of a direction may be from 1 */
static const Float32 RigRoleUnitTolerance = 1.0e-3f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
LengthOf( const MATH::TFloat32Vector3D& v )
{
    return static_cast< Float32 >( sqrt( v.x * v.x + v.y * v.y + v.z * v.z ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsUnit( const MATH::TFloat32Vector3D& v )
{
    // false for NaN, every comparison with it is false
    return fabs( LengthOf( v ) - 1.0f ) <= RigRoleUnitTolerance;
}

/*-------------------------------------------------------------------------*/

static bool
ReadVector( const CORE::CDataNode& arrayNode, MATH::TFloat32Vector3D& out )
{GUCEF_TRACE;

    Float32 values[ 3 ];
    if ( !ReadFloat32Array( arrayNode, values, 3 ) )
        return false;
    out = MATH::TFloat32Vector3D( values[ 0 ], values[ 1 ], values[ 2 ] );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigRole::CRigRole( void )
    : id()
    , parent()
    , required( false )
    , kind( ROLEKIND_BONE )
    , side( ROLESIDE_CENTER )
    , mirror()
    , direction( 0.0f, 0.0f, 0.0f )
    , translation( ROLETRANSLATION_NONE )
    , limit()
    , chainMinimum( 1 )
    , chainMaximum( DefaultChainMaximum )
    , chainCurve()
    , deriveFrom()
    , twistFraction( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigRole::HasDirection( void ) const
{GUCEF_TRACE;

    return 0.0f != direction.x || 0.0f != direction.y || 0.0f != direction.z;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CRigRole::GetChainDirection( Float32 arcFraction ) const
{GUCEF_TRACE;

    if ( chainCurve.empty() )
        return direction;
    if ( 1 == chainCurve.size() || !( arcFraction > 0.0f ) )
        return chainCurve[ 0 ];
    if ( arcFraction >= 1.0f )
        return chainCurve.back();

    const Float32 at = arcFraction * static_cast< Float32 >( chainCurve.size() - 1 );
    size_t lower = static_cast< size_t >( at );
    if ( lower > chainCurve.size() - 2 )
        lower = chainCurve.size() - 2;
    const Float32 t = at - static_cast< Float32 >( lower );
    const MATH::TFloat32Vector3D& a = chainCurve[ lower ];
    const MATH::TFloat32Vector3D& b = chainCurve[ lower+1 ];
    MATH::TFloat32Vector3D result( a.x + ( b.x - a.x ) * t, a.y + ( b.y - a.y ) * t, a.z + ( b.z - a.z ) * t );
    const Float32 length = LengthOf( result );
    if ( !( length > 1.0e-6f ) )
        return a;
    return MATH::TFloat32Vector3D( result.x / length, result.y / length, result.z / length );
}

/*-------------------------------------------------------------------------*/

bool
CRigRole::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    const char* why = GUCEF_NULL;
    if ( id.IsNULLOrEmpty() )
        why = "a role has no id";
    else
    if ( kind < 0 || kind >= ROLEKIND_COUNT || side < 0 || side >= ROLESIDE_COUNT || translation < 0 || translation >= ROLETRANSLATION_COUNT )
        why = "kind, side or translation is not a known value";
    else
    if ( HasDirection() && !IsUnit( direction ) )
        why = "the direction is not of unit length";
    else
    if ( limit.enabled && !limit.IsValid() )
        why = "the limit is not valid";
    else
    if ( ROLEKIND_CHAIN == kind && ( chainMinimum < 1 || chainMaximum < chainMinimum ) )
        why = "the joint count range of the chain is empty";
    else
    if ( ROLEKIND_DERIVED == kind && deriveFrom.IsNULLOrEmpty() )
        why = "a derived role names no role to derive from";
    else
    if ( ROLEKIND_DERIVED == kind && !( twistFraction >= -1.0f && twistFraction <= 1.0f ) )
        why = "the twist fraction is outside [-1, 1]";
    else
    {
        for ( size_t i=0; i<chainCurve.size(); ++i )
        {
            if ( !IsUnit( chainCurve[ i ] ) )
            {
                why = "a direction of the chain curve is not of unit length";
                break;
            }
        }
    }

    if ( GUCEF_NULL == why )
        return true;
    problem = CORE::CString( "role \"" ) + id + "\": " + why;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigRole::Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !node.SetAttribute( "id", id )         ||
         !node.SetAttribute( "parent", parent ) ||
         !node.SetAttribute( "required", required ) )
        return false;
    if ( ROLEKIND_BONE != kind && !node.SetAttribute( "kind", CORE::CString( ToString( kind ) ) ) )
        return false;
    if ( !node.SetAttribute( "side", CORE::CString( ToString( side ) ) ) )
        return false;
    if ( !mirror.IsNULLOrEmpty() && !node.SetAttribute( "mirror", mirror ) )
        return false;
    if ( ROLETRANSLATION_NONE != translation && !node.SetAttribute( "translation", CORE::CString( ToString( translation ) ) ) )
        return false;
    if ( HasDirection() )
    {
        const Float32 values[ 3 ] = { direction.x, direction.y, direction.z };
        if ( !WriteFloat32ArrayMember( node, "direction", values, 3 ) )
            return false;
    }
    if ( limit.enabled )
    {
        CORE::CDataNode* limitNode = node.AddChild( "limit", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == limitNode || !limit.Serialize( *limitNode, settings ) )
            return false;
    }
    if ( ROLEKIND_CHAIN == kind )
    {
        CORE::CDataNode* chainNode = node.AddChild( "chain", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == chainNode || !chainNode->SetAttribute( "min", chainMinimum ) || !chainNode->SetAttribute( "max", chainMaximum ) )
            return false;
        if ( !chainCurve.empty() )
        {
            CORE::CDataNode* curveNode = chainNode->AddChild( "curve", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == curveNode )
                return false;
            for ( size_t i=0; i<chainCurve.size(); ++i )
            {
                CORE::CDataNode* pointNode = curveNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
                if ( GUCEF_NULL == pointNode )
                    return false;
                const Float32 values[ 3 ] = { chainCurve[ i ].x, chainCurve[ i ].y, chainCurve[ i ].z };
                for ( UInt32 n=0; n<3; ++n )
                {
                    CORE::CDataNode* element = pointNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
                    if ( GUCEF_NULL == element )
                        return false;
                    element->SetValue( CORE::CVariant( values[ n ] ) );
                }
            }
        }
    }
    if ( ROLEKIND_DERIVED == kind )
    {
        CORE::CDataNode* deriveNode = node.AddChild( "derive", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == deriveNode || !deriveNode->SetAttribute( "from", deriveFrom ) || !deriveNode->SetAttribute( "twistFraction", twistFraction ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigRole::Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CRigRole parsed;
    parsed.id = ReadStringMember( node, "id" );
    parsed.parent = ReadStringMember( node, "parent" );
    parsed.mirror = ReadStringMember( node, "mirror" );
    parsed.required = node.GetAttributeValueOrChildValueByName( "required" ).AsBool( false, true );

    const char* why = GUCEF_NULL;
    const CORE::CString kindText = ReadStringMember( node, "kind" );
    const CORE::CString sideText = ReadStringMember( node, "side" );
    const CORE::CString translationText = ReadStringMember( node, "translation" );
    if ( !kindText.IsNULLOrEmpty() && !FromString( kindText, parsed.kind ) )
        why = "unknown kind";
    if ( !sideText.IsNULLOrEmpty() && !FromString( sideText, parsed.side ) )
        why = "unknown side";
    if ( !translationText.IsNULLOrEmpty() && !FromString( translationText, parsed.translation ) )
        why = "unknown translation policy";

    const CORE::CDataNode* directionNode = node.FindChild( "direction" );
    if ( GUCEF_NULL != directionNode && !ReadVector( *directionNode, parsed.direction ) )
        why = "the direction is not three numbers";

    const CORE::CDataNode* limitNode = node.FindChild( "limit" );
    if ( GUCEF_NULL != limitNode && !parsed.limit.Deserialize( *limitNode, settings ) )
        why = "malformed limit";

    const CORE::CDataNode* chainNode = node.FindChild( "chain" );
    if ( GUCEF_NULL != chainNode )
    {
        if ( kindText.IsNULLOrEmpty() )
            parsed.kind = ROLEKIND_CHAIN;
        parsed.chainMinimum = chainNode->GetAttributeValueOrChildValueByName( "min" ).AsUInt32( 1, true );
        parsed.chainMaximum = chainNode->GetAttributeValueOrChildValueByName( "max" ).AsUInt32( DefaultChainMaximum, true );
        const CORE::CDataNode* curveNode = chainNode->FindChild( "curve" );
        if ( GUCEF_NULL != curveNode )
        {
            CORE::CDataNode::const_iterator i = curveNode->ConstBegin();
            while ( i != curveNode->ConstEnd() )
            {
                MATH::TFloat32Vector3D point;
                if ( !ReadVector( *(*i), point ) )
                {
                    why = "a point of the chain curve is not three numbers";
                    break;
                }
                parsed.chainCurve.push_back( point );
                ++i;
            }
        }
    }

    const CORE::CDataNode* deriveNode = node.FindChild( "derive" );
    if ( GUCEF_NULL != deriveNode )
    {
        if ( kindText.IsNULLOrEmpty() )
            parsed.kind = ROLEKIND_DERIVED;
        parsed.deriveFrom = ReadStringMember( *deriveNode, "from" );
        parsed.twistFraction = deriveNode->GetAttributeValueOrChildValueByName( "twistFraction" ).AsFloat32( 0.0f, true );
    }

    CORE::CString problem;
    if ( GUCEF_NULL == why && !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigRole: Invalid " << problem );
        return false;
    }
    if ( GUCEF_NULL != why )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigRole: Invalid role \"" << parsed.id << "\": " << why );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
