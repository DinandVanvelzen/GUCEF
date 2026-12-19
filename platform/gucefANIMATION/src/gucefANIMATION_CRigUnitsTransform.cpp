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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsTransform.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef CRigValue::TTransform TXform;

enum ETransformOp
{
    TOP_GET = 0, TOP_SET, TOP_SETROTATION, TOP_SETTRANSLATION, TOP_SETSCALE, TOP_MODIFY, TOP_RELATIVE, TOP_PARENT, TOP_AIM, TOP_AIMCONSTRAINT
};

enum EModifyMode
{
    MODIFYMODE_ADDITIVELOCAL = 0, MODIFYMODE_ADDITIVEGLOBAL, MODIFYMODE_OVERRIDELOCAL, MODIFYMODE_OVERRIDEGLOBAL
};

static const char* const TransformUnitNames[] =
{
    "GetTransform", "SetTransform", "SetRotation", "SetTranslation", "SetScale", "ModifyTransforms", "GetRelativeTransformForItem",
    "ParentConstraint", "AimItem", "AimConstraintLocalSpaceOffset"
};
static const UInt32 TransformUnitCount = sizeof( TransformUnitNames ) / sizeof( TransformUnitNames[ 0 ] );

static const UInt32 MaxEntries = 256;

/*-------------------------------------------------------------------------*/

static bool
IsBoneOf( const CRigHierarchy& hierarchy, Int32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return bone >= 0 && static_cast< UInt32 >( bone ) < hierarchy.GetItemCount();
}

/*-------------------------------------------------------------------------*/

static TXform
ReadSpace( CRigHierarchy& hierarchy, Int32 bone, bool isGlobal ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return isGlobal ? hierarchy.GetGlobal( static_cast< UInt32 >( bone ) ) : hierarchy.GetLocal( static_cast< UInt32 >( bone ) );
}

/*-------------------------------------------------------------------------*/

static void
WriteSpace( CRigHierarchy& hierarchy, Int32 bone, const TXform& value, bool isGlobal, bool propagate ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( isGlobal )
        hierarchy.SetGlobal( static_cast< UInt32 >( bone ), value, propagate );
    else
        hierarchy.SetLocal( static_cast< UInt32 >( bone ), value, propagate );
}

/*-------------------------------------------------------------------------*/

/** The direction a target of an aim unit names: itself for a direction, the way from 'origin' to it for a location */
static TVector
AimDirection( CRigHierarchy& hierarchy, Int32 bone, const TVector& origin, const TVector& target, bool isLocation, bool isLocal ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TVector worldTarget = target;
    const Int32 parent = hierarchy.GetParent( static_cast< UInt32 >( bone ) );
    if ( isLocal && parent >= 0 )
    {
        const TXform& parentGlobal = hierarchy.GetGlobal( static_cast< UInt32 >( parent ) );
        if ( isLocation )
            worldTarget = TXform::Combine( parentGlobal, TXform( target, TQuaternion::Identity(), TVector( 1.0f, 1.0f, 1.0f ) ) ).position;
        else
            worldTarget = parentGlobal.rotation.Rotate( target );
    }
    return CProceduralSetup::Unit( isLocation ? worldTarget - origin : worldTarget, TVector( 0.0f, 0.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

/** The rotation that turns 'axis' to 'direction' and then turns about 'direction' to bring 'upAxis' towards 'up' */
static TQuaternion
AimFrame( const TVector& axis, const TVector& upAxis, const TVector& direction, const TVector& up ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const TQuaternion first = CProceduralSetup::FromTo( axis, direction );
    const TVector turnedUp = first.Rotate( upAxis );
    const TVector from = CProceduralSetup::Unit( turnedUp - direction * turnedUp.Dot( direction ), TVector( 0.0f, 0.0f, 0.0f ) );
    const TVector to = CProceduralSetup::Unit( up - direction * up.Dot( direction ), TVector( 0.0f, 0.0f, 0.0f ) );
    if ( from.GetLength() < 0.5f || to.GetLength() < 0.5f )
        return first;
    return CProceduralSetup::FromTo( from, to ) * first;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsTransform::CRigUnitsTransform( void )
    : CIRigUnit()
    , m_pins()
    , m_op( -1 )
    , m_isGlobal( true )
    , m_mode( MODIFYMODE_ADDITIVEGLOBAL )
    , m_isPrimaryLocation( false )
    , m_isPrimaryLocal( false )
    , m_isSecondaryLocation( false )
    , m_isSecondaryLocal( false )
    , m_entryItems()
    , m_entryValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsTransform::~CRigUnitsTransform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsTransform::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TransformUnitCount; ++i )
        names.push_back( TransformUnitNames[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsTransform::BindEntries( CRigProgramInstance& program, const CRigProgramDefinition::SNode& node, const char* arrayName, bool withTransform, CORE::CString& problem )
{GUCEF_TRACE;

    m_entryItems.clear();
    m_entryValues.clear();
    for ( UInt32 n=0; n<MaxEntries; ++n )
    {
        const CORE::CString base = CORE::CString( arrayName ) + "." + CORE::UInt32ToString( n );
        if ( !CRigProgramInstance::HasInput( node, base ) )
            break;
        const CRigValue* item = GUCEF_NULL;
        const CRigValue* value = GUCEF_NULL;
        if ( !program.ResolveInput( node, ( base + ".Item" ).C_String(), RIGVALUE_ITEM, CRigProgramInstance::LITERALKIND_PLAIN, "", item, problem ) )
            return false;
        if ( !program.ResolveInput( node, ( base + ( withTransform ? ".Transform" : ".Weight" ) ).C_String(), withTransform ? RIGVALUE_TRANSFORM : RIGVALUE_FLOAT, CRigProgramInstance::LITERALKIND_PLAIN, withTransform ? "" : "1", value, problem ) )
            return false;
        m_entryItems.push_back( item );
        m_entryValues.push_back( value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsTransform::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = -1;
    for ( UInt32 i=0; i<TransformUnitCount; ++i )
    {
        if ( name.Equals( TransformUnitNames[ i ], false ) )
            m_op = static_cast< Int32 >( i );
    }
    if ( m_op < 0 )
    {
        problem = "\"" + node.unit + "\" is not a transform unit";
        return false;
    }
    m_isGlobal = !CRigProgramInstance::GetLiteral( node, "Space", "GlobalSpace" ).Lowercase().StartsWith( "local" );
    const char* inputs = "";
    const char* outputs = "";
    CORE::CString dynamicInputs;
    switch ( m_op )
    {
        case TOP_GET: inputs = "Item:item=;bInitial:bool=false"; outputs = "Transform:transform"; break;
        case TOP_SET: inputs = "Item:item=;bInitial:bool=false;Value:transform=;Weight:float=1;bPropagateToChildren:bool=true"; break;
        case TOP_SETROTATION: inputs = "Item:item=;bInitial:bool=false;Value:quat=;Weight:float=1;bPropagateToChildren:bool=true"; break;
        case TOP_SETTRANSLATION: inputs = "Item:item=;bInitial:bool=false;Value:vector:len=;Weight:float=1;bPropagateToChildren:bool=true"; break;
        case TOP_SETSCALE: inputs = "Item:item=;bInitial:bool=false;Value:vector=(X=1,Y=1,Z=1);Weight:float=1;bPropagateToChildren:bool=true"; break;
        case TOP_MODIFY:
        {
            inputs = "Weight:float=1;WeightMinimum:float=0;WeightMaximum:float=1";
            const CORE::CString modeText = CRigProgramInstance::GetLiteral( node, "Mode", "AdditiveGlobal" );
            const CORE::CString mode = modeText.Lowercase();
            if ( "additivelocal" == mode )
                m_mode = MODIFYMODE_ADDITIVELOCAL;
            else
            if ( "additiveglobal" == mode )
                m_mode = MODIFYMODE_ADDITIVEGLOBAL;
            else
            if ( "overridelocal" == mode )
                m_mode = MODIFYMODE_OVERRIDELOCAL;
            else
            if ( "overrideglobal" == mode )
                m_mode = MODIFYMODE_OVERRIDEGLOBAL;
            else
            {
                problem = "the mode \"" + modeText + "\" is not AdditiveLocal, AdditiveGlobal, OverrideLocal or OverrideGlobal";
                return false;
            }
            if ( !BindEntries( program, node, "ItemToModify", true, problem ) )
                return false;
            break;
        }
        case TOP_RELATIVE: inputs = "Child:item=;Parent:item="; outputs = "RelativeTransform:transform"; break;
        case TOP_PARENT:
            inputs = "Child:item=;bMaintainOffset:bool=true;Weight:float=1";
            if ( !BindEntries( program, node, "Parents", false, problem ) )
                return false;
            break;
        case TOP_AIM:
        {
            m_isPrimaryLocation = CRigProgramInstance::GetLiteral( node, "Primary.Kind", "Direction" ).Lowercase().StartsWith( "loc" );
            m_isSecondaryLocation = CRigProgramInstance::GetLiteral( node, "Secondary.Kind", "Direction" ).Lowercase().StartsWith( "loc" );
            m_isPrimaryLocal = CRigProgramInstance::GetLiteral( node, "Primary.Space", "GlobalSpace" ).Lowercase().StartsWith( "local" );
            m_isSecondaryLocal = CRigProgramInstance::GetLiteral( node, "Secondary.Space", "GlobalSpace" ).Lowercase().StartsWith( "local" );
            dynamicInputs = CORE::CString( "Item:item=;Weight:float=1;Primary.Weight:float=1;Primary.Axis:vector:dir=(X=1,Y=0,Z=0);Primary.Target:vector:" ) +
                            ( m_isPrimaryLocation ? "len" : "dir" ) + "=(X=1,Y=0,Z=0);Secondary.Weight:float=0;Secondary.Axis:vector:dir=(X=0,Y=1,Z=0);Secondary.Target:vector:" +
                            ( m_isSecondaryLocation ? "len" : "dir" ) + "=(X=0,Y=1,Z=0)";
            inputs = dynamicInputs.C_String();
            break;
        }
        case TOP_AIMCONSTRAINT:
            inputs = "Child:item=;AimAxis:vector:dir=(X=1,Y=0,Z=0);UpAxis:vector:dir=(X=0,Y=1,Z=0);WorldUp.Target:vector:dir=(X=0,Y=1,Z=0);Weight:float=1";
            if ( !BindEntries( program, node, "Parents", false, problem ) )
                return false;
            break;
        default:
            break;
    }
    return m_pins.BindInputs( program, node, inputs, problem ) && m_pins.BindOutputs( program, node, outputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsTransform::ExecuteModify( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CRigHierarchy& hierarchy = program.GetHierarchy( false );
    const Float64 low = m_pins.In( 1 ).GetNumber();
    const Float64 high = m_pins.In( 2 ).GetNumber();
    const Float32 weight = static_cast< Float32 >( MATH::Clamp( m_pins.In( 0 ).GetNumber(), low < high ? low : high, low < high ? high : low ) );
    const bool isGlobal = MODIFYMODE_ADDITIVEGLOBAL == m_mode || MODIFYMODE_OVERRIDEGLOBAL == m_mode;
    const bool isAdditive = MODIFYMODE_ADDITIVEGLOBAL == m_mode || MODIFYMODE_ADDITIVELOCAL == m_mode;
    for ( size_t i=0; i<m_entryItems.size(); ++i )
    {
        const Int32 bone = m_entryItems[ i ]->GetItem();
        if ( !IsBoneOf( hierarchy, bone ) )
            continue;
        const TXform current = ReadSpace( hierarchy, bone, isGlobal );
        const TXform& value = m_entryValues[ i ]->GetTransform();
        TXform result = value;
        if ( isAdditive )
        {
            const TQuaternion delta = TQuaternion::Slerp( TQuaternion::Identity(), value.rotation, weight );
            result.position = current.position + value.position * weight;
            result.rotation = isGlobal ? delta * current.rotation : current.rotation * delta;
            result.scale = TVector( current.scale.x * MATH::Lerp( 1.0f, value.scale.x, weight ), current.scale.y * MATH::Lerp( 1.0f, value.scale.y, weight ), current.scale.z * MATH::Lerp( 1.0f, value.scale.z, weight ) );
        }
        else
            result = TXform::Interpolate( current, value, weight );
        WriteSpace( hierarchy, bone, result, isGlobal, true );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsTransform::ExecuteParentConstraint( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CRigHierarchy& hierarchy = program.GetHierarchy( false );
    CRigHierarchy& initial = program.GetHierarchy( true );
    const Int32 child = m_pins.In( 0 ).GetItem();
    if ( !IsBoneOf( hierarchy, child ) )
        return;
    const bool maintainOffset = m_pins.In( 1 ).GetBool();
    const TXform childInitial = initial.GetGlobal( static_cast< UInt32 >( child ) );
    TXform blended;
    Float32 blendedWeight = 0.0f;
    for ( size_t i=0; i<m_entryItems.size(); ++i )
    {
        const Int32 parent = m_entryItems[ i ]->GetItem();
        const Float32 weight = static_cast< Float32 >( m_entryValues[ i ]->GetNumber() );
        if ( !IsBoneOf( hierarchy, parent ) || weight <= 0.0f )
            continue;
        TXform candidate = hierarchy.GetGlobal( static_cast< UInt32 >( parent ) );
        if ( maintainOffset )
            candidate = TXform::Combine( candidate, TXform::Combine( initial.GetGlobal( static_cast< UInt32 >( parent ) ).Inverse(), childInitial ) );
        else
            candidate = TXform::Combine( candidate, TXform() );
        if ( blendedWeight <= 0.0f )
            blended = candidate;
        else
            blended = TXform::Interpolate( blended, candidate, weight / ( blendedWeight + weight ) );
        blendedWeight += weight;
    }
    if ( blendedWeight <= 0.0f )
        return;
    const TXform current = hierarchy.GetGlobal( static_cast< UInt32 >( child ) );
    hierarchy.SetGlobal( static_cast< UInt32 >( child ), TXform::Interpolate( current, blended, static_cast< Float32 >( MATH::Clamp01( m_pins.In( 2 ).GetNumber() ) ) ), true );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsTransform::ExecuteAim( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CRigHierarchy& hierarchy = program.GetHierarchy( false );
    const Int32 bone = m_pins.In( 0 ).GetItem();
    if ( !IsBoneOf( hierarchy, bone ) )
        return;
    const Float32 weight = static_cast< Float32 >( MATH::Clamp01( m_pins.In( 1 ).GetNumber() ) );
    TXform global = hierarchy.GetGlobal( static_cast< UInt32 >( bone ) );

    const Float32 primaryWeight = weight * static_cast< Float32 >( MATH::Clamp01( m_pins.In( 2 ).GetNumber() ) );
    const TVector primaryAxis = CProceduralSetup::Unit( m_pins.In( 3 ).GetVector(), TVector( 1.0f, 0.0f, 0.0f ) );
    const TVector primaryTarget = AimDirection( hierarchy, bone, global.position, m_pins.In( 4 ).GetVector(), m_isPrimaryLocation, m_isPrimaryLocal );
    TQuaternion rotation = global.rotation;
    if ( primaryWeight > 0.0f && primaryTarget.GetLength() > 0.5f )
    {
        const TQuaternion turn = CProceduralSetup::FromTo( rotation.Rotate( primaryAxis ), primaryTarget );
        rotation = CProceduralSetup::Nlerp( TQuaternion::Identity(), turn, primaryWeight ) * rotation;
    }

    const Float32 secondaryWeight = weight * static_cast< Float32 >( MATH::Clamp01( m_pins.In( 5 ).GetNumber() ) );
    if ( secondaryWeight > 0.0f )
    {
        const TVector secondaryAxis = CProceduralSetup::Unit( m_pins.In( 6 ).GetVector(), TVector( 0.0f, 1.0f, 0.0f ) );
        const TVector secondaryTarget = AimDirection( hierarchy, bone, global.position, m_pins.In( 7 ).GetVector(), m_isSecondaryLocation, m_isSecondaryLocal );
        const TVector primaryNow = rotation.Rotate( primaryAxis );
        const TVector from = CProceduralSetup::Unit( rotation.Rotate( secondaryAxis ) - primaryNow * rotation.Rotate( secondaryAxis ).Dot( primaryNow ), TVector( 0.0f, 0.0f, 0.0f ) );
        const TVector to = CProceduralSetup::Unit( secondaryTarget - primaryNow * secondaryTarget.Dot( primaryNow ), TVector( 0.0f, 0.0f, 0.0f ) );
        if ( from.GetLength() > 0.5f && to.GetLength() > 0.5f )
            rotation = CProceduralSetup::Nlerp( TQuaternion::Identity(), CProceduralSetup::FromTo( from, to ), secondaryWeight ) * rotation;
    }
    global.rotation = rotation;
    hierarchy.SetGlobal( static_cast< UInt32 >( bone ), global, true );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsTransform::ExecuteAimConstraint( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CRigHierarchy& hierarchy = program.GetHierarchy( false );
    CRigHierarchy& initial = program.GetHierarchy( true );
    const Int32 child = m_pins.In( 0 ).GetItem();
    if ( !IsBoneOf( hierarchy, child ) )
        return;
    const TVector aimAxis = CProceduralSetup::Unit( m_pins.In( 1 ).GetVector(), TVector( 1.0f, 0.0f, 0.0f ) );
    const TVector upAxis = CProceduralSetup::Unit( m_pins.In( 2 ).GetVector(), TVector( 0.0f, 1.0f, 0.0f ) );
    const TVector worldUp = CProceduralSetup::Unit( m_pins.In( 3 ).GetVector(), TVector( 0.0f, 1.0f, 0.0f ) );

    // the weighted position of the parents, now and in the bind pose
    TVector target( 0.0f, 0.0f, 0.0f );
    TVector targetInitial( 0.0f, 0.0f, 0.0f );
    Float32 total = 0.0f;
    for ( size_t i=0; i<m_entryItems.size(); ++i )
    {
        const Int32 parent = m_entryItems[ i ]->GetItem();
        const Float32 weight = static_cast< Float32 >( m_entryValues[ i ]->GetNumber() );
        if ( !IsBoneOf( hierarchy, parent ) || weight <= 0.0f )
            continue;
        target = target + hierarchy.GetGlobal( static_cast< UInt32 >( parent ) ).position * weight;
        targetInitial = targetInitial + initial.GetGlobal( static_cast< UInt32 >( parent ) ).position * weight;
        total += weight;
    }
    if ( total <= 0.0f )
        return;
    target = target * ( 1.0f / total );
    targetInitial = targetInitial * ( 1.0f / total );

    TXform global = hierarchy.GetGlobal( static_cast< UInt32 >( child ) );
    const TXform initialGlobal = initial.GetGlobal( static_cast< UInt32 >( child ) );
    const TVector direction = CProceduralSetup::Unit( target - global.position, TVector( 0.0f, 0.0f, 0.0f ) );
    const TVector directionInitial = CProceduralSetup::Unit( targetInitial - initialGlobal.position, TVector( 0.0f, 0.0f, 0.0f ) );
    if ( direction.GetLength() < 0.5f || directionInitial.GetLength() < 0.5f )
        return;
    const TQuaternion aim = AimFrame( aimAxis, upAxis, direction, worldUp );
    const TQuaternion aimInitial = AimFrame( aimAxis, upAxis, directionInitial, worldUp );
    const TQuaternion result = aim * aimInitial.Inverse() * initialGlobal.rotation;
    global.rotation = CProceduralSetup::Nlerp( global.rotation, result, static_cast< Float32 >( MATH::Clamp01( m_pins.In( 4 ).GetNumber() ) ) );
    hierarchy.SetGlobal( static_cast< UInt32 >( child ), global, true );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsTransform::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_op )
    {
        case TOP_GET:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( m_pins.In( 1 ).GetBool() );
            const Int32 bone = m_pins.In( 0 ).GetItem();
            m_pins.Out( 0 ).SetTransform( IsBoneOf( hierarchy, bone ) ? ReadSpace( hierarchy, bone, m_isGlobal ) : TXform() );
            return;
        }
        case TOP_SET:
        case TOP_SETROTATION:
        case TOP_SETTRANSLATION:
        case TOP_SETSCALE:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( m_pins.In( 1 ).GetBool() );
            const Int32 bone = m_pins.In( 0 ).GetItem();
            const Float32 weight = static_cast< Float32 >( MATH::Clamp01( m_pins.In( 3 ).GetNumber() ) );
            if ( !IsBoneOf( hierarchy, bone ) || weight <= 0.0f )
                return;
            const TXform current = ReadSpace( hierarchy, bone, m_isGlobal );
            TXform target = current;
            if ( TOP_SET == m_op )
                target = m_pins.In( 2 ).GetTransform();
            else
            if ( TOP_SETROTATION == m_op )
                target.rotation = m_pins.In( 2 ).GetQuaternion();
            else
            if ( TOP_SETTRANSLATION == m_op )
                target.position = m_pins.In( 2 ).GetVector();
            else
                target.scale = m_pins.In( 2 ).GetVector();
            WriteSpace( hierarchy, bone, weight >= 1.0f ? target : TXform::Interpolate( current, target, weight ), m_isGlobal, m_pins.In( 4 ).GetBool() );
            return;
        }
        case TOP_MODIFY: ExecuteModify( program ); return;
        case TOP_RELATIVE:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( false );
            const Int32 child = m_pins.In( 0 ).GetItem();
            const Int32 parent = m_pins.In( 1 ).GetItem();
            if ( !IsBoneOf( hierarchy, child ) || !IsBoneOf( hierarchy, parent ) )
            {
                m_pins.Out( 0 ).SetTransform( TXform() );
                return;
            }
            m_pins.Out( 0 ).SetTransform( TXform::Combine( hierarchy.GetGlobal( static_cast< UInt32 >( parent ) ).Inverse(), hierarchy.GetGlobal( static_cast< UInt32 >( child ) ) ) );
            return;
        }
        case TOP_PARENT: ExecuteParentConstraint( program ); return;
        case TOP_AIM: ExecuteAim( program ); return;
        case TOP_AIMCONSTRAINT: ExecuteAimConstraint( program ); return;
        default: return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
