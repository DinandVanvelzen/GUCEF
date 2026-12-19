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

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#include "gucefANIMATION_CRigLiteralParser.h"
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H
#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */

#include "gucefANIMATION_CRigUnitsHierarchy.h"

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

enum EHierarchyOp
{
    HOP_NONE = -1, HOP_GETPARENT = 0, HOP_ADDPARENT, HOP_PROJECT, HOP_OFFSET, HOP_GETARRAY, HOP_SETARRAY, HOP_AIMBONE, HOP_TWOBONEIK,
    HOP_COLLECTIONITEMS, HOP_COLLECTIONUNION, HOP_COLLECTIONSEARCH, HOP_COUNT
};

static const char* const HierarchyUnitNames[ HOP_COUNT ] =
{
    "HierarchyGetParent", "AddParent", "ProjectTransformToNewParent", "OffsetTransformForItem", "GetTransformItemArray",
    "SetTransformItemArray", "AimBoneMath", "TwoBoneIKSimplePerItem", "CollectionItems", "CollectionUnion", "CollectionNameSearchArray"
};

/*-------------------------------------------------------------------------*/

static bool
IsBone( const CRigHierarchy& hierarchy, Int32 item ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return item >= 0 && static_cast< UInt32 >( item ) < hierarchy.GetItemCount();
}

/*-------------------------------------------------------------------------*/

static TXform
Read( CRigHierarchy& hierarchy, Int32 item, bool isGlobal ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsBone( hierarchy, item ) )
        return TXform();
    return isGlobal ? hierarchy.GetGlobal( static_cast< UInt32 >( item ) ) : hierarchy.GetLocal( static_cast< UInt32 >( item ) );
}

/*-------------------------------------------------------------------------*/

static void
Write( CRigHierarchy& hierarchy, Int32 item, const TXform& value, bool isGlobal, bool propagate ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsBone( hierarchy, item ) )
        return;
    if ( isGlobal )
        hierarchy.SetGlobal( static_cast< UInt32 >( item ), value, propagate );
    else
        hierarchy.SetLocal( static_cast< UInt32 >( item ), value, propagate );
}

/*-------------------------------------------------------------------------*/

/** The direction an aim target of a bone as seen from its space item names, in model space */
static TVector
AimTarget( CRigHierarchy& hierarchy, Int32 spaceItem, const TVector& target, bool isLocation, const TVector& origin ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TVector world = target;
    if ( IsBone( hierarchy, spaceItem ) )
    {
        const TXform& space = hierarchy.GetGlobal( static_cast< UInt32 >( spaceItem ) );
        world = isLocation ? TXform::Combine( space, TXform( target, TQuaternion::Identity(), TVector( 1.0f, 1.0f, 1.0f ) ) ).position : space.rotation.Rotate( target );
    }
    return CProceduralSetup::Unit( isLocation ? world - origin : world, TVector( 0.0f, 0.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

/** The rotation that turns 'axis' to 'direction' and then about 'direction' to bring 'upAxis' towards 'up' */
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

/*-------------------------------------------------------------------------*/

/** Turns the chain A, B, C so that C ends at 'target' with the bend towards 'pole' (a direction in model space) */
static void
SolveTwoBone( CRigHierarchy& hierarchy, Int32 a, Int32 b, Int32 c, const TVector& target, const TVector& pole, Float32 lengthA, Float32 lengthB,
              bool enableStretch, Float32 stretchStart, Float32 stretchMax, Float32 weight, bool propagate ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 ia = static_cast< UInt32 >( a );
    const UInt32 ib = static_cast< UInt32 >( b );
    const TXform originalA = hierarchy.GetGlobal( ia );
    const TXform originalB = hierarchy.GetGlobal( ib );
    const TVector pa = originalA.position;
    const TVector pb = originalB.position;
    const TVector pc = hierarchy.GetGlobal( static_cast< UInt32 >( c ) ).position;
    Float32 la = lengthA > 0.0f ? lengthA : ( pb - pa ).GetLength();
    Float32 lb = lengthB > 0.0f ? lengthB : ( pc - pb ).GetLength();
    const Float32 reach = ( target - pa ).GetLength();
    if ( la < 1e-6f || lb < 1e-6f || reach < 1e-6f )
        return;
    if ( enableStretch && reach > ( la + lb ) * stretchStart )
    {
        const Float32 ratio = reach / ( la + lb );
        const Float32 scale = ( ratio < stretchMax ? ratio : stretchMax ) / 1.0f;
        la *= scale;
        lb *= scale;
    }
    const TVector dir = ( target - pa ) * ( 1.0f / reach );
    Float32 d = reach;
    const Float32 minimum = ( la > lb ? la - lb : lb - la ) + 1e-4f;
    const Float32 maximum = la + lb - 1e-4f;
    d = d < minimum ? minimum : ( d > maximum ? maximum : d );
    const Float32 x = ( la * la + d * d - lb * lb ) / ( 2.0f * la * d );
    const Float32 clampedX = x < -1.0f ? -1.0f : ( x > 1.0f ? 1.0f : x );
    const Float32 along = la * clampedX;
    const Float32 height = la * static_cast< Float32 >( ::sqrt( 1.0f - clampedX * clampedX ) );
    TVector bend = CProceduralSetup::Unit( pole - dir * pole.Dot( dir ), TVector( 0.0f, 0.0f, 0.0f ) );
    if ( bend.GetLength() < 0.5f )
        bend = CProceduralSetup::Unit( ( pb - pa ) - dir * ( pb - pa ).Dot( dir ), TVector( 0.0f, 0.0f, 0.0f ) );
    const TVector newB = pa + dir * along + bend * height;
    const TVector end = pa + dir * d;

    TXform solvedA = originalA;
    solvedA.rotation = CProceduralSetup::FromTo( CProceduralSetup::Unit( pb - pa, TVector( 1.0f, 0.0f, 0.0f ) ), CProceduralSetup::Unit( newB - pa, TVector( 1.0f, 0.0f, 0.0f ) ) ) * originalA.rotation;
    const bool propagateAll = true;
    hierarchy.SetGlobal( ia, TXform::Interpolate( originalA, solvedA, weight ), propagateAll );
    const TXform movedB = hierarchy.GetGlobal( ib );
    const TVector movedC = hierarchy.GetGlobal( static_cast< UInt32 >( c ) ).position;
    TXform solvedB = movedB;
    solvedB.rotation = CProceduralSetup::FromTo( CProceduralSetup::Unit( movedC - movedB.position, TVector( 1.0f, 0.0f, 0.0f ) ), CProceduralSetup::Unit( end - movedB.position, TVector( 1.0f, 0.0f, 0.0f ) ) ) * movedB.rotation;
    hierarchy.SetGlobal( ib, TXform::Interpolate( movedB, solvedB, weight ), propagate );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsHierarchy::CRigUnitsHierarchy( void )
    : CIRigUnit()
    , m_op( HOP_NONE )
    , m_pins()
    , m_isGlobal( true )
    , m_isLocation( false )
    , m_isPrimaryLocation( false )
    , m_isSecondaryLocation( false )
    , m_collectionType( 0 )
    , m_names()
    , m_boneNames()
    , m_a( GUCEF_NULL )
    , m_b( GUCEF_NULL )
    , m_scratch( RIGVALUE_TRANSFORM )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsHierarchy::~CRigUnitsHierarchy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsHierarchy::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( Int32 i=0; i<HOP_COUNT; ++i )
        names.push_back( HierarchyUnitNames[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsHierarchy::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = HOP_NONE;
    for ( Int32 i=0; i<HOP_COUNT; ++i )
    {
        if ( name.Equals( HierarchyUnitNames[ i ], false ) )
            m_op = i;
    }
    m_isGlobal = !CRigProgramInstance::GetLiteral( node, "Space", "GlobalSpace" ).Lowercase().StartsWith( "local" );
    m_names.clear();
    switch ( m_op )
    {
        case HOP_GETPARENT:
            return m_pins.BindInputs( program, node, "Child:item=;bInitial:bool=false", problem ) && m_pins.BindOutputs( program, node, "Parent:item", problem );
        case HOP_ADDPARENT:
            return m_pins.BindInputs( program, node, "Child:item=;Parent:item=", problem );
        case HOP_PROJECT:
            return m_pins.BindInputs( program, node, "Child:item=;bChildInitial:bool=false;OldParent:item=;bOldParentInitial:bool=false;NewParent:item=;bNewParentInitial:bool=false", problem ) &&
                   m_pins.BindOutputs( program, node, "Transform:transform", problem );
        case HOP_OFFSET:
            return m_pins.BindInputs( program, node, "Item:item=;OffsetTransform:transform=;Weight:float=1;bPropagateToChildren:bool=true", problem );
        case HOP_GETARRAY:
        {
            if ( !m_pins.BindInputs( program, node, "Items:items=;bInitial:bool=false", problem ) || !m_pins.BindOutputs( program, node, "Transforms:array", problem ) )
                return false;
            m_pins.Out( 0 ).SetArrayType( RIGVALUE_TRANSFORM );
            m_pins.Out( 0 ).ReserveElements( program.GetItemCount() );
            return true;
        }
        case HOP_SETARRAY:
        {
            m_a = program.ResolveArrayInput( node, "Transforms", RIGVALUE_TRANSFORM, problem );
            return GUCEF_NULL != m_a && m_pins.BindInputs( program, node, "Items:items=;bInitial:bool=false;Weight:float=1;bPropagateToChildren:bool=true", problem );
        }
        case HOP_AIMBONE:
        {
            m_isPrimaryLocation = CRigProgramInstance::GetLiteral( node, "Primary.Kind", "Direction" ).Lowercase().StartsWith( "loc" );
            m_isSecondaryLocation = CRigProgramInstance::GetLiteral( node, "Secondary.Kind", "Direction" ).Lowercase().StartsWith( "loc" );
            const CORE::CString inputs = CORE::CString( "InputTransform:transform=;Weight:float=1;Primary.Weight:float=1;Primary.Axis:vector:dir=(X=1,Y=0,Z=0);Primary.Target:vector:" ) +
                                         ( m_isPrimaryLocation ? "len" : "dir" ) + "=(X=1,Y=0,Z=0);Primary.Space:item=;Secondary.Weight:float=0;Secondary.Axis:vector:dir=(X=0,Y=1,Z=0);Secondary.Target:vector:" +
                                         ( m_isSecondaryLocation ? "len" : "dir" ) + "=(X=0,Y=1,Z=0);Secondary.Space:item=";
            return m_pins.BindInputs( program, node, inputs.C_String(), problem ) && m_pins.BindOutputs( program, node, "Result:transform", problem );
        }
        case HOP_TWOBONEIK:
        {
            m_isLocation = CRigProgramInstance::GetLiteral( node, "PoleVectorKind", "Direction" ).Lowercase().StartsWith( "loc" );
            const CORE::CString inputs = CORE::CString( "ItemA:item=;ItemB:item=;EffectorItem:item=;Effector:transform=;Weight:float=1;bPropagateToChildren:bool=true;PoleVector:vector:" ) +
                                         ( m_isLocation ? "len" : "dir" ) + "=;PoleVectorSpace:item=;bEnableStretch:bool=false;StretchStartRatio:float=1;StretchMaximumRatio:float=1;ItemALength:float:len=0;ItemBLength:float:len=0";
            return m_pins.BindInputs( program, node, inputs.C_String(), problem );
        }
        case HOP_COLLECTIONITEMS:
        {
            for ( UInt32 n=0; CRigProgramInstance::HasInput( node, "Items." + CORE::UInt32ToString( n ) ); ++n )
            {
                const CORE::CString base = "Items." + CORE::UInt32ToString( n );
                const CORE::CString itemName = CRigLiteralParser::Unquote( CRigProgramInstance::GetLiteral( node, ( base + ".Name" ).C_String(), "" ) );
                const CORE::CString itemType = CRigProgramInstance::GetLiteral( node, ( base + ".Type" ).C_String(), "" );
                const Int32 item = program.FindItem( itemName, itemType );
                if ( item >= 0 )
                    m_names.push_back( item );
            }
            if ( !m_pins.BindOutputs( program, node, "Collection:items", problem ) )
                return false;
            m_pins.Out( 0 ).ReserveItems( program.GetItemCount() );
            return true;
        }
        case HOP_COLLECTIONUNION:
        {
            if ( !m_pins.BindInputs( program, node, "A:items=;B:items=", problem ) || !m_pins.BindOutputs( program, node, "Collection:items", problem ) )
                return false;
            m_pins.Out( 0 ).ReserveItems( program.GetItemCount() );
            return true;
        }
        case HOP_COLLECTIONSEARCH:
        {
            // the items of the type (ERigElementType::Bone, ::Null, ::Control, ...; All for every type) in item order
            CORE::CString type = CRigProgramInstance::GetLiteral( node, "TypeToSearch", "Bone" );
            const Int32 cut = type.HasSubstr( "::", true );
            if ( cut >= 0 )
                type = type.CutChars( static_cast< UInt32 >( cut ) + 2, true );
            const bool isAnyType = type.Equals( "All", false );
            m_boneNames.clear();
            for ( UInt32 b=0; b<program.GetItemCount(); ++b )
            {
                if ( isAnyType || type.Equals( program.GetItemType( static_cast< Int32 >( b ) ), false ) )
                {
                    m_names.push_back( static_cast< Int32 >( b ) );
                    m_boneNames.push_back( program.GetItemName( static_cast< Int32 >( b ) ).Lowercase() );
                }
            }
            m_collectionType = m_names.empty() ? 0 : 1;
            if ( !m_pins.BindInputs( program, node, "PartialName:name=", problem ) || !m_pins.BindOutputs( program, node, "Items:items", problem ) )
                return false;
            m_pins.Out( 0 ).ReserveItems( program.GetItemCount() );
            return true;
        }
        default:
            problem = "\"" + node.unit + "\" is not a hierarchy unit";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsHierarchy::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_op )
    {
        case HOP_GETPARENT:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( m_pins.In( 1 ).GetBool() );
            const Int32 child = m_pins.In( 0 ).GetItem();
            m_pins.Out( 0 ).SetItem( IsBone( hierarchy, child ) ? hierarchy.GetParent( static_cast< UInt32 >( child ) ) : -1 );
            return;
        }
        case HOP_ADDPARENT:
        {
            const Int32 child = m_pins.In( 0 ).GetItem();
            const Int32 parent = m_pins.In( 1 ).GetItem();
            CRigHierarchy& initial = program.GetHierarchy( true );
            CRigHierarchy& current = program.GetHierarchy( false );
            if ( !IsBone( current, child ) || !IsBone( current, parent ) )
                return;
            const bool isSingleParent = static_cast< UInt32 >( child ) < program.GetSkeleton().GetBoneCount();
            if ( isSingleParent || current.GetParent( static_cast< UInt32 >( child ) ) < 0 )
            {
                initial.SetParent( static_cast< UInt32 >( child ), parent, true );
                current.SetParent( static_cast< UInt32 >( child ), parent, true );
            }
            return;
        }
        case HOP_PROJECT:
        {
            const TXform child = Read( program.GetHierarchy( m_pins.In( 1 ).GetBool() ), m_pins.In( 0 ).GetItem(), true );
            const TXform oldParent = Read( program.GetHierarchy( m_pins.In( 3 ).GetBool() ), m_pins.In( 2 ).GetItem(), true );
            const TXform newParent = Read( program.GetHierarchy( m_pins.In( 5 ).GetBool() ), m_pins.In( 4 ).GetItem(), true );
            m_pins.Out( 0 ).SetTransform( TXform::Combine( newParent, TXform::Combine( oldParent.Inverse(), child ) ) );
            return;
        }
        case HOP_OFFSET:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( false );
            const Int32 item = m_pins.In( 0 ).GetItem();
            if ( !IsBone( hierarchy, item ) )
                return;
            const TXform local = hierarchy.GetLocal( static_cast< UInt32 >( item ) );
            const TXform offset = TXform::Interpolate( TXform(), m_pins.In( 1 ).GetTransform(), static_cast< Float32 >( m_pins.In( 2 ).GetNumber() ) );
            hierarchy.SetLocal( static_cast< UInt32 >( item ), TXform::Combine( local, offset ), m_pins.In( 3 ).GetBool() );
            return;
        }
        case HOP_GETARRAY:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( m_pins.In( 1 ).GetBool() );
            const CRigValue::TItemVector& items = m_pins.In( 0 ).GetItems();
            CRigValue& out = m_pins.Out( 0 );
            out.ClearElements();
            m_scratch.SetType( RIGVALUE_TRANSFORM );
            for ( size_t i=0; i<items.size(); ++i )
            {
                m_scratch.SetTransform( Read( hierarchy, items[ i ], m_isGlobal ) );
                out.AddElement( m_scratch );
            }
            return;
        }
        case HOP_SETARRAY:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( m_pins.In( 1 ).GetBool() );
            const CRigValue::TItemVector& items = m_pins.In( 0 ).GetItems();
            const Float32 weight = static_cast< Float32 >( m_pins.In( 2 ).GetNumber() );
            const bool propagate = m_pins.In( 3 ).GetBool();
            m_scratch.SetType( RIGVALUE_TRANSFORM );
            for ( UInt32 i=0; i<static_cast< UInt32 >( items.size() ) && i<m_a->GetElementCount(); ++i )
            {
                m_a->GetElement( i, m_scratch );
                const TXform current = Read( hierarchy, items[ i ], m_isGlobal );
                Write( hierarchy, items[ i ], weight >= 1.0f ? m_scratch.GetTransform() : TXform::Interpolate( current, m_scratch.GetTransform(), weight ), m_isGlobal, propagate );
            }
            return;
        }
        case HOP_AIMBONE:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( false );
            const TXform input = m_pins.In( 0 ).GetTransform();
            TXform result = input;
            const TVector origin = input.position;
            const Float32 primaryWeight = static_cast< Float32 >( m_pins.In( 2 ).GetNumber() );
            const Float32 secondaryWeight = static_cast< Float32 >( m_pins.In( 6 ).GetNumber() );
            if ( primaryWeight > 0.0f )
            {
                const TVector primary = AimTarget( hierarchy, m_pins.In( 5 ).GetItem(), m_pins.In( 4 ).GetVector(), m_isPrimaryLocation, origin );
                const TVector secondary = AimTarget( hierarchy, m_pins.In( 9 ).GetItem(), m_pins.In( 8 ).GetVector(), m_isSecondaryLocation, origin );
                const TVector primaryAxis = CProceduralSetup::Unit( m_pins.In( 3 ).GetVector(), TVector( 1.0f, 0.0f, 0.0f ) );
                const TVector secondaryAxis = CProceduralSetup::Unit( m_pins.In( 7 ).GetVector(), TVector( 0.0f, 1.0f, 0.0f ) );
                if ( primary.GetLength() > 0.5f )
                {
                    // the axes are those of the input transform: turn the world directions into its space
                    const TQuaternion toLocal = input.rotation.Inverse();
                    const TVector localPrimary = toLocal.Rotate( primary );
                    const TVector localSecondary = toLocal.Rotate( secondary );
                    TQuaternion delta = secondaryWeight > 0.0f && secondary.GetLength() > 0.5f ? AimFrame( primaryAxis, secondaryAxis, localPrimary, localSecondary ) : CProceduralSetup::FromTo( primaryAxis, localPrimary );
                    result.rotation = input.rotation * delta;
                }
            }
            const Float32 weight = static_cast< Float32 >( m_pins.In( 1 ).GetNumber() );
            m_pins.Out( 0 ).SetTransform( weight >= 1.0f ? result : TXform::Interpolate( input, result, weight ) );
            return;
        }
        case HOP_TWOBONEIK:
        {
            CRigHierarchy& hierarchy = program.GetHierarchy( false );
            const Int32 a = m_pins.In( 0 ).GetItem();
            const Int32 b = m_pins.In( 1 ).GetItem();
            const Int32 c = m_pins.In( 2 ).GetItem();
            if ( !IsBone( hierarchy, a ) || !IsBone( hierarchy, b ) || !IsBone( hierarchy, c ) )
                return;
            const TXform effector = m_pins.In( 3 ).GetTransform();
            const Float32 weight = static_cast< Float32 >( m_pins.In( 4 ).GetNumber() );
            const TVector origin = hierarchy.GetGlobal( static_cast< UInt32 >( a ) ).position;
            const TVector pole = AimTarget( hierarchy, m_pins.In( 7 ).GetItem(), m_pins.In( 6 ).GetVector(), m_isLocation, origin );
            SolveTwoBone( hierarchy, a, b, c, effector.position, pole, static_cast< Float32 >( m_pins.In( 11 ).GetNumber() ), static_cast< Float32 >( m_pins.In( 12 ).GetNumber() ),
                          m_pins.In( 8 ).GetBool(), static_cast< Float32 >( m_pins.In( 9 ).GetNumber() ), static_cast< Float32 >( m_pins.In( 10 ).GetNumber() ), weight, m_pins.In( 5 ).GetBool() );
            return;
        }
        case HOP_COLLECTIONITEMS:
        {
            CRigValue& out = m_pins.Out( 0 );
            out.ClearItems();
            for ( size_t i=0; i<m_names.size(); ++i )
                out.AddItem( m_names[ i ] );
            return;
        }
        case HOP_COLLECTIONUNION:
        {
            CRigValue& out = m_pins.Out( 0 );
            out.ClearItems();
            const CRigValue::TItemVector& left = m_pins.In( 0 ).GetItems();
            const CRigValue::TItemVector& right = m_pins.In( 1 ).GetItems();
            for ( size_t i=0; i<left.size(); ++i )
                out.AddItem( left[ i ] );
            for ( size_t i=0; i<right.size(); ++i )
            {
                bool known = false;
                for ( size_t j=0; j<left.size() && !known; ++j )
                    known = left[ j ] == right[ i ];
                if ( !known )
                    out.AddItem( right[ i ] );
            }
            return;
        }
        case HOP_COLLECTIONSEARCH:
        {
            CRigValue& out = m_pins.Out( 0 );
            out.ClearItems();
            if ( 0 == m_collectionType )
                return;
            const CORE::CString part = m_pins.In( 0 ).GetName().Lowercase();
            for ( size_t b=0; b<m_boneNames.size(); ++b )
            {
                if ( part.IsNULLOrEmpty() || m_boneNames[ b ].HasSubstr( part ) >= 0 )
                    out.AddItem( m_names[ b ] );
            }
            return;
        }
        default:
            return;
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
