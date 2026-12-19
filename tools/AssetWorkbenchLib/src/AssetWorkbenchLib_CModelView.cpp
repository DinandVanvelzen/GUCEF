/*
 *  AssetWorkbenchLib: the model view: an Ogre mesh in a stage with display modes, bounds, bones, animation, LOD and sub mesh controls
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
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#define ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#include "AssetWorkbenchLib_CMeshInspector.h"
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#include "AssetWorkbenchLib_CSceneView.h"
#define ASSETWORKBENCHLIB_CSCENEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#include "AssetWorkbenchLib_CModelView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxVectorLines = 60000;

/** The names of the rig features in the inspector, by CModelRigFeatures::EFeature */
const char* const RigFeatureIds[ CModelRigFeatures::FEATURE_COUNT ] = { "Cloth", "Hair", "RigLogic" };

CORE::CString
Number( Float64 value, Int32 decimals )
{
    return GUI::CPropertyRowDescriptor::NumberToText( value, decimals );
}

/**
 *  A nice size for the cells of the grid: 1, 2 or 5 times a power of ten, near an eighth of the width of the model. The grid then
 *  reaches about as far as the model is wide: all of it is in front of the camera of the framed view, where the lines do not
 *  have to be cut by the near plane (software rasterizers of Vulkan draw those with artifacts)
 */
Float32
NiceGridUnit( Float32 size )
{
    if ( size <= 0.0f )
        return 1.0f;
    const Float32 target = size / 8.0f;
    const Float32 magnitude = powf( 10.0f, floorf( log10f( target ) ) );
    const Float32 normalized = target / magnitude;
    const Float32 nice = normalized < 1.5f ? 1.0f : ( normalized < 3.5f ? 2.0f : ( normalized < 7.5f ? 5.0f : 10.0f ) );
    return nice * magnitude;
}

void
DrawLine( UInt8* pixels, UInt32 size, Float32 x0, Float32 y0, Float32 x1, Float32 y1, UInt8 r, UInt8 g, UInt8 b )
{
    // a line in steps of half a pixel: the layout is a picture to look at, not a rasterizer to be exact
    const Float32 dx = x1 - x0;
    const Float32 dy = y1 - y0;
    const Float32 length = sqrtf( dx*dx + dy*dy );
    const UInt32 steps = (UInt32) ( length * 2.0f ) + 1;
    for ( UInt32 i=0; i<=steps; ++i )
    {
        const Float32 t = (Float32) i / (Float32) steps;
        const Int32 x = (Int32) ( x0 + dx * t + 0.5f );
        const Int32 y = (Int32) ( y0 + dy * t + 0.5f );
        if ( x < 0 || y < 0 || x >= (Int32) size || y >= (Int32) size )
            continue;
        UInt8* pixel = pixels + ( (size_t) y * size + (size_t) x ) * 4;
        pixel[ 0 ] = r;
        pixel[ 1 ] = g;
        pixel[ 2 ] = b;
        pixel[ 3 ] = 255;
    }
}

bool
IsFinite( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box )
{
    const Float32 values[ 6 ] = { box.min.x, box.min.y, box.min.z, box.max.x, box.max.y, box.max.z };
    for ( UInt32 i=0; i<6; ++i )
        if ( !( values[ i ] == values[ i ] ) || values[ i ] > 3.0e38f || values[ i ] < -3.0e38f )
            return false;
    return true;
}

/** A box that has an extent: not empty and with coordinates that are numbers */
bool
IsUsable( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box )
{
    return !box.IsEmpty() && IsFinite( box );
}

MATH::CTVector3D< Float32 >
Middle( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box )
{
    return MATH::CTVector3D< Float32 >( ( box.max.x + box.min.x ) * 0.5f, ( box.max.y + box.min.y ) * 0.5f, ( box.max.z + box.min.z ) * 0.5f );
}

MATH::CTVector3D< Float32 >
Corner( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box, UInt32 index )
{
    return MATH::CTVector3D< Float32 >( 0 != ( index & 1 ) ? box.max.x : box.min.x, 0 != ( index & 2 ) ? box.max.y : box.min.y, 0 != ( index & 4 ) ? box.max.z : box.min.z );
}

/** The box that holds the corners of a box after a rotation and a move */
GEOMETRY::CTAxisAlignedBox3D< Float32 >
Placed( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box, const MATH::CTQuaternion< Float32 >& rotation, const MATH::CTVector3D< Float32 >& offset )
{
    GEOMETRY::CTAxisAlignedBox3D< Float32 > placed;
    for ( UInt32 c=0; c<8; ++c )
    {
        const MATH::CTVector3D< Float32 > corner = rotation.Rotate( Corner( box, c ) ) + offset;
        placed = placed.ExpandedToInclude( MATH::CTPoint3D< Float32 >( corner.x, corner.y, corner.z ) );
    }
    return placed;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CModelView::CModelView( CIWorkbenchStage& stage )
    : m_stage( stage )
    , m_model( stage.CreateModel() )
    , m_loadSerial( 0 )
    , m_meshName()
    , m_groupName()
    , m_statistics()
    , m_displayMode( DISPLAYMODE_SHADED )
    , m_boundsVisible( false )
    , m_skeletonVisible( false )
    , m_skeleton( stage )
    , m_rigSelection( GUCEF_NULL )
    , m_heatBones()
    , m_forcedLod( -1 )
    , m_cameraDistance( 0.0f )
    , m_selectedClip( -1 )
    , m_clips()
    , m_animator()
    , m_rigFeatures( stage )
    , m_rigControl()
    , m_rigPose()
    , m_rigNames()
    , m_rigValues()
    , m_clipTimeInMs( 0 )
    , m_morphClips( false )
    , m_morphDriven( false )
    , m_morphNames()
    , m_morphValues()
    , m_subMeshVisible()
    , m_meshIsManual( false )
    , m_upAxis( UPAXIS_AUTOMATIC )
    , m_placement( PLACEMENT_AUTOMATIC )
    , m_presentationOrientation()
    , m_presentationOffset()
    , m_geometryBounds()
    , m_framingBounds()
    , m_reach( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelView::~CModelView()
{GUCEF_TRACE;

    m_model->HoldOnUnload();
    m_model->ReleaseHeld();
    Unload();
    m_model->ReleaseHeld();
    m_stage.DestroyObject( m_model );
    m_model = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::LoadMesh( const CORE::CString& groupName, const CORE::CString& meshName )
{GUCEF_TRACE;

    return LoadMesh( groupName, meshName, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CModelView::LoadMesh( const CORE::CString& groupName, const CORE::CString& meshName, CIStagePreparedModel* prepared )
{GUCEF_TRACE;

    Unload();
    if ( !m_stage.IsInitialized() )
        return false;

    CORE::CString problem;
    if ( !m_model->Load( groupName, meshName, prepared, problem ) )
    {
        Unload();
        return false;
    }
    OnModelLoaded( groupName, meshName );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& meshName, CORE::CString& problem )
{GUCEF_TRACE;

    Unload();
    if ( !m_stage.IsInitialized() )
    {
        problem = "the stage is not initialized";
        return false;
    }
    // the names of what is built are unique in the process: more than one view can show a built model
    static UInt32 serial = 0;
    CORE::CDataNode options;
    options.SetName( "options" );
    options.SetAttribute( "name", "modelview" + CORE::UInt32ToString( ++serial ) );
    if ( !m_model->LoadBuilt( scene, options, problem ) )
    {
        Unload();
        return false;
    }
    OnModelLoaded( CORE::CString::Empty, meshName );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelView::OnModelLoaded( const CORE::CString& groupName, const CORE::CString& meshName )
{GUCEF_TRACE;

    m_meshName = meshName;
    ++m_loadSerial;
    m_groupName = groupName;
    m_model->GetStatistics( m_statistics );
    m_subMeshVisible.assign( m_model->GetSubMeshCount(), true );
    ReadGeometry();
    ApplyPresentation();
    CollectClips();
    if ( m_model->HasSkeleton() )
    {
        const MATH::CTVector3D< Float32 > halfSize = IsUsable( m_geometryBounds ) ? MATH::CTVector3D< Float32 >( ( m_geometryBounds.max.x - m_geometryBounds.min.x ) * 0.5f,
                                                                                                                   ( m_geometryBounds.max.y - m_geometryBounds.min.y ) * 0.5f,
                                                                                                                   ( m_geometryBounds.max.z - m_geometryBounds.min.z ) * 0.5f )
                                                                                : MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f );
        m_skeleton.Attach( *m_model, halfSize.GetLength() );
        m_skeleton.SetVisible( m_skeletonVisible );
    }
    m_forcedLod = -1;
    m_selectedClip = -1;
    m_displayMode = DISPLAYMODE_SHADED;
    // a model built in memory has no resource group and no documents beside it
    if ( !m_groupName.IsNULLOrEmpty() )
    {
        m_rigFeatures.Attach( *m_model, m_meshName );
        UpdateRigFeatures( 0.0f, true );
    }
    m_stage.MarkDirty();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: Loaded " << meshName << ": " << m_statistics.vertexCount << " vertices, " << m_statistics.triangleCount
        << " triangles, " << m_statistics.subMeshCount << " sub meshes, " << m_statistics.boneCount << " bones, " << m_statistics.materialCount << " materials, "
        << m_statistics.textureCount << " textures" );
}

/*-------------------------------------------------------------------------*/

void
CModelView::ReadGeometry( void )
{GUCEF_TRACE;

    // the bounds of the vertices, without the padding the engine adds to those of the mesh: placement and sizes are exact
    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > > partBounds;
    CORE::CString::StringVector partNames;
    m_geometryBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    m_model->GetGeometryBounds( m_geometryBounds, &partBounds, &partNames );

    // a model with a sky dome or a cloud ring is framed on what is not those; they stay in the picture (the far plane reaches them)
    UInt32 left = 0;
    m_framingBounds = m_geometryBounds;
    m_reach = 0.0f;
    if ( partBounds.size() > 1 && CSceneView::GetFramingBox( partBounds, partNames, 20.0f, m_framingBounds, left ) && left > 0 )
    {
        const MATH::CTVector3D< Float32 > middle = Middle( m_framingBounds );
        for ( UInt32 c=0; c<8; ++c )
        {
            const MATH::CTVector3D< Float32 > corner = Corner( m_geometryBounds, c ) - middle;
            m_reach = std::max( m_reach, corner.GetLength() );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: " << left << " of " << (UInt32) partBounds.size() << " parts (a sky or giant background) are left out of the frame of " << m_meshName );
    }
    else
        m_framingBounds = m_geometryBounds;
}

/*-------------------------------------------------------------------------*/

void
CModelView::HoldOnUnload( void )
{GUCEF_TRACE;

    m_model->HoldOnUnload();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::HasHeld( void ) const
{GUCEF_TRACE;

    return m_model->HasHeld();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ReleaseHeld( void )
{GUCEF_TRACE;

    m_model->ReleaseHeld();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ClearLines( void )
{GUCEF_TRACE;

    m_stage.ClearLineSets();
}

/*-------------------------------------------------------------------------*/

void
CModelView::Unload( void )
{GUCEF_TRACE;

    m_rigFeatures.Detach();
    m_rigControl.Clear();
    m_clipTimeInMs = 0;
    if ( m_model->IsEngineUp() && m_stage.IsInitialized() )
    {
        ClearLines();
        m_model->DetachWeightDisplay();
        m_skeleton.Detach();
        m_animator.Detach();
        m_model->GetMorphWeights().Detach();
    }
    m_model->Unload();
    m_meshName.Clear();
    m_statistics = SMeshStatistics();
    m_clips.clear();
    m_morphClips = false;
    m_morphDriven = false;
    m_subMeshVisible.clear();
    m_selectedClip = -1;
    m_forcedLod = -1;
    m_presentationOrientation = MATH::CTQuaternion< Float32 >();
    m_presentationOffset = MATH::CTVector3D< Float32 >();
    m_geometryBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    m_framingBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    m_reach = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsLoaded( void ) const
{GUCEF_TRACE;

    return m_model->IsLoaded();
}

/*-------------------------------------------------------------------------*/

CIStageModel&
CModelView::GetStageModel( void )
{GUCEF_TRACE;

    return *m_model;
}

/*-------------------------------------------------------------------------*/

const CIStageModel&
CModelView::GetStageModel( void ) const
{GUCEF_TRACE;

    return *m_model;
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetLoadSerial( void ) const
{GUCEF_TRACE;

    return m_loadSerial;
}

/*-------------------------------------------------------------------------*/

const SMeshStatistics&
CModelView::GetStatistics( void ) const
{GUCEF_TRACE;

    return m_statistics;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CModelView::GetMeshName( void ) const
{GUCEF_TRACE;

    return m_meshName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CModelView::GetGroupName( void ) const
{GUCEF_TRACE;

    return m_groupName;
}

/*-------------------------------------------------------------------------*/

void
CModelView::GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const
{GUCEF_TRACE;

    center = COrbitController::SVector3();
    radius = 1.0f;
    if ( !m_model->IsLoaded() )
        return;
    const GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds = m_framingBounds.IsEmpty() ? m_geometryBounds : m_framingBounds;
    if ( !IsUsable( bounds ) )
        return;
    const MATH::CTVector3D< Float32 > middle = m_presentationOrientation.Rotate( Middle( bounds ) ) + m_presentationOffset;
    center = COrbitController::SVector3( middle.x, middle.y, middle.z );
    const Float32 sx = bounds.max.x - bounds.min.x, sy = bounds.max.y - bounds.min.y, sz = bounds.max.z - bounds.min.z;
    radius = 0.5f * MATH::CTVector3D< Float32 >( sx, sy, sz ).GetLength();
    if ( radius < 1e-6f )
        radius = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CModelView::FrameInController( COrbitController& controller )
{GUCEF_TRACE;

    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    GetBoundingSphere( center, radius );
    const GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds = m_framingBounds.IsEmpty() ? m_geometryBounds : m_framingBounds;
    if ( m_model->IsLoaded() && IsUsable( bounds ) )
    {
        // the box of the geometry as it stands (rotated and moved by its placement): a long or flat model fills the view, which a sphere does not allow
        const GEOMETRY::CTAxisAlignedBox3D< Float32 > placed = Placed( bounds, m_presentationOrientation, m_presentationOffset );
        controller.SetBoundsBox( COrbitController::SVector3( placed.min.x, placed.min.y, placed.min.z ),
                                 COrbitController::SVector3( placed.max.x, placed.max.y, placed.max.z ) );
    }
    else
        controller.SetBounds( center, radius );
    controller.SetMinimumFarClip( 1.5f * m_reach );
    m_stage.SetGridUnit( NiceGridUnit( 2.0f * radius ) );
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetDisplayMode( EDisplayMode mode )
{GUCEF_TRACE;

    if ( (Int32) mode < 0 || (Int32) mode >= (Int32) DISPLAYMODE_COUNT )
        return;
    EStageDisplayMode stageMode = STAGEDISPLAYMODE_SHADED;
    switch ( mode )
    {
        case DISPLAYMODE_WIREFRAME:         stageMode = STAGEDISPLAYMODE_WIREFRAME; break;
        case DISPLAYMODE_UV_CHECKER:        stageMode = STAGEDISPLAYMODE_UV_CHECKER; break;
        case DISPLAYMODE_VERTEX_COLOURS:    stageMode = STAGEDISPLAYMODE_VERTEX_COLOURS; break;
        case DISPLAYMODE_BONE_WEIGHTS:
        case DISPLAYMODE_DOMINANT_BONE:     stageMode = STAGEDISPLAYMODE_WEIGHT_COLOURS; break;
        default:                            stageMode = STAGEDISPLAYMODE_SHADED; break;
    }
    const bool weights = IsWeightDisplayMode( mode );
    if ( weights )
        m_model->SetDominantBoneColours( DISPLAYMODE_DOMINANT_BONE == mode );
    CORE::CString problem;
    if ( !m_model->SetDisplayMode( stageMode, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The display mode " << GetDisplayModeName( mode ) << " is not possible: " << problem );
        return;
    }
    m_displayMode = mode;
    if ( weights )
        UpdateWeightDisplay();
    RebuildVectorLines();
    // the other modes show what the mesh itself holds
    m_rigFeatures.SetShown( STAGEDISPLAYMODE_SHADED == stageMode || STAGEDISPLAYMODE_WIREFRAME == stageMode );
    UpdateRigFeatures( 0.0f, true );
}

/*-------------------------------------------------------------------------*/

CModelView::EDisplayMode
CModelView::GetDisplayMode( void ) const
{GUCEF_TRACE;

    return m_displayMode;
}

/*-------------------------------------------------------------------------*/

const char*
CModelView::GetDisplayModeName( EDisplayMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case DISPLAYMODE_SHADED:            return "Shaded";
        case DISPLAYMODE_WIREFRAME:         return "Wireframe";
        case DISPLAYMODE_NORMALS:           return "Normals";
        case DISPLAYMODE_TANGENTS:          return "Tangents";
        case DISPLAYMODE_UV_CHECKER:        return "UV checker";
        case DISPLAYMODE_VERTEX_COLOURS:    return "Vertex colours";
        case DISPLAYMODE_BONE_WEIGHTS:      return "Bone weights";
        case DISPLAYMODE_DOMINANT_BONE:     return "Main bone";
        default:                            return "Shaded";
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::RebuildVectorLines( void )
{GUCEF_TRACE;

    CIStageLineSet* normals = m_stage.GetLineSet( "Normals" );
    CIStageLineSet* tangents = m_stage.GetLineSet( "Tangents" );
    if ( GUCEF_NULL == normals || GUCEF_NULL == tangents )
        return;
    TStageLineVertexVector lines;
    const bool wantNormals = DISPLAYMODE_NORMALS == m_displayMode;
    const bool wantTangents = DISPLAYMODE_TANGENTS == m_displayMode;
    if ( ( wantNormals || wantTangents ) && m_model->IsLoaded() )
    {
        COrbitController::SVector3 center;
        Float32 radius = 1.0f;
        GetBoundingSphere( center, radius );
        const Float32 length = radius * 0.06f;
        const UInt32 stride = m_statistics.vertexCount > MaxVectorLines ? m_statistics.vertexCount / MaxVectorLines + 1 : 1;
        for ( UInt32 s=0; s<(UInt32) m_subMeshVisible.size(); ++s )
        {
            if ( !m_subMeshVisible[ s ] )
                continue;
            SSubMeshGeometry geometry;
            if ( !m_model->ReadSubMesh( s, geometry ) )
                continue;
            const GUCEF::vector< Float32 >& vectors = wantNormals ? geometry.normals : geometry.tangents;
            if ( vectors.size() != geometry.positions.size() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: Sub mesh " << s << " has no " << ( wantNormals ? "normals" : "tangents" ) << " to show" );
                continue;
            }
            for ( UInt32 v=0; v<geometry.vertexCount; v+=stride )
            {
                const Float32* p = &geometry.positions[ v*3 ];
                const Float32* d = &vectors[ v*3 ];
                SStageLineVertex start = { p[ 0 ], p[ 1 ], p[ 2 ], wantNormals ? 0.30f : 0.95f, wantNormals ? 0.90f : 0.35f, wantNormals ? 0.95f : 0.30f };
                SStageLineVertex end = { p[ 0 ] + d[ 0 ] * length, p[ 1 ] + d[ 1 ] * length, p[ 2 ] + d[ 2 ] * length, start.r, start.g, start.b };
                lines.push_back( start );
                lines.push_back( end );
            }
        }
    }
    ( wantNormals ? normals : tangents )->SetLines( lines );
    ( wantNormals ? tangents : normals )->SetLines( TStageLineVertexVector() );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::RebuildBoundsLines( void )
{GUCEF_TRACE;

    CIStageLineSet* bounds = m_stage.GetLineSet( "Bounds" );
    if ( GUCEF_NULL == bounds )
        return;
    TStageLineVertexVector lines;
    if ( m_boundsVisible && m_model->IsLoaded() )
        CStageLineBuilder::AddBoxLines( lines, m_geometryBounds, 1.0f, 0.85f, 0.2f );
    bounds->SetLines( lines );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::RebuildSkeletonLines( void )
{GUCEF_TRACE;

    // the overlay of the skeleton reads the pose the animation gives it now
    m_skeleton.SetVisible( m_skeletonVisible );
    if ( m_skeletonVisible )
        m_skeleton.Refresh();
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetBoundsVisible( bool visible )
{GUCEF_TRACE;

    m_boundsVisible = visible;
    RebuildBoundsLines();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsBoundsVisible( void ) const
{GUCEF_TRACE;

    return m_boundsVisible;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetSkeletonVisible( bool visible )
{GUCEF_TRACE;

    m_skeletonVisible = visible;
    RebuildSkeletonLines();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsSkeletonVisible( void ) const
{GUCEF_TRACE;

    return m_skeletonVisible;
}

/*-------------------------------------------------------------------------*/

CSkeletonOverlay&
CModelView::GetSkeletonOverlay( void )
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

const CSkeletonOverlay&
CModelView::GetSkeletonOverlay( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetRigSelection( CRigSelection* selection )
{GUCEF_TRACE;

    m_rigSelection = selection;
    m_skeleton.SetSelection( selection );
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetUpAxis( EUpAxis upAxis )
{GUCEF_TRACE;

    m_upAxis = upAxis < UPAXIS_COUNT ? upAxis : UPAXIS_AUTOMATIC;
    ApplyPresentation();
}

/*-------------------------------------------------------------------------*/

CModelView::EUpAxis
CModelView::GetUpAxis( void ) const
{GUCEF_TRACE;

    return m_upAxis;
}

/*-------------------------------------------------------------------------*/

CModelView::EUpAxis
CModelView::GetEffectiveUpAxis( void ) const
{GUCEF_TRACE;

    if ( UPAXIS_AUTOMATIC != m_upAxis )
        return m_upAxis;
    return IsPrintFormatMesh() ? UPAXIS_Z : UPAXIS_Y;
}

/*-------------------------------------------------------------------------*/

const char*
CModelView::GetUpAxisName( EUpAxis upAxis )
{GUCEF_TRACE;

    switch ( upAxis )
    {
        case UPAXIS_Y:  return "Y up";
        case UPAXIS_Z:  return "Z up";
        default:        return "Automatic";
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetPlacement( EPlacement placement )
{GUCEF_TRACE;

    m_placement = placement < PLACEMENT_COUNT ? placement : PLACEMENT_AUTOMATIC;
    ApplyPresentation();
}

/*-------------------------------------------------------------------------*/

CModelView::EPlacement
CModelView::GetPlacement( void ) const
{GUCEF_TRACE;

    return m_placement;
}

/*-------------------------------------------------------------------------*/

CModelView::EPlacement
CModelView::GetEffectivePlacement( void ) const
{GUCEF_TRACE;

    if ( PLACEMENT_AUTOMATIC != m_placement )
        return m_placement;
    return IsPrintFormatMesh() ? PLACEMENT_ON_GRID : PLACEMENT_AS_AUTHORED;
}

/*-------------------------------------------------------------------------*/

const char*
CModelView::GetPlacementName( EPlacement placement )
{GUCEF_TRACE;

    switch ( placement )
    {
        case PLACEMENT_AS_AUTHORED: return "As authored";
        case PLACEMENT_ON_GRID:     return "On the grid";
        default:                    return "Automatic";
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsPrintFormat( const CORE::CString& extension )
{GUCEF_TRACE;

    const CORE::CString lowercase = extension.Lowercase();
    return "stl" == lowercase || "3mf" == lowercase || "amf" == lowercase;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsPrintFormatMesh( void ) const
{GUCEF_TRACE;

    // a mesh the application made has no format
    if ( !m_model->IsLoaded() || m_model->IsMadeByApplication() )
        return false;
    const Int32 dot = m_meshName.HasChar( '.', false );
    if ( dot < 0 )
        return false;
    return IsPrintFormat( m_meshName.SubstrFromRange( (UInt32) dot+1, m_meshName.Length() ) );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

const MATH::CTQuaternion< Float32 >&
CModelView::GetPresentationOrientation( void ) const
{GUCEF_TRACE;

    return m_presentationOrientation;
}

/*-------------------------------------------------------------------------*/

const MATH::CTVector3D< Float32 >&
CModelView::GetPresentationOffset( void ) const
{GUCEF_TRACE;

    return m_presentationOffset;
}

/*-------------------------------------------------------------------------*/

void
CModelView::ApplyPresentation( void )
{GUCEF_TRACE;

    m_presentationOrientation = MATH::CTQuaternion< Float32 >();
    m_presentationOffset = MATH::CTVector3D< Float32 >();
    if ( !m_model->IsLoaded() || !m_stage.IsInitialized() )
        return;

    // Z up turns about X by -90 degrees: Z becomes Y, and the front of the model (towards -Y) faces the front view (+Z)
    if ( UPAXIS_Z == GetEffectiveUpAxis() )
    {
        m_presentationOrientation = MATH::CTQuaternion< Float32 >::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::UnitX(),
                                                                                  MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( -90.0f ) ) );
    }

    if ( PLACEMENT_ON_GRID == GetEffectivePlacement() )
    {
        const GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds = m_geometryBounds;
        if ( IsUsable( bounds ) )
        {
            // the bounds as the model stands after the turn: its middle over the origin, its lowest point on the ground
            const GEOMETRY::CTAxisAlignedBox3D< Float32 > turned = Placed( bounds, m_presentationOrientation, MATH::CTVector3D< Float32 >() );
            const MATH::CTVector3D< Float32 > middle = Middle( turned );
            m_presentationOffset = MATH::CTVector3D< Float32 >( -middle.x, -turned.min.y, -middle.z );
        }
    }

    MATH::CTTransform3D< Float32 > placement;
    placement.position = m_presentationOffset;
    placement.rotation = m_presentationOrientation;
    m_model->SetTransform( placement );
    m_rigFeatures.SetWorld( placement );
    UpdateRigFeatures( 0.0f, true );
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetSubMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_subMeshVisible.size();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsSubMeshVisible( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_subMeshVisible.size() && m_subMeshVisible[ index ];
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetSubMeshVisible( UInt32 index, bool visible )
{GUCEF_TRACE;

    if ( index >= m_subMeshVisible.size() )
        return;
    m_subMeshVisible[ index ] = visible;
    m_model->SetSubMeshVisible( index, visible );
    if ( DISPLAYMODE_NORMALS == m_displayMode || DISPLAYMODE_TANGENTS == m_displayMode )
        RebuildVectorLines();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelView::GetSubMeshMaterial( UInt32 index ) const
{GUCEF_TRACE;

    return m_model->GetSubMeshMaterial( index );
}

/*-------------------------------------------------------------------------*/

void
CModelView::RefreshMaterialStatistics( void )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() )
        return;
    m_model->RefreshMaterialStatistics();
    m_model->GetStatistics( m_statistics );
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetSubMeshMaterial( UInt32 index, const CORE::CString& materialName, const CORE::CString& groupName )
{GUCEF_TRACE;

    return m_model->SetSubMeshMaterial( index, materialName, groupName );
}

/*-------------------------------------------------------------------------*/

void
CModelView::GetMaterialChoices( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    m_model->GetMaterialChoices( names );
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetLodLevelCount( void ) const
{GUCEF_TRACE;

    return m_model->GetLodLevelCount();
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetForcedLod( Int32 level )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() )
        return;
    if ( level < 0 || level >= (Int32) GetLodLevelCount() )
        m_forcedLod = -1;
    else
        m_forcedLod = level;
    m_model->SetForcedLod( m_forcedLod );
}

/*-------------------------------------------------------------------------*/

Int32
CModelView::GetForcedLod( void ) const
{GUCEF_TRACE;

    return m_forcedLod;
}

/*-------------------------------------------------------------------------*/

UInt32
CModelView::GetCurrentLod( void ) const
{GUCEF_TRACE;

    return m_model->GetCurrentLod();
}

/*-------------------------------------------------------------------------*/

Float32
CModelView::GetCameraDistance( void ) const
{GUCEF_TRACE;

    return m_cameraDistance;
}

/*-------------------------------------------------------------------------*/

void
CModelView::CollectClips( void )
{GUCEF_TRACE;

    m_clips.clear();
    m_selectedClip = -1;
    m_morphClips = false;
    m_morphDriven = false;
    if ( !m_model->IsLoaded() )
        return;
    // the poses of the mesh are the morph targets; the weights follow the clip that plays
    m_model->GetMorphWeights().Attach();
    if ( !m_model->HasSkeleton() )
    {
        CollectMorphClips();
        return;
    }
    // the animation plays through gucefANIMATION: the clips of the skeleton, procedural motion, graphs and retargeted clips
    CORE::CString problem;
    if ( !m_animator.IsAttached() && !m_animator.Attach( *m_model, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The skeleton of " << m_meshName << " cannot be animated: " << problem );
        return;
    }
    RefreshClips();
}

/*-------------------------------------------------------------------------*/

void
CModelView::CollectMorphClips( void )
{GUCEF_TRACE;

    m_clips.clear();
    m_morphClips = false;
    if ( !m_model->IsLoaded() || !m_model->GetMorphWeights().IsAttached() )
        return;
    // the pose animations of the mesh: the animation the applier made for itself is not one of them
    CORE::CString::StringVector names;
    GUCEF::vector< UInt32 > lengths;
    m_model->GetMorphWeights().GetPoseAnimations( names, lengths );
    for ( size_t a=0; a<names.size(); ++a )
    {
        SClip clip;
        clip.name = names[ a ];
        clip.lengthInMs = lengths[ a ];
        m_clips.push_back( clip );
    }
    m_morphClips = !m_clips.empty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::RefreshClips( void )
{GUCEF_TRACE;

    // a model without a skeleton has no animator: its clips are the pose animations of the mesh, which do not change
    if ( !m_animator.IsAttached() )
        return;
    m_clips.clear();
    const CModelAnimator::TSourceVector& sources = m_animator.GetSources();
    for ( size_t i=0; i<sources.size(); ++i )
    {
        SClip clip;
        clip.name = sources[ i ].name;
        clip.lengthInMs = sources[ i ].lengthInMs;
        m_clips.push_back( clip );
    }
    m_selectedClip = m_animator.GetSelected();
}

/*-------------------------------------------------------------------------*/

CModelAnimator&
CModelView::GetAnimator( void )
{GUCEF_TRACE;

    return m_animator;
}

/*-------------------------------------------------------------------------*/

const CModelAnimator&
CModelView::GetAnimator( void ) const
{GUCEF_TRACE;

    return m_animator;
}

/*-------------------------------------------------------------------------*/

const CModelView::TClipVector&
CModelView::GetClips( void ) const
{GUCEF_TRACE;

    return m_clips;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SelectClip( Int32 index )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() || index >= (Int32) m_clips.size() )
        return false;
    if ( m_morphClips )
    {
        m_selectedClip = index;
        if ( index < 0 )
            ResetMorphWeights();
        else
            ShowClipMorphWeights( 0 );
        m_stage.MarkDirty();
        return true;
    }
    CORE::CString problem;
    if ( !m_animator.Select( index, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: " << ( index >= 0 ? m_clips[ index ].name : CORE::CString( "-" ) ) << " cannot be played: " << problem );
        m_selectedClip = m_animator.GetSelected();
        RebuildSkeletonLines();
        ShowClipMorphWeights( 0 );
        UpdateRigFeatures( 0.0f, true );
        m_stage.MarkDirty();
        return false;
    }
    m_selectedClip = index;
    m_clipTimeInMs = 0;
    RebuildSkeletonLines();
    ShowClipMorphWeights( 0 );
    UpdateRigFeatures( 0.0f, true );
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CModelView::GetSelectedClip( void ) const
{GUCEF_TRACE;

    return m_selectedClip;
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetClipTime( UInt32 timeInMs, bool continuous )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() || m_selectedClip < 0 || m_selectedClip >= (Int32) m_clips.size() )
        return;
    if ( m_morphClips )
    {
        ShowClipMorphWeights( timeInMs );
        m_stage.MarkDirty();
        return;
    }
    m_animator.SetTime( 0.001 * (Float64) timeInMs, continuous );
    ShowClipMorphWeights( timeInMs );
    // the time line starts over at the end of the clip
    const UInt32 length = m_clips[ m_selectedClip ].lengthInMs;
    const UInt32 passed = timeInMs >= m_clipTimeInMs ? timeInMs - m_clipTimeInMs : timeInMs + ( length > m_clipTimeInMs ? length - m_clipTimeInMs : 0 );
    m_clipTimeInMs = timeInMs;
    UpdateRigFeatures( 0.001f * (Float32) passed, !continuous );
    if ( m_skeletonVisible )
        RebuildSkeletonLines();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ShowClipMorphWeights( UInt32 timeInMs )
{GUCEF_TRACE;

    if ( !m_model->GetMorphWeights().IsAttached() )
        return;
    if ( m_morphClips )
    {
        // the selected pose animation of the mesh at the time
        if ( m_selectedClip >= 0 && m_selectedClip < (Int32) m_clips.size() && m_model->GetMorphWeights().SampleMeshAnimation( m_clips[ m_selectedClip ].name, 0.001f * (Float32) timeInMs ) )
        {
            m_morphDriven = true;
            ShowMorphWeights();
        }
        else
        if ( m_morphDriven )
            ResetMorphWeights();
        return;
    }
    // the scalar tracks of the clip of an asset that plays on the skeleton; weights it does not name are 0
    if ( m_animator.IsAttached() && m_animator.GetMorphWeights( m_morphNames, m_morphValues ) )
    {
        for ( UInt32 w=0; w<m_model->GetMorphWeights().GetWeightCount(); ++w )
            m_model->GetMorphWeights().SetWeight( w, 0.0f );
        for ( size_t n=0; n<m_morphNames.size(); ++n )
        {
            const Int32 weight = m_model->GetMorphWeights().FindWeight( m_morphNames[ n ] );
            if ( weight >= 0 )
                m_model->GetMorphWeights().SetWeight( (UInt32) weight, m_morphValues[ n ] );
        }
        m_morphDriven = true;
        ShowMorphWeights();
    }
    else
    if ( m_morphDriven )
        ResetMorphWeights();
}

/*-------------------------------------------------------------------------*/

void
CModelView::ShowMorphWeights( void )
{GUCEF_TRACE;

    m_model->GetMorphWeights().Apply();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

const CIStageMorphWeights&
CModelView::GetMorphApplier( void ) const
{GUCEF_TRACE;

    return m_model->GetMorphWeights();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::HasMorphWeights( void ) const
{GUCEF_TRACE;

    return m_model->GetMorphWeights().IsAttached() && m_model->GetMorphWeights().GetWeightCount() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::HasMorphClips( void ) const
{GUCEF_TRACE;

    return m_morphClips;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsMorphClipActive( void ) const
{GUCEF_TRACE;

    return m_model->GetMorphWeights().IsAttached() && m_morphDriven;
}

/*-------------------------------------------------------------------------*/

Float32
CModelView::GetMorphWeight( UInt32 index ) const
{GUCEF_TRACE;

    return m_model->GetMorphWeights().GetWeight( index );
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetMorphWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    if ( !m_model->GetMorphWeights().IsAttached() || !m_model->GetMorphWeights().SetWeight( index, weight ) )
        return false;
    ShowMorphWeights();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetMorphWeight( const CORE::CString& name, Float32 weight )
{GUCEF_TRACE;

    const Int32 index = m_model->GetMorphWeights().FindWeight( name );
    return index >= 0 && SetMorphWeight( (UInt32) index, weight );
}

/*-------------------------------------------------------------------------*/

void
CModelView::ResetMorphWeights( void )
{GUCEF_TRACE;

    m_morphDriven = false;
    if ( !m_model->GetMorphWeights().IsAttached() )
        return;
    for ( UInt32 w=0; w<m_model->GetMorphWeights().GetWeightCount(); ++w )
        m_model->GetMorphWeights().SetWeight( w, 0.0f );
    ShowMorphWeights();
}

/*-------------------------------------------------------------------------*/

const CModelRigFeatures&
CModelView::GetRigFeatures( void ) const
{GUCEF_TRACE;

    return m_rigFeatures;
}

/*-------------------------------------------------------------------------*/

void
CModelView::ShowPlainPose( void )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() || !m_model->HasSkeleton() )
        return;
    if ( m_selectedClip >= 0 )
    {
        m_animator.SetTime( m_animator.GetTime(), false );
        ShowClipMorphWeights( m_clipTimeInMs );
        return;
    }
    const ANIMATION::TSkeletonDefinitionPtr skeleton = m_model->GetSkeletonDefinition();
    if ( skeleton.IsNULL() )
        return;
    skeleton->GetBindPose( m_rigPose );
    m_model->ApplyPose( m_rigPose );
    m_model->UnbindPose( true );
    ResetMorphWeights();
}

/*-------------------------------------------------------------------------*/

void
CModelView::UpdateRigFeatures( Float32 seconds, bool jump )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() )
        return;
    const ANIMATION::CPose* pose = GUCEF_NULL;
    m_rigNames.clear();
    m_rigValues.clear();
    if ( m_rigFeatures.Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) && m_rigFeatures.IsEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC ) )
    {
        if ( m_selectedClip >= 0 )
        {
            m_animator.GetMorphWeights( m_rigNames, m_rigValues );
            if ( m_animator.ReadDisplayedPose( m_rigPose ) )
                pose = &m_rigPose;
        }
        else
        if ( m_rigFeatures.IsRigLogicActive() )
        {
            CORE::CString problem;
            const ANIMATION::TSkeletonDefinitionPtr skeleton = m_model->GetSkeletonDefinition();
            if ( !skeleton.IsNULL() && m_model->BindPose( problem ) )
            {
                skeleton->GetBindPose( m_rigPose );
                pose = &m_rigPose;
            }
        }
    }
    m_rigFeatures.OnPose( seconds, jump, pose, m_rigNames, m_rigValues );
    if ( GUCEF_NULL != pose && m_skeletonVisible )
        RebuildSkeletonLines();
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetRigFeatureEnabled( CModelRigFeatures::EFeature feature, bool enabled )
{GUCEF_TRACE;

    const bool wasActive = m_rigFeatures.IsRigLogicActive();
    m_rigFeatures.SetEnabled( feature, enabled );
    if ( wasActive && !m_rigFeatures.IsRigLogicActive() )
        ShowPlainPose();
    UpdateRigFeatures( 0.0f, true );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::SetRigControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    if ( !m_rigFeatures.SetControl( name, value ) )
        return false;
    if ( m_selectedClip >= 0 )
        ShowPlainPose();
    UpdateRigFeatures( 0.0f, false );
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelView::ResetRigControls( void )
{GUCEF_TRACE;

    const bool wasActive = m_rigFeatures.IsRigLogicActive();
    m_rigFeatures.ResetControls();
    if ( wasActive )
        ShowPlainPose();
    UpdateRigFeatures( 0.0f, true );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CModelView::OnJointsMoved( void )
{GUCEF_TRACE;

    m_rigNames.clear();
    m_rigValues.clear();
    m_rigFeatures.OnPose( 0.0f, true, GUCEF_NULL, m_rigNames, m_rigValues );
}

/*-------------------------------------------------------------------------*/

void
CModelView::Update( const COrbitController& controller )
{GUCEF_TRACE;

    if ( !m_model->IsLoaded() )
        return;
    const COrbitController::SVector3 eye = controller.GetEye();
    const COrbitController::SVector3& center = controller.GetBoundsCenter();
    const Float32 dx = eye.x - center.x;
    const Float32 dy = eye.y - center.y;
    const Float32 dz = eye.z - center.z;
    m_cameraDistance = sqrtf( dx*dx + dy*dy + dz*dz );

    // the names of the joints face the camera and keep their size in the pixels of the main view
    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( !m_stage.GetViewRect( 0, left, top, width, height ) )
        height = m_stage.GetHeight();
    m_skeleton.SetCamera( controller, height );
    UpdateWeightDisplay();
}

/*-------------------------------------------------------------------------*/

bool
CModelView::IsWeightDisplayMode( EDisplayMode mode )
{GUCEF_TRACE;

    return DISPLAYMODE_BONE_WEIGHTS == mode || DISPLAYMODE_DOMINANT_BONE == mode;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::EnsureWeightDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_model->GetWeightDisplay().IsAttached() )
        return true;
    if ( !m_model->EnsureWeightDisplay( problem ) )
        return false;
    UpdateWeightDisplay();
    return true;
}

/*-------------------------------------------------------------------------*/

CIStageSkinWeightDisplay&
CModelView::GetWeightDisplay( void )
{GUCEF_TRACE;

    return m_model->GetWeightDisplay();
}

/*-------------------------------------------------------------------------*/

const CIStageSkinWeightDisplay&
CModelView::GetWeightDisplay( void ) const
{GUCEF_TRACE;

    return m_model->GetWeightDisplay();
}

/*-------------------------------------------------------------------------*/

void
CModelView::SetHeatBones( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_heatBones = names;
    UpdateWeightDisplay();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CModelView::GetHeatBones( void ) const
{GUCEF_TRACE;

    if ( m_heatBones.empty() && GUCEF_NULL != m_rigSelection )
        return m_rigSelection->GetSelected();
    return m_heatBones;
}

/*-------------------------------------------------------------------------*/

void
CModelView::UpdateWeightDisplay( void )
{GUCEF_TRACE;

    CIStageSkinWeightDisplay& weights = m_model->GetWeightDisplay();
    if ( !weights.IsAttached() )
        return;
    const CORE::CString::StringVector& names = GetHeatBones();
    if ( !( names == weights.GetShownBones() ) )
        weights.SetShownBones( names );
    if ( weights.Flush() > 0 )
        m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelView::GetSourceDescription( const CORE::CString& meshName )
{GUCEF_TRACE;

    const Int32 dot = meshName.HasChar( '.', false );
    const CORE::CString extension = dot < 0 ? CORE::CString::Empty : meshName.SubstrFromRange( (UInt32) dot + 1, meshName.Length() ).Lowercase();
    if ( "mesh" == extension )
        return "Ogre mesh file, shown as it is";
    return "quick look: loaded at run time through the Assimp codec, not the converted output";
}

/*-------------------------------------------------------------------------*/

void
CModelView::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    root.SetName( "Model" );
    root.SetAttribute( "Name", m_meshName );
    root.SetAttribute( "Source", m_model->GetSourceDescription() );

    // the joint that is selected comes first: it is what the user is looking at
    const Int32 joint = GUCEF_NULL != m_skeleton.GetSelection() ? m_skeleton.FindJoint( m_skeleton.GetSelection()->GetPrimary() ) : -1;
    if ( joint >= 0 )
        m_skeleton.WriteJointInspectorData( (UInt32) joint, *root.AddChild( "Joint" ) );

    CORE::CDataNode* view = root.AddChild( "View" );
    view->SetAttribute( "Lod", m_forcedLod < 0 ? CORE::CString( "Auto" ) : CORE::Int32ToString( m_forcedLod ) );
    view->SetAttribute( "CurrentLod", CORE::UInt32ToString( GetCurrentLod() ) );
    view->SetAttribute( "CameraDistance", Number( m_cameraDistance, 3 ) );
    view->SetAttribute( "UpAxis", GetUpAxisName( GetEffectiveUpAxis() ) );
    view->SetAttribute( "Placement", GetPlacementName( GetEffectivePlacement() ) );

    if ( m_skeleton.IsAttached() )
    {
        CORE::CDataNode* skeleton = root.AddChild( "Skeleton" );
        skeleton->SetAttribute( "Joints", CORE::UInt32ToString( m_skeleton.GetJointCount() ) );
        skeleton->SetAttribute( "Selected", CORE::UInt32ToString( GUCEF_NULL != m_skeleton.GetSelection() ? m_skeleton.GetSelection()->GetCount() : 0 ) );
        skeleton->SetAttribute( "Names", CSkeletonOverlay::GetNamesModeName( m_skeleton.GetNamesMode() ) );
        skeleton->SetAttribute( "JointSize", Number( m_skeleton.GetSizeScale(), 2 ) );
    }

    bool hasRigFeatures = false;
    for ( UInt32 f=0; f<(UInt32) CModelRigFeatures::FEATURE_COUNT; ++f )
        hasRigFeatures = hasRigFeatures || m_rigFeatures.Has( static_cast< CModelRigFeatures::EFeature >( f ) );
    if ( hasRigFeatures )
    {
        CORE::CDataNode* features = root.AddChild( "RigFeatures" );
        for ( UInt32 f=0; f<(UInt32) CModelRigFeatures::FEATURE_COUNT; ++f )
        {
            const CModelRigFeatures::EFeature feature = static_cast< CModelRigFeatures::EFeature >( f );
            if ( !m_rigFeatures.Has( feature ) )
                continue;
            features->SetAttribute( RigFeatureIds[ f ], m_rigFeatures.IsEnabled( feature ) ? "true" : "false" );
            features->SetAttribute( CORE::CString( RigFeatureIds[ f ] ) + "Name", m_rigFeatures.Describe( feature ) );
        }
        if ( m_rigFeatures.Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) )
        {
            features->SetAttribute( "Control", m_rigControl );
            features->SetAttribute( "ControlValue", Number( m_rigFeatures.GetControl( m_rigControl ), 3 ) );
        }
    }

    CMeshInspector::WriteToDataNode( m_statistics, root );

    SMeshStatistics live;
    m_model->GetStatistics( live );
    CORE::CDataNode* submeshes = root.AddChild( "Submeshes" );
    for ( UInt32 i=0; i<GetSubMeshCount(); ++i )
    {
        CORE::CDataNode* entry = submeshes->AddChild( "Submesh" + CORE::UInt32ToString( i ) );
        // a mesh that the engine unloaded (the resource group that held it was dropped) has no sub meshes any more
        if ( i < (UInt32) live.subMeshVertexCounts.size() && i < (UInt32) live.subMeshTriangleCounts.size() )
        {
            entry->SetAttribute( "Vertices", CORE::UInt32ToString( live.subMeshVertexCounts[ i ] ) );
            entry->SetAttribute( "Triangles", CORE::UInt32ToString( live.subMeshTriangleCounts[ i ] ) );
        }
        entry->SetAttribute( "Visible", IsSubMeshVisible( i ) ? "true" : "false" );
        entry->SetAttribute( "Material", GetSubMeshMaterial( i ) );
    }

    if ( !m_clips.empty() )
    {
        CORE::CDataNode* clips = root.AddChild( "Clips" );
        for ( size_t i=0; i<m_clips.size(); ++i )
            clips->SetAttribute( m_clips[ i ].name, Number( (Float64) m_clips[ i ].lengthInMs / 1000.0, 2 ) + " s" );
    }
}

/*-------------------------------------------------------------------------*/

void
CModelView::GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const
{GUCEF_TRACE;

    descriptors.clear();
    CORE::CString::StringVector lods;
    lods.push_back( "Auto" );
    for ( UInt32 i=0; i<GetLodLevelCount(); ++i )
        lods.push_back( CORE::UInt32ToString( i ) );
    descriptors[ "View@Lod" ] = GUI::CPropertyRowDescriptor::Choice( lods ).WithTooltip( "Automatic by the distance of the camera, or one level forced" );
    descriptors[ "View@CurrentLod" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The level drawn at the last frame" );
    descriptors[ "View@CameraDistance" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "Distance of the camera to the middle of the model" );
    CSkeletonOverlay::GetJointInspectorDescriptors( "Joint", descriptors );
    descriptors[ "Skeleton@Joints" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The joints (bones) of the skeleton" );
    descriptors[ "Skeleton@Selected" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithTooltip( "The joints that are selected (Select: Joints in the toolbar, then click; Shift adds, Ctrl toggles)" );
    CORE::CString::StringVector namesModes;
    for ( UInt32 i=0; i<(UInt32) CSkeletonOverlay::NAMES_COUNT; ++i )
        namesModes.push_back( CSkeletonOverlay::GetNamesModeName( static_cast< CSkeletonOverlay::ENamesMode >( i ) ) );
    descriptors[ "Skeleton@Names" ] = GUI::CPropertyRowDescriptor::Choice( namesModes ).WithTooltip( "The names of the joints in the view: none, those of the selected joints, or all that fit without overlapping" );
    descriptors[ "Skeleton@JointSize" ] = GUI::CPropertyRowDescriptor::NumberInRange( CSkeletonOverlay::MinimumSizeScale, CSkeletonOverlay::MaximumSizeScale, 2 )
                                              .WithLabel( "Joint size" ).WithUnit( "x" ).WithTooltip( "How big the joints and bones are drawn, from a quarter to four times the size that suits the model" );

    for ( UInt32 f=0; f<(UInt32) CModelRigFeatures::FEATURE_COUNT; ++f )
    {
        const CModelRigFeatures::EFeature feature = static_cast< CModelRigFeatures::EFeature >( f );
        const CORE::CString path = CORE::CString( "RigFeatures@" ) + RigFeatureIds[ f ];
        descriptors[ path ] = GUI::CPropertyRowDescriptor::Boolean().WithLabel( CModelRigFeatures::GetFeatureName( feature ) );
        descriptors[ path + "Name" ] = GUI::CPropertyRowDescriptor::Text().AsReadOnly().WithLabel( CORE::CString( CModelRigFeatures::GetFeatureName( feature ) ) + " asset" );
    }
    CORE::CString::StringVector controls;
    m_rigFeatures.GetControlNames( controls );
    descriptors[ "RigFeatures@Control" ] = GUI::CPropertyRowDescriptor::Choice( controls ).WithTooltip( "The control of the rig logic that the value below sets" );
    descriptors[ "RigFeatures@ControlValue" ] = GUI::CPropertyRowDescriptor::NumberInRange( -1.0f, 1.0f, 3 ).WithLabel( "Value" ).WithTooltip( "What the control is set to; the joints and the morph targets it drives follow" );

    CORE::CString::StringVector materials;
    GetMaterialChoices( materials );
    for ( UInt32 i=0; i<GetSubMeshCount(); ++i )
    {
        const CORE::CString path = "Submeshes/Submesh" + CORE::UInt32ToString( i );
        descriptors[ path + "@Visible" ] = GUI::CPropertyRowDescriptor::Boolean();
        descriptors[ path + "@Material" ] = GUI::CPropertyRowDescriptor::Choice( materials );
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelView::ApplyProperty( const CORE::CString& path, const CORE::CString& value )
{GUCEF_TRACE;

    if ( "Skeleton@Names" == path )
    {
        for ( UInt32 i=0; i<(UInt32) CSkeletonOverlay::NAMES_COUNT; ++i )
        {
            if ( value == CSkeletonOverlay::GetNamesModeName( static_cast< CSkeletonOverlay::ENamesMode >( i ) ) )
            {
                m_skeleton.SetNamesMode( static_cast< CSkeletonOverlay::ENamesMode >( i ) );
                return true;
            }
        }
        return false;
    }
    if ( "Skeleton@JointSize" == path )
    {
        m_skeleton.SetSizeScale( (Float32) CORE::StringToDouble( value, 1.0 ) );
        return true;
    }
    for ( UInt32 f=0; f<(UInt32) CModelRigFeatures::FEATURE_COUNT; ++f )
    {
        if ( CORE::CString( "RigFeatures@" ) + RigFeatureIds[ f ] == path )
        {
            SetRigFeatureEnabled( static_cast< CModelRigFeatures::EFeature >( f ), CORE::StringToBool( value, true ) );
            return true;
        }
    }
    if ( "RigFeatures@Control" == path )
    {
        m_rigControl = value;
        return true;
    }
    if ( "RigFeatures@ControlValue" == path )
        return SetRigControl( m_rigControl, CORE::StringToFloat( value, 0.0f ) );
    if ( "View@Lod" == path )
    {
        SetForcedLod( "Auto" == value ? -1 : CORE::StringToInt32( value, -1 ) );
        return true;
    }
    const CORE::CString prefix = "Submeshes/Submesh";
    if ( path.Length() > prefix.Length() && path.SubstrFromRange( 0, prefix.Length() ) == prefix )
    {
        const Int32 at = path.HasChar( '@', true );
        if ( at <= (Int32) prefix.Length() )
            return false;
        const UInt32 index = CORE::StringToUInt32( path.SubstrFromRange( prefix.Length(), (UInt32) at ), 0xFFFFFFFFU );
        const CORE::CString attribute = path.SubstrFromRange( (UInt32) at+1, path.Length() );
        if ( "Visible" == attribute )
        {
            SetSubMeshVisible( index, CORE::StringToBool( value, true ) );
            return true;
        }
        if ( "Material" == attribute )
            return SetSubMeshMaterial( index, value );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CModelView::RenderUvLayout( UInt32 subMeshIndex, UInt32 size, IMAGE::TPixelMapPtr& pixels ) const
{GUCEF_TRACE;

    SSubMeshGeometry geometry;
    if ( size < 8 || !m_model->ReadSubMesh( subMeshIndex, geometry ) || geometry.texCoords.size() < (size_t) geometry.vertexCount * 2 )
        return false;

    pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( size_t i=0; i<(size_t) size*size; ++i )
    {
        data[ i*4 ] = 24;
        data[ i*4+1 ] = 26;
        data[ i*4+2 ] = 32;
        data[ i*4+3 ] = 255;
    }

    // the unit square of the texture, then the edges of every triangle in the texture space (v down, as Ogre has it)
    const Float32 last = (Float32) ( size - 1 );
    DrawLine( data, size, 0.0f, 0.0f, last, 0.0f, 90, 94, 110 );
    DrawLine( data, size, last, 0.0f, last, last, 90, 94, 110 );
    DrawLine( data, size, last, last, 0.0f, last, 90, 94, 110 );
    DrawLine( data, size, 0.0f, last, 0.0f, 0.0f, 90, 94, 110 );
    for ( size_t t=0; t+2<geometry.indices.size(); t+=3 )
    {
        Float32 u[ 3 ], v[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 index = geometry.indices[ t+c ];
            u[ c ] = geometry.texCoords[ (size_t) index*2 ] * last;
            v[ c ] = geometry.texCoords[ (size_t) index*2+1 ] * last;
        }
        for ( UInt32 c=0; c<3; ++c )
            DrawLine( data, size, u[ c ], v[ c ], u[ ( c+1 ) % 3 ], v[ ( c+1 ) % 3 ], 120, 200, 255 );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
