/*
 *  AssetWorkbenchLib: the joints and bones of a skeleton drawn over a model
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

#include <algorithm>
#include <math.h>

#include <OgreBone.h>
#include <OgreMatrix3.h>
#include <OgreSceneManager.h>
#include <OgreSkeletonInstance.h>
#include <OgreSubMesh.h>

#ifndef GUCEF_GEOMETRY_CTSPHERE_H
#include "gucefGEOMETRY_CTSphere.h"
#define GUCEF_GEOMETRY_CTSPHERE_H
#endif /* GUCEF_GEOMETRY_CTSPHERE_H ? */

#ifndef GUCEF_GEOMETRY_CTCAPSULE_H
#include "gucefGEOMETRY_CTCapsule.h"
#define GUCEF_GEOMETRY_CTCAPSULE_H
#endif /* GUCEF_GEOMETRY_CTCAPSULE_H ? */

#ifndef ASSETWORKBENCHLIB_COGREMESHINSPECTOR_H
#include "AssetWorkbenchLib_COgreMeshInspector.h"
#define ASSETWORKBENCHLIB_COGREMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_COGREMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#include "AssetWorkbenchLib_CShowcaseView.h"
#define ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSHOWCASEVIEW_H ? */

#include "AssetWorkbenchLib_CSkeletonOverlay.h"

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

const Float32 CSkeletonOverlay::MinimumSizeScale = 0.25f;
const Float32 CSkeletonOverlay::MaximumSizeScale = 4.0f;
const UInt32 CSkeletonOverlay::LabelPixelHeight = 14;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GEOMETRY::CDebugDrawList TList;

/** The colours of the overlay, 0xRRGGBBAA */
const UInt32 JointColour = 0x7C9BD2FF;          /**< blue grey */
const UInt32 BoneColour = 0x6A84B4FF;
const UInt32 SelectedColour = 0xFF8C1EFF;       /**< orange */
const UInt32 HoveredColour = 0xFFDC3CFF;        /**< yellow */
const UInt32 DeadColour = 0x7A7A7AFF;           /**< grey: a joint without weighted vertices */
const UInt32 OutlineColour = 0x1A2233FF;
const UInt32 LabelPlateColour = 0x12141ADC;
const Float32 LabelPadPixels = 3.0f;

/** The light that shades the faces of the bones, in the space of the content node */
const Ogre::Vector3 ShadeLight = Ogre::Vector3( 0.35f, 0.8f, 0.45f ).normalisedCopy();

Ogre::Vector3
ToOgre( const CSkeletonOverlay::TPoint& point )
{
    return Ogre::Vector3( point.x, point.y, point.z );
}

Ogre::Vector3
ToOgre( const CSkeletonOverlay::TVector& vector )
{
    return Ogre::Vector3( vector.x, vector.y, vector.z );
}

CSkeletonOverlay::TPoint
ToPoint( const Ogre::Vector3& vector )
{
    return CSkeletonOverlay::TPoint( vector.x, vector.y, vector.z );
}

CSkeletonOverlay::TVector
ToVector( const Ogre::Vector3& vector )
{
    return CSkeletonOverlay::TVector( vector.x, vector.y, vector.z );
}

/** The colour with its red, green and blue times a factor */
UInt32
Shade( UInt32 colour, Float32 factor )
{
    const Float32 r = (Float32) ( ( colour >> 24 ) & 0xFF ) * factor;
    const Float32 g = (Float32) ( ( colour >> 16 ) & 0xFF ) * factor;
    const Float32 b = (Float32) ( ( colour >> 8 ) & 0xFF ) * factor;
    return TList::MakeColour( (UInt8) ( r > 255.0f ? 255.0f : r ), (UInt8) ( g > 255.0f ? 255.0f : g ), (UInt8) ( b > 255.0f ? 255.0f : b ), (UInt8) ( colour & 0xFF ) );
}

CORE::CString
Number( Float64 value, Int32 decimals )
{
    return GUI::CPropertyRowDescriptor::NumberToText( value, decimals );
}

CORE::CString
VectorText( const Ogre::Vector3& value, Int32 decimals )
{
    return Number( value.x, decimals ) + ", " + Number( value.y, decimals ) + ", " + Number( value.z, decimals );
}

/** Euler angles in degrees, X then Y then Z */
CORE::CString
RotationText( const Ogre::Quaternion& rotation )
{
    Ogre::Matrix3 matrix;
    rotation.ToRotationMatrix( matrix );
    Ogre::Radian x, y, z;
    matrix.ToEulerAnglesXYZ( x, y, z );
    return Number( x.valueDegrees(), 1 ) + ", " + Number( y.valueDegrees(), 1 ) + ", " + Number( z.valueDegrees(), 1 );
}

/** A name of a joint as a name of a folder of the bone tree: no separators of paths */
CORE::CString
TreeName( const CORE::CString& name )
{
    const CORE::CString plain = name.ReplaceChar( '/', '_' ).ReplaceChar( '\\', '_' );
    return plain.IsNULLOrEmpty() ? CORE::CString( "_" ) : plain;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonOverlay::SJoint::SJoint( void )
    : name()
    , treePath()
    , parent( -1 )
    , childCount( 0 )
    , handle( 0 )
    , position()
    , bindPosition()
    , bindTranslation( Ogre::Vector3::ZERO )
    , bindRotation( Ogre::Quaternion::IDENTITY )
    , bindScale( Ogre::Vector3::UNIT_SCALE )
    , influencedVertices( 0 )
    , dominatedVertices( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonOverlay::CSkeletonOverlay( CWorkbenchStage& stage )
    : CORE::CObserver()
    , m_stage( stage )
    , m_entity( GUCEF_NULL )
    , m_renderer()
    , m_list()
    , m_joints()
    , m_tree( GUCEF_NEW CSceneTreeFileSystemAccess( "Skeleton" ) )
    , m_treePtr( m_tree )
    , m_selection( GUCEF_NULL )
    , m_visible( false )
    , m_xray( true )
    , m_namesMode( NAMES_SELECTED )
    , m_sizeScale( 1.0f )
    , m_baseRadius( 0.01f )
    , m_modelRadius( 1.0f )
    , m_hovered( -1 )
    , m_hasWeights( false )
    , m_hasCamera( false )
    , m_eye()
    , m_forward( 0.0f, 0.0f, -1.0f )
    , m_right( 1.0f, 0.0f, 0.0f )
    , m_up( 0.0f, 1.0f, 0.0f )
    , m_tanHalfFieldOfView( 0.414f )
    , m_viewHeight( 0 )
    , m_labelBoxes()
    , m_textLines()
    , m_occluders()
    , m_occluderBvh()
    , m_occludersRead( false )
{GUCEF_TRACE;

    m_list.Reserve( 4096, 4096, 256, 0, 0 );
}

/*-------------------------------------------------------------------------*/

CSkeletonOverlay::~CSkeletonOverlay()
{GUCEF_TRACE;

    SetSelection( GUCEF_NULL );
    Detach();
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::Attach( Ogre::Entity* entity, Float32 modelRadius )
{GUCEF_TRACE;

    Detach();
    if ( GUCEF_NULL == entity || !entity->hasSkeleton() || GUCEF_NULL == entity->getSkeleton() )
        return false;
    m_entity = entity;
    m_modelRadius = modelRadius > 0.0f ? modelRadius : 1.0f;
    ReadJoints();
    CountInfluences();
    BuildTree();

    // the size from the lengths of the bones in the bind pose
    GUCEF::vector< Float32 > lengths;
    for ( size_t i=0; i<m_joints.size(); ++i )
    {
        if ( m_joints[ i ].parent < 0 )
            continue;
        const Float32 length = ( ToOgre( m_joints[ i ].bindPosition ) - ToOgre( m_joints[ (size_t) m_joints[ i ].parent ].bindPosition ) ).length();
        if ( length > 1e-6f )
            lengths.push_back( length );
    }
    Float32 median = 0.0f;
    if ( !lengths.empty() )
    {
        std::nth_element( lengths.begin(), lengths.begin() + lengths.size() / 2, lengths.end() );
        median = lengths[ lengths.size() / 2 ];
    }
    m_baseRadius = ComputeJointRadius( median, m_modelRadius );
    Rebuild();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::Detach( void )
{GUCEF_TRACE;

    m_entity = GUCEF_NULL;
    m_joints.clear();
    m_hovered = -1;
    m_hasWeights = false;
    m_list.Clear();
    m_tree->SetTree( CSceneTreeFileSystemAccess::TNodeVector() );
    m_occluderBvh.Clear();
    m_occluders = GEOMETRY::CTTriangleMesh< Float32 >();
    m_occludersRead = false;
    // the renderer is made again on the scene manager of the stage when the next skeleton is shown
    if ( m_renderer.IsInitialized() )
    {
        m_renderer.Shutdown();
        if ( m_stage.IsInitialized() )
            m_stage.MarkDirty();
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetSelection( CRigSelection* selection )
{GUCEF_TRACE;

    if ( selection == m_selection )
        return;
    if ( GUCEF_NULL != m_selection )
        UnsubscribeFrom( *m_selection );
    m_selection = selection;
    if ( GUCEF_NULL != m_selection )
    {
        TEventCallback callback( this, &CSkeletonOverlay::OnSelectionChanged );
        SubscribeTo( m_selection, CRigSelection::SelectionChangedEvent, callback );
    }
    Rebuild();
}

/*-------------------------------------------------------------------------*/

CRigSelection*
CSkeletonOverlay::GetSelection( void ) const
{GUCEF_TRACE;

    return m_selection;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Rebuild();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetVisible( bool visible )
{GUCEF_TRACE;

    if ( visible == m_visible )
        return;
    m_visible = visible;
    Rebuild();
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::IsVisible( void ) const
{GUCEF_TRACE;

    return m_visible;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetXRay( bool xray )
{GUCEF_TRACE;

    if ( xray == m_xray )
        return;
    m_xray = xray;
    Rebuild();
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::GetXRay( void ) const
{GUCEF_TRACE;

    return m_xray;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetNamesMode( ENamesMode mode )
{GUCEF_TRACE;

    if ( mode < NAMES_NONE || mode >= NAMES_COUNT || mode == m_namesMode )
        return;
    m_namesMode = mode;
    Rebuild();
}

/*-------------------------------------------------------------------------*/

CSkeletonOverlay::ENamesMode
CSkeletonOverlay::GetNamesMode( void ) const
{GUCEF_TRACE;

    return m_namesMode;
}

/*-------------------------------------------------------------------------*/

const char*
CSkeletonOverlay::GetNamesModeName( ENamesMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case NAMES_NONE:        return "None";
        case NAMES_SELECTED:    return "Selected";
        case NAMES_ALL:         return "All";
        default:                return "";
    }
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetSizeScale( Float32 scale )
{GUCEF_TRACE;

    const Float32 clamped = scale < MinimumSizeScale ? MinimumSizeScale : ( scale > MaximumSizeScale ? MaximumSizeScale : scale );
    if ( clamped == m_sizeScale )
        return;
    m_sizeScale = clamped;
    Rebuild();
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonOverlay::GetSizeScale( void ) const
{GUCEF_TRACE;

    return m_sizeScale;
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonOverlay::GetJointRadius( void ) const
{GUCEF_TRACE;

    return m_baseRadius * m_sizeScale;
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonOverlay::ComputeJointRadius( Float32 medianBoneLength, Float32 modelRadius )
{GUCEF_TRACE;

    const Float32 low = 0.004f * modelRadius;
    const Float32 high = 0.02f * modelRadius;
    const Float32 wanted = 0.25f * medianBoneLength;
    return wanted < low ? low : ( wanted > high ? high : wanted );
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetHoveredJoint( Int32 index )
{GUCEF_TRACE;

    const Int32 hovered = index >= 0 && (size_t) index < m_joints.size() ? index : -1;
    if ( hovered == m_hovered )
        return;
    m_hovered = hovered;
    Rebuild();
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonOverlay::GetHoveredJoint( void ) const
{GUCEF_TRACE;

    return m_hovered;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::SetCamera( const COrbitController& controller, UInt32 viewHeightInPixels )
{GUCEF_TRACE;

    // the camera of the world in the space of the content node, where the joints are
    COrbitController::SVector3 eye = controller.GetEye();
    COrbitController::SVector3 forward, right, up;
    controller.GetBasis( forward, right, up );
    Ogre::Quaternion inverse = Ogre::Quaternion::IDENTITY;
    Ogre::Vector3 offset = Ogre::Vector3::ZERO;
    if ( m_stage.IsInitialized() && GUCEF_NULL != m_stage.GetContentNode() )
    {
        inverse = m_stage.GetContentNode()->getOrientation().Inverse();
        offset = m_stage.GetContentNode()->getPosition();
    }
    m_eye = ToPoint( inverse * ( Ogre::Vector3( eye.x, eye.y, eye.z ) - offset ) );
    m_forward = ToVector( inverse * Ogre::Vector3( forward.x, forward.y, forward.z ) );
    m_right = ToVector( inverse * Ogre::Vector3( right.x, right.y, right.z ) );
    m_up = ToVector( inverse * Ogre::Vector3( up.x, up.y, up.z ) );
    m_tanHalfFieldOfView = tanf( 0.5f * controller.GetFieldOfView() * 3.14159265f / 180.0f );
    m_viewHeight = viewHeightInPixels;
    m_hasCamera = viewHeightInPixels > 0;
    // only what faces the camera depends on it: the outlines, the rings and the names
    if ( m_visible && IsAttached() )
        Rebuild();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::Refresh( void )
{GUCEF_TRACE;

    if ( !IsAttached() )
        return;
    ReadPose();
    Rebuild();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::RefreshBind( void )
{GUCEF_TRACE;

    if ( !IsAttached() )
        return;
    const TJointVector before = m_joints;
    ReadJoints();
    for ( size_t i=0; i<m_joints.size() && i<before.size(); ++i )
    {
        m_joints[ i ].treePath = before[ i ].treePath;
        m_joints[ i ].influencedVertices = before[ i ].influencedVertices;
        m_joints[ i ].dominatedVertices = before[ i ].dominatedVertices;
    }
    Rebuild();
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonOverlay::GetJointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_joints.size();
}

/*-------------------------------------------------------------------------*/

const CSkeletonOverlay::SJoint&
CSkeletonOverlay::GetJoint( UInt32 index ) const
{GUCEF_TRACE;

    return m_joints[ index ];
}

/*-------------------------------------------------------------------------*/

const CSkeletonOverlay::TJointVector&
CSkeletonOverlay::GetJoints( void ) const
{GUCEF_TRACE;

    return m_joints;
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonOverlay::FindJoint( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_joints.size(); ++i )
        if ( m_joints[ i ].name == name )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonOverlay::FindJointByTreePath( const CORE::CString& path ) const
{GUCEF_TRACE;

    // the file of a joint is in the folder of that joint
    CORE::CString folder = path;
    if ( "joint" == CSceneTreeFileSystemAccess::GetObjectKind( path ) )
        folder = CSceneTreeFileSystemAccess::ParentOf( path );
    for ( size_t i=0; i<m_joints.size(); ++i )
        if ( m_joints[ i ].treePath == folder )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::ReadJoints( void )
{GUCEF_TRACE;

    Ogre::SkeletonInstance* skeleton = m_entity->getSkeleton();
    const UInt32 count = (UInt32) skeleton->getNumBones();
    m_joints.assign( count, SJoint() );
    for ( UInt32 i=0; i<count; ++i )
    {
        Ogre::Bone* bone = skeleton->getBone( (unsigned short) i );
        SJoint& joint = m_joints[ i ];
        joint.name = bone->getName();
        joint.handle = bone->getHandle();
        const Ogre::Node* parent = bone->getParent();
        joint.parent = GUCEF_NULL != parent ? (Int32) static_cast< const Ogre::Bone* >( parent )->getHandle() : -1;
        joint.bindTranslation = bone->getInitialPosition();
        joint.bindRotation = bone->getInitialOrientation();
        joint.bindScale = bone->getInitialScale();
    }

    // the bind pose in the space of the mesh: the initial transforms of the bones from the roots down (a parent can have a higher handle)
    GUCEF::vector< Ogre::Vector3 > positions( count, Ogre::Vector3::ZERO );
    GUCEF::vector< Ogre::Quaternion > rotations( count, Ogre::Quaternion::IDENTITY );
    GUCEF::vector< Ogre::Vector3 > scales( count, Ogre::Vector3::UNIT_SCALE );
    GUCEF::vector< bool > done( count, false );
    UInt32 remaining = count;
    while ( remaining > 0 )
    {
        UInt32 progress = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( done[ i ] )
                continue;
            const SJoint& joint = m_joints[ i ];
            if ( joint.parent >= 0 && (UInt32) joint.parent < count && !done[ (size_t) joint.parent ] )
                continue;
            if ( joint.parent < 0 || (UInt32) joint.parent >= count )
            {
                positions[ i ] = joint.bindTranslation;
                rotations[ i ] = joint.bindRotation;
                scales[ i ] = joint.bindScale;
            }
            else
            {
                const size_t p = (size_t) joint.parent;
                positions[ i ] = positions[ p ] + rotations[ p ] * ( scales[ p ] * joint.bindTranslation );
                rotations[ i ] = rotations[ p ] * joint.bindRotation;
                scales[ i ] = scales[ p ] * joint.bindScale;
            }
            done[ i ] = true;
            ++progress;
        }
        if ( 0 == progress )
            break;
        remaining -= progress;
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        m_joints[ i ].bindPosition = ToPoint( positions[ i ] );
        if ( m_joints[ i ].parent >= 0 && (UInt32) m_joints[ i ].parent < count )
            ++m_joints[ (size_t) m_joints[ i ].parent ].childCount;
    }
    ReadPose();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::ReadPose( void )
{GUCEF_TRACE;

    // the skeleton as the animation has it now. Another entity may stand in for this one and share its skeleton (the
    // display of the skin weights): the mark moved bones are skinned by stays, or that entity keeps the old shape
    Ogre::SkeletonInstance* skeleton = m_entity->getSkeleton();
    const bool moved = skeleton->getManualBonesDirty();
    m_entity->_updateAnimation();
    for ( size_t i=0; i<m_joints.size() && i<(size_t) skeleton->getNumBones(); ++i )
        m_joints[ i ].position = ToPoint( skeleton->getBone( (unsigned short) i )->_getDerivedPosition() );
    if ( moved )
        skeleton->_notifyManualBonesDirty();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::CountInfluences( void )
{GUCEF_TRACE;

    m_hasWeights = false;
    const Ogre::MeshPtr& mesh = m_entity->getMesh();
    if ( !mesh )
        return;
    for ( Int32 s=-1; s<(Int32) mesh->getNumSubMeshes(); ++s )
    {
        // -1: the assignments of the shared vertices of the mesh
        const Ogre::Mesh::VertexBoneAssignmentList& assignments = s < 0 ? mesh->getBoneAssignments() : mesh->getSubMesh( (unsigned short) s )->getBoneAssignments();
        for ( Ogre::Mesh::VertexBoneAssignmentList::const_iterator i = assignments.begin(); i != assignments.end(); ++i )
        {
            const Ogre::VertexBoneAssignment& assignment = (*i).second;
            if ( (size_t) assignment.boneIndex >= m_joints.size() || assignment.weight <= 0.0f )
                continue;
            m_hasWeights = true;
            ++m_joints[ assignment.boneIndex ].influencedVertices;
            if ( assignment.weight > 0.5f )
                ++m_joints[ assignment.boneIndex ].dominatedVertices;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::BuildTree( void )
{GUCEF_TRACE;

    // depth first from the roots: a parent comes before its children
    CSceneTreeFileSystemAccess::TNodeVector nodes;
    GUCEF::vector< UInt32 > stack;
    for ( size_t i=m_joints.size(); i>0; --i )
        if ( m_joints[ i-1 ].parent < 0 )
            stack.push_back( (UInt32) ( i-1 ) );
    while ( !stack.empty() )
    {
        const UInt32 index = stack.back();
        stack.pop_back();
        SJoint& joint = m_joints[ index ];
        const CORE::CString parentPath = joint.parent >= 0 ? m_joints[ (size_t) joint.parent ].treePath : CORE::CString( "/" );
        joint.treePath = CSceneTreeFileSystemAccess::JoinPath( parentPath, TreeName( joint.name ) );
        CSceneTreeFileSystemAccess::SNode node;
        node.path = joint.treePath;
        CSceneTreeFileSystemAccess::SObject object;
        object.name = TreeName( joint.name );
        object.kind = "joint";
        node.objects.push_back( object );
        nodes.push_back( node );
        for ( size_t c=m_joints.size(); c>0; --c )
            if ( m_joints[ c-1 ].parent == (Int32) index )
                stack.push_back( (UInt32) ( c-1 ) );
    }
    m_tree->SetTree( nodes );
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::IsSelected( UInt32 index ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_selection && index < m_joints.size() && m_selection->IsSelected( m_joints[ index ].name );
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonOverlay::GetJointColour( UInt32 index ) const
{GUCEF_TRACE;

    if ( IsSelected( index ) )
        return SelectedColour;
    if ( (Int32) index == m_hovered )
        return HoveredColour;
    if ( m_hasWeights && 0 == m_joints[ index ].influencedVertices )
        return DeadColour;
    return JointColour;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::AddBone( const TPoint& head, const TPoint& tail, Float32 width, UInt32 colour, UInt8 flags )
{GUCEF_TRACE;

    const Ogre::Vector3 from = ToOgre( head );
    const Ogre::Vector3 to = ToOgre( tail );
    const Ogre::Vector3 along = to - from;
    const Float32 length = along.length();
    if ( length < 1e-6f )
        return;
    const Ogre::Vector3 direction = along / length;
    const Ogre::Vector3 side = direction.crossProduct( fabsf( direction.y ) < 0.9f ? Ogre::Vector3::UNIT_Y : Ogre::Vector3::UNIT_X ).normalisedCopy();
    const Ogre::Vector3 other = direction.crossProduct( side );
    const Ogre::Vector3 waist = from + direction * ( 0.1f * length );
    Ogre::Vector3 ring[ 4 ];
    ring[ 0 ] = waist + side * width;
    ring[ 1 ] = waist + other * width;
    ring[ 2 ] = waist - side * width;
    ring[ 3 ] = waist - other * width;
    for ( UInt32 k=0; k<4; ++k )
    {
        const Ogre::Vector3& a = ring[ k ];
        const Ogre::Vector3& b = ring[ ( k+1 ) % 4 ];
        const Ogre::Vector3 ends[ 2 ] = { from, to };
        for ( UInt32 e=0; e<2; ++e )
        {
            // the faces are shaded by a fixed light, with the normal that points away from the axis
            Ogre::Vector3 normal = ( a - ends[ e ] ).crossProduct( b - ends[ e ] ).normalisedCopy();
            if ( normal.dotProduct( ( a + b ) * 0.5f - waist ) < 0.0f )
                normal = -normal;
            const Float32 light = normal.dotProduct( ShadeLight );
            const UInt32 shaded = Shade( colour, 0.55f + 0.45f * ( light > 0.0f ? light : 0.0f ) );
            m_list.AddTriangle( ToPoint( ends[ e ] ), ToPoint( a ), ToPoint( b ), shaded, LAYER_BONES, flags );
        }
        // the edges keep the shape readable where the faces have nearly the same shade
        const UInt32 edge = Shade( colour, 0.45f );
        m_list.AddSegment( ToPoint( from ), ToPoint( a ), edge, LAYER_BONES, flags );
        m_list.AddSegment( ToPoint( a ), ToPoint( to ), edge, LAYER_BONES, flags );
        m_list.AddSegment( ToPoint( a ), ToPoint( b ), edge, LAYER_BONES, flags );
    }
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::Rebuild( void )
{GUCEF_TRACE;

    m_list.Clear();
    if ( !m_visible || !IsAttached() || m_joints.empty() || !m_stage.IsInitialized() )
    {
        if ( m_renderer.IsInitialized() )
        {
            m_renderer.Clear();
            m_stage.MarkDirty();
        }
        return;
    }
    if ( !m_renderer.IsInitialized() )
    {
        if ( !m_renderer.Initialize( m_stage.GetSceneManager(), m_stage.GetContentNode() ) )
            return;
        // the selection and the names are seen whole through the model
        m_renderer.SetLayerXRayAlpha( LAYER_HIGHLIGHT, 1.0f );
        m_renderer.SetLayerXRayAlpha( LAYER_LABELS, 1.0f );
    }

    const UInt8 bodyFlags = m_xray ? (UInt8) TList::DRAWFLAG_XRAY : (UInt8) TList::DRAWFLAG_NONE;
    const Float32 radius = GetJointRadius();
    const TVector facing = m_hasCamera ? m_forward : TVector( 0.0f, 0.0f, 1.0f );

    // a bone from every joint to each of its children, in the colour of the joint it starts at; a stub at a leaf
    for ( UInt32 i=0; i<(UInt32) m_joints.size(); ++i )
    {
        const SJoint& joint = m_joints[ i ];
        if ( joint.parent < 0 )
            continue;
        const SJoint& parent = m_joints[ (size_t) joint.parent ];
        const Float32 length = ( ToOgre( joint.position ) - ToOgre( parent.position ) ).length();
        const UInt32 parentColour = GetJointColour( (UInt32) joint.parent );
        const UInt32 boneColour = JointColour == parentColour ? BoneColour : parentColour;
        AddBone( parent.position, joint.position, std::min( 0.1f * length, radius ), boneColour, bodyFlags );
        if ( 0 == joint.childCount && length > 1e-6f )
        {
            const Ogre::Vector3 direction = ( ToOgre( joint.position ) - ToOgre( parent.position ) ) / length;
            const UInt32 jointColour = GetJointColour( i );
            AddBone( joint.position, ToPoint( ToOgre( joint.position ) + direction * ( 2.5f * radius ) ), 0.5f * radius,
                     JointColour == jointColour ? BoneColour : jointColour, bodyFlags );
        }
    }

    // the joints, with an outline that faces the camera
    for ( UInt32 i=0; i<(UInt32) m_joints.size(); ++i )
    {
        m_list.AddSphere( m_joints[ i ].position, radius, GetJointColour( i ), LAYER_JOINTS, (UInt8) ( bodyFlags | TList::DRAWFLAG_SOLID ) );
        m_list.AddCircle( m_joints[ i ].position, facing, radius * 1.02f, 16, OutlineColour, LAYER_JOINTS, bodyFlags );
    }

    // the selected joints and the one under the pointer stand out, also behind the model
    for ( UInt32 i=0; i<(UInt32) m_joints.size(); ++i )
    {
        const bool selected = IsSelected( i );
        if ( !selected && (Int32) i != m_hovered )
            continue;
        const UInt32 colour = selected ? SelectedColour : HoveredColour;
        const UInt8 flags = (UInt8) TList::DRAWFLAG_XRAY;
        m_list.AddSphere( m_joints[ i ].position, radius * 1.1f, colour, LAYER_HIGHLIGHT, (UInt8) ( flags | TList::DRAWFLAG_SOLID ) );
        for ( UInt32 r=0; r<3; ++r )
            m_list.AddCircle( m_joints[ i ].position, facing, radius * ( 1.8f + 0.12f * (Float32) r ), 32, colour, LAYER_HIGHLIGHT, flags );
    }

    AddLabels( (UInt8) TList::DRAWFLAG_XRAY );

    m_renderer.SetVisible( true );
    m_renderer.Render( m_list );
    // drawn in the views of the stage, not in the pictures of the capture and the photobooth (as the other overlays)
    for ( UInt32 layer=LAYER_BONES; layer<=LAYER_LABELS; ++layer )
    {
        Ogre::MovableObject* object = m_renderer.GetLayerObject( (UInt8) layer );
        if ( GUCEF_NULL != object )
            object->setVisibilityFlags( CWorkbenchStage::VISIBILITY_OVERLAY );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::AddLabels( UInt8 flags )
{GUCEF_TRACE;

    m_labelBoxes.clear();
    if ( NAMES_NONE == m_namesMode || !m_hasCamera || 0 == m_viewHeight )
        return;
    UInt32 placed = 0;
    // the selection first (the primary joint last selected is the first), then the one under the pointer, then the rest
    if ( GUCEF_NULL != m_selection )
    {
        const CORE::CString::StringVector& selected = m_selection->GetSelected();
        for ( size_t s=selected.size(); s>0 && placed<MaxLabels; --s )
        {
            const Int32 index = FindJoint( selected[ s-1 ] );
            if ( index >= 0 && AddLabel( (UInt32) index, true, false ) )
                ++placed;
        }
    }
    if ( m_hovered >= 0 && !IsSelected( (UInt32) m_hovered ) && placed < MaxLabels && AddLabel( (UInt32) m_hovered, false, false ) )
        ++placed;
    if ( NAMES_ALL != m_namesMode )
        return;
    for ( UInt32 i=0; i<(UInt32) m_joints.size() && placed<MaxLabels; ++i )
    {
        if ( IsSelected( i ) || (Int32) i == m_hovered )
            continue;
        if ( AddLabel( i, false, true ) )
            ++placed;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::AddLabel( UInt32 index, bool emphasised, bool declutter )
{GUCEF_TRACE;

    const Ogre::Vector3 position = ToOgre( m_joints[ index ].position );
    const Ogre::Vector3 eye = ToOgre( m_eye );
    const Ogre::Vector3 forward = ToOgre( m_forward );
    const Ogre::Vector3 right = ToOgre( m_right );
    const Ogre::Vector3 up = ToOgre( m_up );
    const Ogre::Vector3 toJoint = position - eye;
    const Float32 depth = toJoint.dotProduct( forward );
    if ( depth <= 1e-4f || m_tanHalfFieldOfView <= 0.0f )
        return false;

    // the sizes in pixels of the view, so that a name reads the same near and far
    const Float32 pixelsPerUnit = (Float32) m_viewHeight / ( 2.0f * depth * m_tanHalfFieldOfView );
    const Float32 letterPixels = (Float32) ( emphasised ? LabelPixelHeight + 2 : LabelPixelHeight );
    const CORE::CString& text = m_joints[ index ].name;
    const UInt32 letters = text.Length();
    if ( 0 == letters )
        return false;
    const Float32 textPixels = letterPixels * ( 6.0f * (Float32) letters - 1.0f ) / 7.0f;
    const Float32 gapPixels = GetJointRadius() * pixelsPerUnit + 6.0f;
    const Float32 screenX = toJoint.dotProduct( right ) * pixelsPerUnit;
    const Float32 screenY = -toJoint.dotProduct( up ) * pixelsPerUnit;

    SLabelBox box;
    box.left = screenX + gapPixels - LabelPadPixels;
    box.right = screenX + gapPixels + textPixels + LabelPadPixels;
    box.top = screenY - 0.5f * letterPixels - LabelPadPixels;
    box.bottom = screenY + 0.5f * letterPixels + LabelPadPixels;
    if ( declutter )
    {
        for ( size_t i=0; i<m_labelBoxes.size(); ++i )
        {
            const SLabelBox& other = m_labelBoxes[ i ];
            if ( box.left < other.right && other.left < box.right && box.top < other.bottom && other.top < box.bottom )
                return false;
        }
    }
    m_labelBoxes.push_back( box );

    // the plate, then the letters on it, upright in the plane that faces the camera
    const Float32 unit = 1.0f / pixelsPerUnit;
    const Ogre::Vector3 origin = position + right * ( gapPixels * unit ) - up * ( 0.5f * letterPixels * unit );
    const Float32 pad = LabelPadPixels * unit;
    const Ogre::Vector3 corner0 = origin - right * pad - up * pad;
    const Ogre::Vector3 corner1 = origin + right * ( textPixels * unit + pad ) - up * pad;
    const Ogre::Vector3 corner2 = origin + right * ( textPixels * unit + pad ) + up * ( letterPixels * unit + pad );
    const Ogre::Vector3 corner3 = origin - right * pad + up * ( letterPixels * unit + pad );
    const UInt8 flags = (UInt8) TList::DRAWFLAG_XRAY;
    m_list.AddTriangle( ToPoint( corner0 ), ToPoint( corner1 ), ToPoint( corner2 ), LabelPlateColour, LAYER_LABELS, flags );
    m_list.AddTriangle( ToPoint( corner0 ), ToPoint( corner2 ), ToPoint( corner3 ), LabelPlateColour, LAYER_LABELS, flags );
    if ( emphasised )
    {
        // the name of a selected joint is underlined in the colour of the selection
        m_list.AddSegment( ToPoint( corner0 ), ToPoint( corner1 ), SelectedColour, LAYER_LABELS, flags );
        m_list.AddSegment( ToPoint( corner0 + up * ( 0.5f * pad ) ), ToPoint( corner1 + up * ( 0.5f * pad ) ), SelectedColour, LAYER_LABELS, flags );
    }

    m_textLines.clear();
    const Float32 red = emphasised ? 1.0f : 0.93f;
    const Float32 green = emphasised ? 0.82f : 0.95f;
    const Float32 blue = emphasised ? 0.55f : 1.0f;
    CShowcaseView::AddUprightTextLines( m_textLines, text, 0.0f, 0.0f, 0.0f, letterPixels * unit, red, green, blue );
    const UInt32 colour = TList::MakeColour( (UInt8) ( red * 255.0f ), (UInt8) ( green * 255.0f ), (UInt8) ( blue * 255.0f ), 255 );
    for ( size_t v=0; v+1<m_textLines.size(); v+=2 )
    {
        const CWorkbenchStage::SLineVertex& a = m_textLines[ v ];
        const CWorkbenchStage::SLineVertex& b = m_textLines[ v+1 ];
        m_list.AddSegment( ToPoint( origin + right * a.x + up * a.y ), ToPoint( origin + right * b.x + up * b.y ), colour, LAYER_LABELS, flags );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::ReadOccluders( void ) const
{GUCEF_TRACE;

    if ( m_occludersRead )
        return m_occluderBvh.IsBuilt();
    m_occludersRead = true;
    if ( !IsAttached() )
        return false;
    // the surface of the model in the bind pose, read once: what hides a joint when there is no x-ray
    const Ogre::MeshPtr& mesh = m_entity->getMesh();
    for ( UInt32 s=0; s<(UInt32) mesh->getNumSubMeshes(); ++s )
    {
        SSubMeshGeometry geometry;
        if ( !COgreMeshInspector::ReadSubMesh( mesh, s, geometry ) )
            continue;
        const UInt32 first = m_occluders.GetVertexCount();
        for ( UInt32 v=0; v<geometry.vertexCount; ++v )
            m_occluders.AddVertex( TPoint( geometry.positions[ (size_t) v*3 ], geometry.positions[ (size_t) v*3+1 ], geometry.positions[ (size_t) v*3+2 ] ) );
        for ( size_t t=0; t+2<geometry.indices.size(); t+=3 )
            m_occluders.AddTriangle( first + geometry.indices[ t ], first + geometry.indices[ t+1 ], first + geometry.indices[ t+2 ] );
    }
    return m_occluders.GetTriangleCount() > 0 && m_occluderBvh.Build( m_occluders );
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonOverlay::ToContentSpace( const TRay& worldRay, TRay& contentRay ) const
{GUCEF_TRACE;

    Ogre::Quaternion inverse = Ogre::Quaternion::IDENTITY;
    Ogre::Vector3 offset = Ogre::Vector3::ZERO;
    if ( m_stage.IsInitialized() && GUCEF_NULL != m_stage.GetContentNode() )
    {
        inverse = m_stage.GetContentNode()->getOrientation().Inverse();
        offset = m_stage.GetContentNode()->getPosition();
    }
    const Ogre::Vector3 origin = inverse * ( Ogre::Vector3( worldRay.origin.x, worldRay.origin.y, worldRay.origin.z ) - offset );
    const Ogre::Vector3 direction = inverse * Ogre::Vector3( worldRay.direction.GetX(), worldRay.direction.GetY(), worldRay.direction.GetZ() );
    MATH::CTDirectionVector3D< Float32 > unit;
    if ( !MATH::CTDirectionVector3D< Float32 >::TryCreate( ToVector( direction ), unit ) )
        return false;
    contentRay = TRay( ToPoint( origin ), unit );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonOverlay::PickJoint( const TRay& worldRay ) const
{GUCEF_TRACE;

    TRay ray;
    if ( !IsAttached() || m_joints.empty() || !ToContentSpace( worldRay, ray ) )
        return -1;
    const Float32 radius = GetJointRadius();
    const Float32 noLimit = MATH::CTNumericTraits< Float32 >::Max();
    Int32 bestJoint = -1;
    Float32 jointDistance = noLimit;
    Int32 bestBone = -1;
    Float32 boneDistance = noLimit;
    for ( UInt32 i=0; i<(UInt32) m_joints.size(); ++i )
    {
        GEOMETRY::SRayCastResult< Float32 > hit;
        if ( GEOMETRY::CTSphere< Float32 >( m_joints[ i ].position, radius ).RayCast( ray, noLimit, hit ) && hit.distance < jointDistance )
        {
            jointDistance = hit.distance;
            bestJoint = (Int32) i;
        }
        const Int32 parent = m_joints[ i ].parent;
        if ( parent < 0 )
            continue;
        const Float32 length = ( ToOgre( m_joints[ i ].position ) - ToOgre( m_joints[ (size_t) parent ].position ) ).length();
        const Float32 width = std::min( 0.1f * length, radius );
        if ( width <= 0.0f )
            continue;
        GEOMETRY::SRayCastResult< Float32 > boneHit;
        if ( GEOMETRY::CTCapsule< Float32 >( m_joints[ (size_t) parent ].position, m_joints[ i ].position, width ).RayCast( ray, noLimit, boneHit ) && boneHit.distance < boneDistance )
        {
            boneDistance = boneHit.distance;
            bestBone = parent;
        }
    }
    // a joint wins over a bone that is hit at about the same distance
    Int32 best = bestJoint;
    Float32 distance = jointDistance;
    if ( bestBone >= 0 && ( bestJoint < 0 || boneDistance + radius < jointDistance ) )
    {
        best = bestBone;
        distance = boneDistance;
    }
    if ( best < 0 )
        return -1;
    // without x-ray the model hides what is behind its surface
    if ( !m_xray && ReadOccluders() )
    {
        GEOMETRY::SRayCastResult< Float32 > surface;
        if ( m_occluderBvh.RayCast( ray, distance, surface ) && surface.distance < distance )
            return -1;
    }
    return best;
}

/*-------------------------------------------------------------------------*/

CORE::TFileSystemAccessPtr
CSkeletonOverlay::GetJointTree( void ) const
{GUCEF_TRACE;

    return m_treePtr;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::WriteJointInspectorData( UInt32 index, CORE::CDataNode& page ) const
{GUCEF_TRACE;

    if ( index >= m_joints.size() )
        return;
    const SJoint& joint = m_joints[ index ];
    page.SetAttribute( "Name", joint.name );
    page.SetAttribute( "Parent", joint.parent >= 0 ? m_joints[ (size_t) joint.parent ].name : CORE::CString( "none (a root)" ) );
    page.SetAttribute( "Role", "not mapped" );
    page.SetAttribute( "Children", CORE::UInt32ToString( joint.childCount ) );
    CORE::CString length = "none (a leaf)";
    for ( size_t c=0; c<m_joints.size(); ++c )
    {
        if ( m_joints[ c ].parent == (Int32) index )
        {
            length = Number( ( ToOgre( m_joints[ c ].bindPosition ) - ToOgre( joint.bindPosition ) ).length(), 3 );
            if ( joint.childCount > 1 )
                length += " (to " + m_joints[ c ].name + ")";
            break;
        }
    }
    page.SetAttribute( "LengthToChild", length );
    page.SetAttribute( "Influenced", m_hasWeights ? CORE::UInt32ToString( joint.influencedVertices ) + " (" + CORE::UInt32ToString( joint.dominatedVertices ) + " over 0.5)"
                                                  : CORE::CString( "the mesh has no bone weights" ) );
    page.SetAttribute( "Origin", "source" );

    Ogre::Vector3 posePosition = Ogre::Vector3::ZERO;
    Ogre::Quaternion poseRotation = Ogre::Quaternion::IDENTITY;
    Ogre::Vector3 poseScale = Ogre::Vector3::UNIT_SCALE;
    if ( IsAttached() && index < (UInt32) m_entity->getSkeleton()->getNumBones() )
    {
        const Ogre::Bone* bone = m_entity->getSkeleton()->getBone( (unsigned short) index );
        posePosition = bone->getPosition();
        poseRotation = bone->getOrientation();
        poseScale = bone->getScale();
    }
    CORE::CDataNode* pose = page.AddChild( "Pose" );
    pose->SetAttribute( "Position", VectorText( posePosition, 3 ) );
    pose->SetAttribute( "Rotation", RotationText( poseRotation ) );
    pose->SetAttribute( "Scale", VectorText( poseScale, 3 ) );
    CORE::CDataNode* bind = page.AddChild( "Bind" );
    bind->SetAttribute( "Position", VectorText( joint.bindTranslation, 3 ) );
    bind->SetAttribute( "Rotation", RotationText( joint.bindRotation ) );
    bind->SetAttribute( "Scale", VectorText( joint.bindScale, 3 ) );
    bind->SetAttribute( "ModelPosition", VectorText( ToOgre( joint.bindPosition ), 3 ) );
}

/*-------------------------------------------------------------------------*/

void
CSkeletonOverlay::GetJointInspectorDescriptors( const CORE::CString& pagePath, GUI::CPropertyInspectorForm::TDescriptorMap& descriptors )
{GUCEF_TRACE;

    const CORE::CString at = pagePath + "@";
    descriptors[ at + "Name" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The name of the bone" );
    descriptors[ at + "Parent" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The joint this one hangs on" );
    descriptors[ at + "Role" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The role of the joint in a mapped rig profile (spine, tail, arm ...)" );
    descriptors[ at + "Children" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The joints that hang on this one" );
    descriptors[ at + "LengthToChild" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithUnit( "m" ).WithLabel( "Length to child" ).WithTooltip( "The distance to the first child in the bind pose" );
    descriptors[ at + "Influenced" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithLabel( "Influenced vertices" ).WithTooltip( "The vertices the joint moves, and those it moves the most (a weight over 0.5)" );
    descriptors[ at + "Origin" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "Whether the joint is of the source, added or edited" );
    const CORE::CString pose = pagePath + "/Pose@";
    descriptors[ pose + "Position" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithUnit( "m" ).WithTooltip( "Relative to the parent, as the clip or pose has it now" );
    descriptors[ pose + "Rotation" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithUnit( "deg" ).WithTooltip( "Relative to the parent, around X, Y and Z, as the clip or pose has it now" );
    descriptors[ pose + "Scale" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly();
    const CORE::CString bind = pagePath + "/Bind@";
    descriptors[ bind + "Position" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithUnit( "m" ).WithTooltip( "Relative to the parent, in the pose the mesh is bound in" );
    descriptors[ bind + "Rotation" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithUnit( "deg" ).WithTooltip( "Relative to the parent, around X, Y and Z, in the pose the mesh is bound in" );
    descriptors[ bind + "Scale" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly();
    descriptors[ bind + "ModelPosition" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithUnit( "m" ).WithLabel( "Model position" ).WithTooltip( "Where the joint is in the model, in the bind pose" );
}

/*-------------------------------------------------------------------------*/

const GEOMETRY::CDebugDrawList&
CSkeletonOverlay::GetDrawList( void ) const
{GUCEF_TRACE;

    return m_list;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::COgreDebugDrawRenderer&
CSkeletonOverlay::GetRenderer( void )
{GUCEF_TRACE;

    return m_renderer;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonOverlay::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CSkeletonOverlay";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
