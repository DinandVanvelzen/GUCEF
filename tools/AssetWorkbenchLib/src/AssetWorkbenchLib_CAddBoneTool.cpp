/*
 *  AssetWorkbenchLib: the viewport tool that adds one bone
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

#include "gucefCORE_Logging.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CAddBoneTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAddBoneTool::RootBoneName = "RootBone";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

GEOMETRY::CDebugDrawList::TPoint
ToDraw( const CRigAuthoringTool::TPoint& p )
{
    return GEOMETRY::CDebugDrawList::TPoint( (Float32) p.x, (Float32) p.y, (Float32) p.z );
}

CORE::CString
PointText( const CRigAuthoringTool::TPoint& p )
{
    return "(" + CORE::FloatToString( (Float32) p.x ) + ", " + CORE::FloatToString( (Float32) p.y ) + ", " + CORE::FloatToString( (Float32) p.z ) + ")";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAddBoneTool::CAddBoneTool( CIWorkbenchStage& stage, const COrbitController& controller, CRigSelection& selection, CRigEditSession& session )
    : CRigAuthoringTool( stage, controller, selection, session )
    , m_parent()
    , m_name()
    , m_hasPreview( false )
    , m_surfacePoint()
    , m_joint()
    , m_radius( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAddBoneTool::~CAddBoneTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAddBoneTool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CAddBoneTool";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CAddBoneTool::Start( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_session.IsActive() )
    {
        problem = "Start joint edit (Bind) first: bones are added to the rig edit session";
        return false;
    }
    if ( GUCEF_NULL == m_session.GetSurfaceProbe() )
    {
        problem = "The surface of the model is not known: bones cannot be placed in it";
        return false;
    }
    m_parent.Clear();
    m_hasPreview = false;
    const CORE::CString primary = m_selection.GetPrimary();
    if ( !primary.IsNULLOrEmpty() && m_session.GetScene().FindNode( primary ) >= 0 )
        m_parent = primary;
    Activate( m_parent.IsNULLOrEmpty() ? CORE::CString( "Add bone: click the model where the root bone goes (Esc cancels)" )
                                       : "Add bone: click the surface of the model where the child of " + m_parent + " goes (Esc cancels)" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAddBoneTool::OnEnded( void )
{GUCEF_TRACE;

    // the name SetName() gave holds until a bone is added with it
    m_hasPreview = false;
}

/*-------------------------------------------------------------------------*/

void
CAddBoneTool::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAddBoneTool::GetParent( void ) const
{GUCEF_TRACE;

    return m_parent;
}

/*-------------------------------------------------------------------------*/

bool
CAddBoneTool::HasPreview( void ) const
{GUCEF_TRACE;

    return m_hasPreview;
}

/*-------------------------------------------------------------------------*/

const CAddBoneTool::TPoint&
CAddBoneTool::GetPreviewJoint( void ) const
{GUCEF_TRACE;

    return m_joint;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAddBoneTool::GetBoneName( void ) const
{GUCEF_TRACE;

    if ( !m_name.IsNULLOrEmpty() )
        return m_name;
    const ASSETCONVERTER::CAssetScene& scene = m_session.GetScene();
    if ( m_parent.IsNULLOrEmpty() )
        return CRigEditOperations::MakeUniqueName( scene, RootBoneName );
    for ( UInt32 n=1; n<100000; ++n )
    {
        const CORE::CString name = m_parent + "_child" + CORE::UInt32ToString( n );
        if ( scene.FindNode( name ) < 0 )
            return name;
    }
    return m_parent + "_child";
}

/*-------------------------------------------------------------------------*/

bool
CAddBoneTool::PickSurface( const TPoint& point, const TVector& normal, CORE::CString& message )
{GUCEF_TRACE;

    CRigSurfaceProbe* probe = m_session.GetSurfaceProbe();
    if ( !IsActive() || GUCEF_NULL == probe )
    {
        message = "The tool is not active";
        return false;
    }
    // the cross-section of a root bone is horizontal: the axis is the up axis of the model
    TPoint parent( point.x, point.y + probe->GetSize(), point.z );
    if ( !m_parent.IsNULLOrEmpty() && !GetJointPosition( m_parent, parent ) )
    {
        message = "The parent " + m_parent + " is not in the rig any more";
        return false;
    }
    TPoint joint;
    Float64 radius = 0.0;
    if ( !probe->PlaceJoint( point, normal, parent, joint, radius ) )
    {
        message = "No place inside the model was found under that point: click another point";
        return false;
    }
    m_surfacePoint = point;
    m_joint = joint;
    m_radius = radius;
    m_hasPreview = true;
    SetInstruction( "Add bone: " + GetBoneName() + " at " + PointText( joint ) + ". Enter adds it, a click places it again, Esc cancels" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddBoneTool::Accept( CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsActive() || !m_hasPreview )
    {
        message = "Click the surface of the model first";
        return false;
    }
    // the bone points from the parent to the new joint, with the up axis of the parent
    TVector primary( 0.0, 1.0, 0.0 );
    TVector up( 0.0, 0.0, 1.0 );
    TPoint parent;
    if ( !m_parent.IsNULLOrEmpty() && GetJointPosition( m_parent, parent ) )
    {
        primary = m_joint - parent;
        up = GetJointUp( m_parent );
    }
    const CORE::CString name = GetBoneName();
    const CORE::CDataNode op = CRigEditOperations::MakeAddBone( name, m_parent, CRigEditOperations::MakeBind( m_joint, primary, up ), CORE::CString::Empty );
    if ( !m_session.Commit( op, message ) )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAddBoneTool: Added " << name << ( m_parent.IsNULLOrEmpty() ? CORE::CString( " as a root bone" ) : " under " + m_parent ) << " at " << PointText( m_joint ) );
    CORE::CString::StringVector added;
    added.push_back( name );
    message = "Added " + name;
    m_name.Clear();
    FinishCommitted( added );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAddBoneTool::BuildPreview( GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    if ( !m_hasPreview )
        return;
    const CRigSurfaceProbe* probe = m_session.GetSurfaceProbe();
    const Float32 size = GUCEF_NULL != probe ? (Float32) probe->GetSize() : 1.0f;
    const UInt8 layer = (UInt8) PreviewLayer;
    const UInt8 xray = (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY;
    list.AddSphere( ToDraw( m_joint ), size * 0.012f, PreviewJointColour, layer, (UInt8) ( xray | GEOMETRY::CDebugDrawList::DRAWFLAG_SOLID ) );
    list.AddSphere( ToDraw( m_surfacePoint ), size * 0.006f, PreviewMarkColour, layer, xray );
    list.AddSegment( ToDraw( m_surfacePoint ), ToDraw( m_joint ), PreviewMarkColour, layer, xray );
    TPoint parent;
    if ( !m_parent.IsNULLOrEmpty() && GetJointPosition( m_parent, parent ) )
        list.AddSegment( ToDraw( parent ), ToDraw( m_joint ), PreviewBoneColour, layer, xray );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
