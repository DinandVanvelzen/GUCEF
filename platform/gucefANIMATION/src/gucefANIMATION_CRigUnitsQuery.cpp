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

#ifndef GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H
#include "gucefANIMATION_CIAnimationGroundProbe.h"
#define GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H ? */

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#include "gucefANIMATION_CRigLiteralParser.h"
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H
#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsQuery.h"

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

enum EQueryOp
{
    QOP_SPHERETRACE = 0, QOP_CHILDREN
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsQuery::CRigUnitsQuery( void )
    : CIRigUnit()
    , m_pins()
    , m_op( -1 )
    , m_boneNames()
    , m_inTree()
    , m_filter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsQuery::~CRigUnitsQuery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsQuery::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.push_back( "SphereTraceByTraceChannel" );
    names.push_back( "CollectionChildrenArray" );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsQuery::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    if ( name.Equals( "SphereTraceByTraceChannel", false ) )
    {
        m_op = QOP_SPHERETRACE;
        return m_pins.BindInputs( program, node, "Start:vector:len=;End:vector:len=;Radius:float:len=3", problem ) &&
               m_pins.BindOutputs( program, node, "bHit:bool;HitDistance:float;HitLocation:vector;HitNormal:vector", problem );
    }
    if ( name.Equals( "CollectionChildrenArray", false ) )
    {
        m_op = QOP_CHILDREN;
        if ( !m_pins.BindInputs( program, node, "Parent:item=;bIncludeParent:bool=true;bRecursive:bool=true", problem ) ||
             !m_pins.BindOutputs( program, node, "Items:items", problem )                                                 )
            return false;
        const UInt32 count = program.GetItemCount();
        m_boneNames.clear();
        for ( UInt32 b=0; b<count; ++b )
            m_boneNames.push_back( program.GetItemName( static_cast< Int32 >( b ) ).Lowercase() );
        m_inTree.assign( count, 0 );
        m_filter = CRigLiteralParser::Unquote( CRigProgramInstance::GetLiteral( node, "NameFilter", "" ) ).Lowercase();
        m_pins.Out( 0 ).ReserveItems( count );
        return true;
    }
    problem = "\"" + node.unit + "\" is not a query unit";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsQuery::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( QOP_SPHERETRACE == m_op )
    {
        const CIAnimationGroundProbe* probe = program.GetGroundProbe();
        const TVector& start = m_pins.In( 0 ).GetVector();
        const TVector& end = m_pins.In( 1 ).GetVector();
        const Float32 radius = static_cast< Float32 >( m_pins.In( 2 ).GetNumber() );
        TVector point( 0.0f, 0.0f, 0.0f );
        TVector normal( 0.0f, 1.0f, 0.0f );
        Float32 length = start.y - end.y + radius;
        length = length > 0.0f ? length : 0.0f;
        const bool hit = GUCEF_NULL != probe && probe->ProbeGround( start, length, point, normal );
        m_pins.Out( 0 ).SetBool( hit );
        m_pins.Out( 1 ).SetNumber( hit ? start.y - point.y : 0.0 );
        m_pins.Out( 2 ).SetVector( hit ? point : TVector( 0.0f, 0.0f, 0.0f ) );
        m_pins.Out( 3 ).SetVector( hit ? normal : TVector( 0.0f, 1.0f, 0.0f ) );
        return;
    }

    CRigHierarchy& hierarchy = program.GetHierarchy( false );
    CRigValue& items = m_pins.Out( 0 );
    items.ClearItems();
    const Int32 parent = m_pins.In( 0 ).GetItem();
    if ( parent < 0 || static_cast< UInt32 >( parent ) >= hierarchy.GetItemCount() )
        return;
    const bool includeParent = m_pins.In( 1 ).GetBool();
    const bool isRecursive = m_pins.In( 2 ).GetBool();
    const UInt32 count = hierarchy.GetItemCount();
    for ( UInt32 b=0; b<count; ++b )
    {
        const Int32 up = hierarchy.GetParent( b );
        m_inTree[ b ] = ( static_cast< Int32 >( b ) == parent ) || ( up >= 0 && 0 != m_inTree[ static_cast< size_t >( up ) ] ) ? 1 : 0;
        bool take = false;
        if ( static_cast< Int32 >( b ) == parent )
            take = includeParent;
        else
        if ( 0 != m_inTree[ b ] )
            take = isRecursive || up == parent;
        if ( take && ( m_filter.IsNULLOrEmpty() || m_boneNames[ b ].HasSubstr( m_filter ) >= 0 ) )
            items.AddItem( static_cast< Int32 >( b ) );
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
