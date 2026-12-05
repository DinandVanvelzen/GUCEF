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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CMuscleTable.h"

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

const char* const CMuscleTable::FormatName = "muscletable";
const char* const CMuscleTable::HumanoidId = "humanoid.muscles";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SBuiltInMuscle
{
    const char* name;
    const char* curve;          /**< empty when the curve has the name of the muscle */
    const char* role;
    CMuscleTable::TAxis axis;
    Float32 minDegrees;
    Float32 maxDegrees;
    Float32 sign;
    UInt32 dof;
};

/*
 *  The muscles of a humanoid in muscle space: the 95 muscles of the humanoid representation of a common engine, with
 *  their usual default ranges. The ranges, the signs, the axes and the dof indices follow the naming of the muscles
 *  ("Down-Up": -1 is down, +1 is up); they are not verified against a reference clip with its avatar.
 */
const SBuiltInMuscle HumanoidMuscles[] =
{
    { "Spine Front-Back", "", "Spine", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2 },
    { "Spine Left-Right", "", "Spine", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1 },
    { "Spine Twist Left-Right", "", "Spine", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0 },
    { "Chest Front-Back", "", "Chest", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2 },
    { "Chest Left-Right", "", "Chest", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1 },
    { "Chest Twist Left-Right", "", "Chest", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0 },
    { "UpperChest Front-Back", "", "UpperChest", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, -1.0f, 2 },
    { "UpperChest Left-Right", "", "UpperChest", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, -1.0f, 1 },
    { "UpperChest Twist Left-Right", "", "UpperChest", CMuscleTable::AXIS_TWIST, -20.0f, 20.0f, -1.0f, 0 },
    { "Neck Nod Down-Up", "", "Neck", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2 },
    { "Neck Tilt Left-Right", "", "Neck", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1 },
    { "Neck Turn Left-Right", "", "Neck", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0 },
    { "Head Nod Down-Up", "", "Head", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2 },
    { "Head Tilt Left-Right", "", "Head", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1 },
    { "Head Turn Left-Right", "", "Head", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0 },
    { "Left Eye Down-Up", "", "LeftEye", CMuscleTable::AXIS_FRONTBACK, -10.0f, 15.0f, 1.0f, 2 },
    { "Left Eye In-Out", "", "LeftEye", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, -1.0f, 1 },
    { "Right Eye Down-Up", "", "RightEye", CMuscleTable::AXIS_FRONTBACK, -10.0f, 15.0f, 1.0f, 2 },
    { "Right Eye In-Out", "", "RightEye", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, 1.0f, 1 },
    { "Jaw Close", "", "Jaw", CMuscleTable::AXIS_FRONTBACK, -10.0f, 10.0f, 1.0f, 2 },
    { "Jaw Left-Right", "", "Jaw", CMuscleTable::AXIS_SIDE, -10.0f, 10.0f, 1.0f, 1 },
    { "Left Upper Leg Front-Back", "", "LeftUpperLeg", CMuscleTable::AXIS_FRONTBACK, -90.0f, 50.0f, -1.0f, 2 },
    { "Left Upper Leg In-Out", "", "LeftUpperLeg", CMuscleTable::AXIS_SIDE, -60.0f, 60.0f, -1.0f, 1 },
    { "Left Upper Leg Twist In-Out", "", "LeftUpperLeg", CMuscleTable::AXIS_TWIST, -60.0f, 60.0f, -1.0f, 0 },
    { "Left Lower Leg Stretch", "", "LeftLowerLeg", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, 1.0f, 2 },
    { "Left Lower Leg Twist In-Out", "", "LeftLowerLeg", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, -1.0f, 0 },
    { "Left Foot Up-Down", "", "LeftFoot", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2 },
    { "Left Foot Twist In-Out", "", "LeftFoot", CMuscleTable::AXIS_TWIST, -30.0f, 30.0f, -1.0f, 0 },
    { "Left Toes Up-Down", "", "LeftToes", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2 },
    { "Right Upper Leg Front-Back", "", "RightUpperLeg", CMuscleTable::AXIS_FRONTBACK, -90.0f, 50.0f, -1.0f, 2 },
    { "Right Upper Leg In-Out", "", "RightUpperLeg", CMuscleTable::AXIS_SIDE, -60.0f, 60.0f, 1.0f, 1 },
    { "Right Upper Leg Twist In-Out", "", "RightUpperLeg", CMuscleTable::AXIS_TWIST, -60.0f, 60.0f, 1.0f, 0 },
    { "Right Lower Leg Stretch", "", "RightLowerLeg", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, 1.0f, 2 },
    { "Right Lower Leg Twist In-Out", "", "RightLowerLeg", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, 1.0f, 0 },
    { "Right Foot Up-Down", "", "RightFoot", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2 },
    { "Right Foot Twist In-Out", "", "RightFoot", CMuscleTable::AXIS_TWIST, -30.0f, 30.0f, 1.0f, 0 },
    { "Right Toes Up-Down", "", "RightToes", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2 },
    { "Left Shoulder Down-Up", "", "LeftShoulder", CMuscleTable::AXIS_SIDE, -15.0f, 30.0f, -1.0f, 1 },
    { "Left Shoulder Front-Back", "", "LeftShoulder", CMuscleTable::AXIS_FRONTBACK, -15.0f, 15.0f, -1.0f, 2 },
    { "Left Arm Down-Up", "", "LeftUpperArm", CMuscleTable::AXIS_SIDE, -60.0f, 100.0f, -1.0f, 1 },
    { "Left Arm Front-Back", "", "LeftUpperArm", CMuscleTable::AXIS_FRONTBACK, -100.0f, 100.0f, -1.0f, 2 },
    { "Left Arm Twist In-Out", "", "LeftUpperArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, -1.0f, 0 },
    { "Left Forearm Stretch", "", "LeftLowerArm", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, -1.0f, 2 },
    { "Left Forearm Twist In-Out", "", "LeftLowerArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, -1.0f, 0 },
    { "Left Hand Down-Up", "", "LeftHand", CMuscleTable::AXIS_SIDE, -80.0f, 80.0f, -1.0f, 1 },
    { "Left Hand In-Out", "", "LeftHand", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2 },
    { "Right Shoulder Down-Up", "", "RightShoulder", CMuscleTable::AXIS_SIDE, -15.0f, 30.0f, 1.0f, 1 },
    { "Right Shoulder Front-Back", "", "RightShoulder", CMuscleTable::AXIS_FRONTBACK, -15.0f, 15.0f, -1.0f, 2 },
    { "Right Arm Down-Up", "", "RightUpperArm", CMuscleTable::AXIS_SIDE, -60.0f, 100.0f, 1.0f, 1 },
    { "Right Arm Front-Back", "", "RightUpperArm", CMuscleTable::AXIS_FRONTBACK, -100.0f, 100.0f, -1.0f, 2 },
    { "Right Arm Twist In-Out", "", "RightUpperArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, 1.0f, 0 },
    { "Right Forearm Stretch", "", "RightLowerArm", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, -1.0f, 2 },
    { "Right Forearm Twist In-Out", "", "RightLowerArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, 1.0f, 0 },
    { "Right Hand Down-Up", "", "RightHand", CMuscleTable::AXIS_SIDE, -80.0f, 80.0f, 1.0f, 1 },
    { "Right Hand In-Out", "", "RightHand", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2 },
    { "Left Thumb 1 Stretched", "LeftHand.Thumb.1 Stretched", "LeftThumbProximal", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, -1.0f, 1 },
    { "Left Thumb Spread", "LeftHand.Thumb.Spread", "LeftThumbProximal", CMuscleTable::AXIS_FRONTBACK, -25.0f, 25.0f, 1.0f, 2 },
    { "Left Thumb 2 Stretched", "LeftHand.Thumb.2 Stretched", "LeftThumbIntermediate", CMuscleTable::AXIS_SIDE, -40.0f, 35.0f, -1.0f, 1 },
    { "Left Thumb 3 Stretched", "LeftHand.Thumb.3 Stretched", "LeftThumbDistal", CMuscleTable::AXIS_SIDE, -40.0f, 35.0f, -1.0f, 1 },
    { "Left Index 1 Stretched", "LeftHand.Index.1 Stretched", "LeftIndexProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1 },
    { "Left Index Spread", "LeftHand.Index.Spread", "LeftIndexProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, 1.0f, 2 },
    { "Left Index 2 Stretched", "LeftHand.Index.2 Stretched", "LeftIndexIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Index 3 Stretched", "LeftHand.Index.3 Stretched", "LeftIndexDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Middle 1 Stretched", "LeftHand.Middle.1 Stretched", "LeftMiddleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1 },
    { "Left Middle Spread", "LeftHand.Middle.Spread", "LeftMiddleProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, 1.0f, 2 },
    { "Left Middle 2 Stretched", "LeftHand.Middle.2 Stretched", "LeftMiddleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Middle 3 Stretched", "LeftHand.Middle.3 Stretched", "LeftMiddleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Ring 1 Stretched", "LeftHand.Ring.1 Stretched", "LeftRingProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1 },
    { "Left Ring Spread", "LeftHand.Ring.Spread", "LeftRingProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, -1.0f, 2 },
    { "Left Ring 2 Stretched", "LeftHand.Ring.2 Stretched", "LeftRingIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Ring 3 Stretched", "LeftHand.Ring.3 Stretched", "LeftRingDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Little 1 Stretched", "LeftHand.Little.1 Stretched", "LeftLittleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1 },
    { "Left Little Spread", "LeftHand.Little.Spread", "LeftLittleProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, -1.0f, 2 },
    { "Left Little 2 Stretched", "LeftHand.Little.2 Stretched", "LeftLittleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Left Little 3 Stretched", "LeftHand.Little.3 Stretched", "LeftLittleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1 },
    { "Right Thumb 1 Stretched", "RightHand.Thumb.1 Stretched", "RightThumbProximal", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, 1.0f, 1 },
    { "Right Thumb Spread", "RightHand.Thumb.Spread", "RightThumbProximal", CMuscleTable::AXIS_FRONTBACK, -25.0f, 25.0f, 1.0f, 2 },
    { "Right Thumb 2 Stretched", "RightHand.Thumb.2 Stretched", "RightThumbIntermediate", CMuscleTable::AXIS_SIDE, -40.0f, 35.0f, 1.0f, 1 },
    { "Right Thumb 3 Stretched", "RightHand.Thumb.3 Stretched", "RightThumbDistal", CMuscleTable::AXIS_SIDE, -40.0f, 35.0f, 1.0f, 1 },
    { "Right Index 1 Stretched", "RightHand.Index.1 Stretched", "RightIndexProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1 },
    { "Right Index Spread", "RightHand.Index.Spread", "RightIndexProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, 1.0f, 2 },
    { "Right Index 2 Stretched", "RightHand.Index.2 Stretched", "RightIndexIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Index 3 Stretched", "RightHand.Index.3 Stretched", "RightIndexDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Middle 1 Stretched", "RightHand.Middle.1 Stretched", "RightMiddleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1 },
    { "Right Middle Spread", "RightHand.Middle.Spread", "RightMiddleProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, 1.0f, 2 },
    { "Right Middle 2 Stretched", "RightHand.Middle.2 Stretched", "RightMiddleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Middle 3 Stretched", "RightHand.Middle.3 Stretched", "RightMiddleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Ring 1 Stretched", "RightHand.Ring.1 Stretched", "RightRingProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1 },
    { "Right Ring Spread", "RightHand.Ring.Spread", "RightRingProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, -1.0f, 2 },
    { "Right Ring 2 Stretched", "RightHand.Ring.2 Stretched", "RightRingIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Ring 3 Stretched", "RightHand.Ring.3 Stretched", "RightRingDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Little 1 Stretched", "RightHand.Little.1 Stretched", "RightLittleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1 },
    { "Right Little Spread", "RightHand.Little.Spread", "RightLittleProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, -1.0f, 2 },
    { "Right Little 2 Stretched", "RightHand.Little.2 Stretched", "RightLittleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
    { "Right Little 3 Stretched", "RightHand.Little.3 Stretched", "RightLittleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1 },
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMuscleTable::SMuscle::SMuscle( void )
    : name()
    , curveName()
    , role()
    , axis( AXIS_TWIST )
    , minDegrees( 0.0f )
    , maxDegrees( 0.0f )
    , centerDegrees( 0.0f )
    , sign( 1.0f )
    , dof( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CMuscleTable::SMuscle::GetAngle( Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return centerDegrees + ( value < 0.0f ? -value * minDegrees : value * maxDegrees );
}

/*-------------------------------------------------------------------------*/

CMuscleTable::CMuscleTable( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_profileId()
    , m_muscles()
    , m_index()
    , m_rootPositionCurve( "RootT" )
    , m_rootRotationCurve( "RootQ" )
    , m_referenceRootPosition( 0.0f, 1.0f, 0.0f )
    , m_mirrorX( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMuscleTable::~CMuscleTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::Clear( void )
{GUCEF_TRACE;

    *this = CMuscleTable();
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetId( const CORE::CString& id )
{GUCEF_TRACE;

    m_id = id;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetProfileId( const CORE::CString& profileId )
{GUCEF_TRACE;

    m_profileId = profileId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetProfileId( void ) const
{GUCEF_TRACE;

    return m_profileId;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::AddMuscle( const SMuscle& muscle )
{GUCEF_TRACE;

    if ( muscle.name.IsNULLOrEmpty() || muscle.role.IsNULLOrEmpty() || muscle.axis >= AXIS_COUNT || muscle.dof > 2 ||
         !( 1.0f == muscle.sign || -1.0f == muscle.sign ) )
        return false;
    if ( m_index.find( muscle.name ) != m_index.end() )
        return false;
    if ( !muscle.curveName.IsNULLOrEmpty() && muscle.curveName != muscle.name && m_index.find( muscle.curveName ) != m_index.end() )
        return false;
    const UInt32 index = (UInt32) m_muscles.size();
    m_muscles.push_back( muscle );
    m_index[ muscle.name ] = index;
    if ( !muscle.curveName.IsNULLOrEmpty() )
        m_index[ muscle.curveName ] = index;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMuscleTable::GetMuscleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_muscles.size();
}

/*-------------------------------------------------------------------------*/

const CMuscleTable::SMuscle&
CMuscleTable::GetMuscle( UInt32 index ) const
{GUCEF_TRACE;

    return m_muscles[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::SetLimits( UInt32 index, Float32 minDegrees, Float32 maxDegrees, Float32 centerDegrees )
{GUCEF_TRACE;

    if ( index >= m_muscles.size() )
        return false;
    m_muscles[ index ].minDegrees = minDegrees;
    m_muscles[ index ].maxDegrees = maxDegrees;
    m_muscles[ index ].centerDegrees = centerDegrees;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CMuscleTable::FindMuscle( const CORE::CString& name ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator i = m_index.find( name );
    return i != m_index.end() ? (Int32) (*i).second : -1;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetRootCurves( const CORE::CString& positionCurve, const CORE::CString& rotationCurve )
{GUCEF_TRACE;

    m_rootPositionCurve = positionCurve;
    m_rootRotationCurve = rotationCurve;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetRootPositionCurve( void ) const
{GUCEF_TRACE;

    return m_rootPositionCurve;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetRootRotationCurve( void ) const
{GUCEF_TRACE;

    return m_rootRotationCurve;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetReferenceRootPosition( const MATH::TFloat32Vector3D& position )
{GUCEF_TRACE;

    m_referenceRootPosition = position;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CMuscleTable::GetReferenceRootPosition( void ) const
{GUCEF_TRACE;

    return m_referenceRootPosition;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetMirrorX( bool mirrorX )
{GUCEF_TRACE;

    m_mirrorX = mirrorX;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::GetMirrorX( void ) const
{GUCEF_TRACE;

    return m_mirrorX;
}

/*-------------------------------------------------------------------------*/

const char*
CMuscleTable::AxisToString( TAxis axis )
{GUCEF_TRACE;

    switch ( axis )
    {
        case AXIS_FRONTBACK: return "frontBack";
        case AXIS_SIDE: return "side";
        default: return "twist";
    }
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::StringToAxis( const CORE::CString& text, TAxis& axis )
{GUCEF_TRACE;

    if ( "twist" == text )
        axis = AXIS_TWIST;
    else
    if ( "frontBack" == text )
        axis = AXIS_FRONTBACK;
    else
    if ( "side" == text )
        axis = AXIS_SIDE;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::CreateBuiltIn( const CORE::CString& id, CMuscleTable& table )
{GUCEF_TRACE;

    table.Clear();
    if ( HumanoidId != id )
        return false;
    table.m_id = HumanoidId;
    table.m_profileId = "humanoid";
    table.m_mirrorX = true;
    for ( size_t i=0; i<sizeof( HumanoidMuscles ) / sizeof( HumanoidMuscles[ 0 ] ); ++i )
    {
        const SBuiltInMuscle& entry = HumanoidMuscles[ i ];
        SMuscle muscle;
        muscle.name = entry.name;
        muscle.curveName = entry.curve;
        muscle.role = entry.role;
        muscle.axis = entry.axis;
        muscle.minDegrees = entry.minDegrees;
        muscle.maxDegrees = entry.maxDegrees;
        muscle.sign = entry.sign;
        muscle.dof = entry.dof;
        if ( !table.AddMuscle( muscle ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MuscleTable: The compiled-in muscle \"" << muscle.name << "\" is refused" );
            table.Clear();
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::Serialize( CORE::CDataNode& domRootNode                            ,
                         const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "id", m_id )                             ||
         !domRootNode.SetAttribute( "profile", m_profileId )                 ||
         !domRootNode.SetAttribute( "mirrorX", m_mirrorX ) )
        return false;
    CORE::CDataNode* root = domRootNode.AddChild( "root", GUCEF_DATATYPE_OBJECT );
    const Float32 reference[ 3 ] = { m_referenceRootPosition.x, m_referenceRootPosition.y, m_referenceRootPosition.z };
    if ( GUCEF_NULL == root                                             ||
         !root->SetAttribute( "position", m_rootPositionCurve )         ||
         !root->SetAttribute( "rotation", m_rootRotationCurve )         ||
         !WriteFloat32ArrayMember( *root, "referencePosition", reference, 3 ) )
        return false;
    CORE::CDataNode* muscles = domRootNode.AddChild( "muscles", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == muscles )
        return false;
    for ( size_t i=0; i<m_muscles.size(); ++i )
    {
        const SMuscle& muscle = m_muscles[ i ];
        CORE::CDataNode* node = muscles->AddChild( "muscle", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "name", muscle.name ) )
            return false;
        if ( !muscle.curveName.IsNULLOrEmpty() && muscle.curveName != muscle.name && !node->SetAttribute( "curve", muscle.curveName ) )
            return false;
        if ( !node->SetAttribute( "role", muscle.role )                                  ||
             !node->SetAttribute( "axis", CORE::CString( AxisToString( muscle.axis ) ) ) ||
             !node->SetAttribute( "min", muscle.minDegrees )                             ||
             !node->SetAttribute( "max", muscle.maxDegrees ) )
            return false;
        if ( 0.0f != muscle.centerDegrees && !node->SetAttribute( "center", muscle.centerDegrees ) )
            return false;
        if ( !node->SetAttribute( "sign", muscle.sign ) || !node->SetAttribute( "dof", muscle.dof ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::Deserialize( const CORE::CDataNode& domRootNode                      ,
                           const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;
    CMuscleTable parsed;
    parsed.m_id = ReadStringMember( domRootNode, "id" );
    parsed.m_profileId = ReadStringMember( domRootNode, "profile" );
    parsed.m_mirrorX = domRootNode.GetAttributeValueOrChildValueByName( "mirrorX" ).AsBool( false, true );
    if ( parsed.m_id.IsNULLOrEmpty() || parsed.m_profileId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: The table has no id or names no profile" );
        return false;
    }
    const CORE::CDataNode* root = domRootNode.FindChild( "root" );
    if ( GUCEF_NULL != root )
    {
        const CORE::CString position = ReadStringMember( *root, "position" );
        const CORE::CString rotation = ReadStringMember( *root, "rotation" );
        if ( !position.IsNULLOrEmpty() )
            parsed.m_rootPositionCurve = position;
        if ( !rotation.IsNULLOrEmpty() )
            parsed.m_rootRotationCurve = rotation;
        const CORE::CDataNode* reference = root->FindChild( "referencePosition" );
        Float32 values[ 3 ] = { 0.0f, 1.0f, 0.0f };
        if ( GUCEF_NULL != reference && !ReadFloat32Array( *reference, values, 3 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: \"" << parsed.m_id << "\": the reference position is not three numbers" );
            return false;
        }
        parsed.m_referenceRootPosition = MATH::TFloat32Vector3D( values[ 0 ], values[ 1 ], values[ 2 ] );
    }
    const CORE::CDataNode* muscles = domRootNode.FindChild( "muscles" );
    if ( GUCEF_NULL != muscles )
    {
        CORE::CDataNode::const_iterator i = muscles->ConstBegin();
        while ( i != muscles->ConstEnd() )
        {
            const CORE::CDataNode& node = *(*i);
            SMuscle muscle;
            muscle.name = ReadStringMember( node, "name" );
            muscle.curveName = ReadStringMember( node, "curve" );
            muscle.role = ReadStringMember( node, "role" );
            const bool axisKnown = StringToAxis( ReadStringMember( node, "axis" ), muscle.axis );
            muscle.minDegrees = node.GetAttributeValueOrChildValueByName( "min" ).AsFloat32( 0.0f, true );
            muscle.maxDegrees = node.GetAttributeValueOrChildValueByName( "max" ).AsFloat32( 0.0f, true );
            muscle.centerDegrees = node.GetAttributeValueOrChildValueByName( "center" ).AsFloat32( 0.0f, true );
            muscle.sign = node.GetAttributeValueOrChildValueByName( "sign" ).AsFloat32( 1.0f, true );
            muscle.dof = node.GetAttributeValueOrChildValueByName( "dof" ).AsUInt32( 0, true );
            if ( !axisKnown || !parsed.AddMuscle( muscle ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: \"" << parsed.m_id << "\": the muscle \"" << muscle.name << "\" is malformed or a duplicate" );
                return false;
            }
            ++i;
        }
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CMuscleTable::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CMuscleTable( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CMuscleTable";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
