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

#include "gucefANIMATION_CJointLimit.h"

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

static const Float32 JointLimitPi = 3.14159265358979323846f;
static const Float32 JointLimitDegreesPerRadian = 57.2957795130823208768f;

/** Rounding of a conversion from degrees may leave an angle this far outside its range */
static const Float32 JointLimitRangeSlack = 1.0e-5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** False for NaN as well, since every comparison with NaN is false */
static bool
IsAngleInRange( Float32 angle, Float32 lowest, Float32 highest )
{
    return angle >= lowest - JointLimitRangeSlack && angle <= highest + JointLimitRangeSlack;
}

/*-------------------------------------------------------------------------*/

static bool
WriteAnglePair( CORE::CDataNode& node, const char* name, Float32 first, Float32 second )
{GUCEF_TRACE;

    CORE::CDataNode* arrayNode = node.FindOrAddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    arrayNode->Clear();
    arrayNode->SetName( name );
    arrayNode->SetNodeType( GUCEF_DATATYPE_ARRAY );
    const Float32 angles[ 2 ] = { first, second };
    for ( UInt32 i=0; i<2; ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( angles[ i ] * JointLimitDegreesPerRadian ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A missing array leaves the angles as they are */
static bool
ReadAnglePair( const CORE::CDataNode& node, const char* name, Float32& first, Float32& second )
{GUCEF_TRACE;

    const CORE::CDataNode* arrayNode = node.FindChild( name );
    if ( GUCEF_NULL == arrayNode )
        return true;
    Float32 angles[ 2 ];
    UInt32 count = 0;
    CORE::CDataNode::const_iterator i = arrayNode->ConstBegin();
    while ( i != arrayNode->ConstEnd() )
    {
        if ( count >= 2 )
            return false;
        const CORE::CVariant& value = (*i)->GetValue();
        const Float64 degrees = value.AsFloat64( 1.0e30, true );
        if ( !( degrees >= -360.0 && degrees <= 360.0 ) )
            return false;
        angles[ count ] = static_cast< Float32 >( degrees ) / JointLimitDegreesPerRadian;
        ++count;
        ++i;
    }
    if ( 2 != count )
        return false;
    first = angles[ 0 ];
    second = angles[ 1 ];
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CJointLimit::CJointLimit( void )
    : swingFirst( JointLimitPi )
    , swingSecond( JointLimitPi )
    , twistMinimum( -JointLimitPi )
    , twistMaximum( JointLimitPi )
    , enabled( false )
{
}

/*-------------------------------------------------------------------------*/

CJointLimit::CJointLimit( Float32 swingFirstAngle, Float32 swingSecondAngle, Float32 twistMinimumAngle, Float32 twistMaximumAngle )
    : swingFirst( swingFirstAngle )
    , swingSecond( swingSecondAngle )
    , twistMinimum( twistMinimumAngle )
    , twistMaximum( twistMaximumAngle )
    , enabled( true )
{
}

/*-------------------------------------------------------------------------*/

CJointLimit
CJointLimit::FromDegrees( Float32 swingFirstAngle, Float32 swingSecondAngle, Float32 twistMinimumAngle, Float32 twistMaximumAngle )
{
    return CJointLimit( swingFirstAngle / JointLimitDegreesPerRadian, swingSecondAngle / JointLimitDegreesPerRadian,
                        twistMinimumAngle / JointLimitDegreesPerRadian, twistMaximumAngle / JointLimitDegreesPerRadian );
}

/*-------------------------------------------------------------------------*/

bool
CJointLimit::IsValid( void ) const
{
    return IsAngleInRange( swingFirst, 0.0f, JointLimitPi )                &&
           IsAngleInRange( swingSecond, 0.0f, JointLimitPi )               &&
           IsAngleInRange( twistMinimum, -JointLimitPi, JointLimitPi )     &&
           IsAngleInRange( twistMaximum, -JointLimitPi, JointLimitPi )     &&
           twistMinimum <= twistMaximum;
}

/*-------------------------------------------------------------------------*/

bool
CJointLimit::operator==( const CJointLimit& other ) const
{
    return enabled == other.enabled && swingFirst == other.swingFirst && swingSecond == other.swingSecond &&
           twistMinimum == other.twistMinimum && twistMaximum == other.twistMaximum;
}

/*-------------------------------------------------------------------------*/

bool
CJointLimit::operator!=( const CJointLimit& other ) const
{
    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CJointLimit::Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( !IsValid() )
        return false;
    return node.SetAttribute( "enabled", enabled )                         &&
           WriteAnglePair( node, "swing", swingFirst, swingSecond )        &&
           WriteAnglePair( node, "twist", twistMinimum, twistMaximum );
}

/*-------------------------------------------------------------------------*/

bool
CJointLimit::Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    CJointLimit parsed;
    parsed.enabled = node.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( true, true );
    if ( !ReadAnglePair( node, "swing", parsed.swingFirst, parsed.swingSecond ) ||
         !ReadAnglePair( node, "twist", parsed.twistMinimum, parsed.twistMaximum ) ||
         !parsed.IsValid() )
        return false;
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
