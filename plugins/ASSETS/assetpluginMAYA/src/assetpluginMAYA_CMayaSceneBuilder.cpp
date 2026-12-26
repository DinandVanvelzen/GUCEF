/*
 *  assetpluginMAYA: CMayaSceneBuilder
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

#ifndef ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#include "AssetConverterLib_CPolygonMeshBuilder.h"
#define ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#endif /* ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H
#include "AssetConverterLib_CTransformChannelBuilder.h"
#define ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H
#endif /* ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaSceneBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "maya";

static bool
IsLightType( const CORE::CString& type )
{
    return type == "pointLight" || type == "spotLight" || type == "directionalLight" || type == "areaLight" || type == "ambientLight" || type == "volumeLight";
}

// the node types that are converted or that only carry data of other nodes: everything else that holds content is reported
static bool
IsQuietType( const CORE::CString& type )
{
    static const char* const Quiet[] =
    {
        "", "transform", "joint", "mesh", "camera", "skinCluster", "tweak", "groupParts", "groupId", "objectSet", "shadingEngine", "materialInfo", "lambert", "blinn", "phong",
        "phongE", "anisotropic", "surfaceShader", "standardSurface", "aiStandardSurface", "file", "place2dTexture", "bump2d", "time", "renderGlobals", "renderGlobalsList",
        "defaultShaderList", "postProcessList", "lightList", "defaultResolution", "hardwareRenderGlobals", "lightLinker", "displayLayerManager", "displayLayer",
        "renderLayerManager", "renderLayer", "script", "partition", "hyperGraphInfo", "hyperLayout", "dagPose", "polyTweak", "polyTweakUV", "defaultRenderUtilityList",
        "defaultTextureList", "renderQuality", "resolution", "defaultLightSet", "defaultObjectSet", "sequenceManager", "strokeGlobals", "ikRPsolver", "ikSCsolver",
        "ikSplineSolver", "particleCloud", "shaderGlow", "dof", "lightLinker", "unknown", "nodeGraphEditorInfo", "defaultColorMgtGlobals", "colorManagementGlobals"
    };
    for ( UInt32 q=0; q<sizeof( Quiet ) / sizeof( Quiet[ 0 ] ); ++q )
        if ( type == Quiet[ q ] )
            return true;
    return CMayaAnimationReader::IsCurveType( type );
}

}

/*-------------------------------------------------------------------------*/

CMayaSceneBuilder::CMayaSceneBuilder( const CMayaScene& scene, const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_vfsPath( vfsPath )
    , m_out( out )
    , m_report( report )
    , m_connections( scene )
    , m_resolver( vfsPath, context )
    , m_transforms( scene )
    , m_meshes( scene, m_connections )
    , m_materials( scene, m_connections, m_resolver, out, report, vfsPath )
    , m_skins( scene, m_connections )
    , m_animation( scene, m_connections )
    , m_cameras()
    , m_nodeMap( scene.GetNodeCount(), -1 )
    , m_clip()
    , m_firstFrame( 0.0 )
    , m_lastFrame( 0.0 )
    , m_framesPerSecond( 24.0 )
    , m_hasFrames( false )
    , m_skippedShared( 0 )
    , m_intermediates( 0 )
    , m_otherCurves( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaSceneBuilder::~CMayaSceneBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CMayaSceneBuilder::GetNodeFacts( UInt32 assetNode )
{GUCEF_TRACE;

    CORE::CDataNode& extras = m_out.m_nodes[ assetNode ].extras;
    CORE::CDataNode* facts = extras.FindChild( "maya" );
    return GUCEF_NULL != facts ? facts : extras.AddChild( "maya", GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

Int32
CMayaSceneBuilder::GetParentAssetNode( UInt32 mayaNode ) const
{GUCEF_TRACE;

    const CORE::CString& parent = m_scene.GetNode( mayaNode ).GetParentName();
    if ( parent.IsNULLOrEmpty() )
        return -1;
    const Int32 index = m_scene.FindNode( parent );
    return index >= 0 ? m_nodeMap[ (size_t) index ] : -1;
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadFacts( void )
{GUCEF_TRACE;

    if ( m_out.m_provenance.sourceFormat.IsNULLOrEmpty() )
        m_out.m_provenance.sourceFormat = "maya";
    if ( m_out.m_provenance.sourceFormatVersion.IsNULLOrEmpty() )
        m_out.m_provenance.sourceFormatVersion = m_scene.GetVersion();
    if ( m_out.m_name.IsNULLOrEmpty() )
        m_out.m_name = ASSETCONVERTER::CVfsPaths::StemOf( m_vfsPath );

    // right is +X, up is +Y and the camera looks along -Z; the unit of the lengths is the one of the file
    Float64 unitsPerMetre = m_scene.GetUnitsPerMetre();
    if ( unitsPerMetre <= 0.0 )
    {
        unitsPerMetre = 100.0;
        m_report.AddWarning( SourceName, m_vfsPath, "the linear unit \"" + m_scene.GetLinearUnit() + "\" is not a unit of Maya: centimetres, the default unit of Maya, are assumed" );
    }
    m_out.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Y, MATH::SIGNEDAXIS_NEGATIVE_Z, unitsPerMetre );
    m_report.AddApproximation( SourceName, m_vfsPath, "the file does not state which axis is up: +Y, the default of Maya, is assumed" );

    m_framesPerSecond = m_scene.GetFramesPerSecond();
    if ( m_framesPerSecond <= 0.0 )
    {
        m_framesPerSecond = 24.0;
        m_report.AddWarning( SourceName, m_vfsPath, "the time unit \"" + m_scene.GetTimeUnit() + "\" is not a unit of Maya: 24 frames per second are assumed" );
    }

    CORE::CDataNode* facts = m_out.m_extras.AddChild( "maya", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "version", m_scene.GetVersion() );
    facts->SetAttribute( "linearUnit", m_scene.GetLinearUnit() );
    facts->SetAttribute( "angularUnit", m_scene.GetAngularUnit() );
    facts->SetAttribute( "timeUnit", m_scene.GetTimeUnit() );
    CORE::CDataNode* info = facts->AddChild( "fileInfo", GUCEF_DATATYPE_OBJECT );
    for ( UInt32 i=0; i<m_scene.GetFileInfoCount(); ++i )
        info->SetAttribute( m_scene.GetFileInfoKey( i ), m_scene.GetFileInfoValue( i ) );
}

/*-------------------------------------------------------------------------*/

bool
CMayaSceneBuilder::Build( void )
{GUCEF_TRACE;

    ReadFacts();

    // the transforms first, so that every shape finds its node and every joint exists before a skin uses it
    for ( UInt32 n=0; n<m_scene.GetNodeCount(); ++n )
    {
        const CMayaNode& node = m_scene.GetNode( n );
        if ( !CMayaTransformReader::IsTransformType( node.GetType() ) )
            continue;
        if ( node.IsShared() )
        {
            ++m_skippedShared;
            continue;
        }
        const UInt32 assetNode = m_out.AddNode( node.GetName(), GetParentAssetNode( n ) );
        m_nodeMap[ n ] = (Int32) assetNode;
        ReadTransform( n, assetNode );
    }
    for ( UInt32 n=0; n<m_scene.GetNodeCount(); ++n )
        if ( m_scene.GetNode( n ).GetType() == "mesh" || m_scene.GetNode( n ).GetType() == "camera" )
            ReadShape( n );
    for ( UInt32 n=0; n<m_scene.GetNodeCount(); ++n )
        if ( m_nodeMap[ n ] >= 0 && CMayaTransformReader::IsTransformType( m_scene.GetNode( n ).GetType() ) )
            ReadAnimation( n, (UInt32) m_nodeMap[ n ] );
    FinishAnimation();
    ReportUnconverted();

    m_report.AddInfo( SourceName, m_vfsPath, "read " + CORE::UInt32ToString( (UInt32) m_out.m_nodes.size() ) + " nodes, " + CORE::UInt32ToString( (UInt32) m_out.m_meshes.size() ) + " meshes, " +
                      CORE::UInt32ToString( (UInt32) m_out.m_materials.size() ) + " materials, " + CORE::UInt32ToString( (UInt32) m_out.m_cameras.size() ) + " cameras, " +
                      CORE::UInt32ToString( (UInt32) m_out.m_skins.size() ) + " skins and " + CORE::UInt32ToString( (UInt32) m_out.m_animations.size() ) + " animations" );
    return !m_out.m_nodes.empty();
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadTransform( UInt32 mayaNode, UInt32 assetNode )
{GUCEF_TRACE;

    const CMayaNode& node = m_scene.GetNode( mayaNode );
    GetNodeFacts( assetNode )->SetAttribute( "type", node.GetType() );
    if ( !node.GetBool( "v", true ) )
    {
        GetNodeFacts( assetNode )->SetAttribute( "visible", false );
        m_report.AddWarning( SourceName, node.GetPath(), "the node is hidden: it is converted, and the node extras say it is hidden" );
    }
    if ( !node.GetBool( "it", true ) )
        m_report.AddApproximation( SourceName, node.GetPath(), "the node does not inherit the transform of its parent: the transform is applied on top of the one of the parent" );

    MATH::TFloat32Transform3D transform;
    if ( !ASSETCONVERTER::CTransformChannelBuilder::FromMatrix( m_transforms.ReadMatrix( node, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL ), transform ) )
        m_report.AddApproximation( SourceName, node.GetPath(), "the transform has shear, a perspective part or a zero scale: the lengths of its axes are used as the scale and the rotation is left out" );
    m_out.m_nodes[ assetNode ].transform = transform;
}

/*-------------------------------------------------------------------------*/

UInt32
CMayaSceneBuilder::GetShapeNode( UInt32 mayaNode )
{GUCEF_TRACE;

    const CMayaNode& shape = m_scene.GetNode( mayaNode );
    const Int32 parent = GetParentAssetNode( mayaNode );
    if ( parent >= 0 && m_out.m_nodes[ (size_t) parent ].mesh < 0 && m_out.m_nodes[ (size_t) parent ].camera < 0 )
        return (UInt32) parent;
    return m_out.AddNode( shape.GetName(), parent );
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadShape( UInt32 mayaNode )
{GUCEF_TRACE;

    const CMayaNode& shape = m_scene.GetNode( mayaNode );
    if ( shape.IsShared() )
        return;
    if ( shape.GetBool( "io", false ) )
    {
        ++m_intermediates;
        return;
    }
    // the shape of a transform that was left out
    const CORE::CString& parentName = shape.GetParentName();
    if ( !parentName.IsNULLOrEmpty() )
    {
        const Int32 parent = m_scene.FindNode( parentName );
        if ( parent >= 0 && m_nodeMap[ (size_t) parent ] < 0 )
            return;
    }
    if ( shape.GetType() == "mesh" )
        ReadMesh( mayaNode, GetShapeNode( mayaNode ) );
    else
        ReadCamera( mayaNode, GetShapeNode( mayaNode ) );
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadCamera( UInt32 mayaNode, UInt32 assetNode )
{GUCEF_TRACE;

    const CMayaNode& shape = m_scene.GetNode( mayaNode );
    ASSETCONVERTER::CAssetCamera camera;
    if ( !m_cameras.Read( shape, camera ) )
    {
        m_report.AddWarning( SourceName, shape.GetPath(), "the camera has no usable lens (focal length, film aperture or orthographic width): it is left out" );
        return;
    }
    m_out.m_nodes[ assetNode ].camera = (Int32) m_out.m_cameras.size();
    m_out.m_cameras.push_back( camera );
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadMesh( UInt32 mayaNode, UInt32 assetNode )
{GUCEF_TRACE;

    const CMayaNode& shape = m_scene.GetNode( mayaNode );
    Int32 skinCluster = -1;
    CORE::CString::StringVector history;
    const Int32 geometry = m_meshes.FindGeometry( mayaNode, skinCluster, history );
    if ( geometry < 0 )
    {
        CORE::CString types;
        const Int32 source = m_connections.FindSource( mayaNode, "i" );
        if ( source >= 0 )
            types = " (driven by the node " + m_scene.GetNode( (UInt32) source ).GetName() + " of the type \"" + m_scene.GetNode( (UInt32) source ).GetType() + "\")";
        m_report.AddSkipped( SourceName, shape.GetPath(), "the mesh stores no points and faces: its geometry is the result of construction history" + types + ", which is not evaluated" );
        return;
    }

    ASSETCONVERTER::CPolygonMeshBuilder builder;
    UInt32 faceCount = 0;
    CORE::CString::StringVector notes;
    CORE::CString problem;
    if ( !m_meshes.Prepare( m_scene.GetNode( (UInt32) geometry ), builder, faceCount, notes, problem ) )
    {
        m_report.AddWarning( SourceName, shape.GetPath(), "the geometry is not read: " + problem );
        return;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        m_report.AddApproximation( SourceName, shape.GetPath(), notes[ n ] );

    ASSETCONVERTER::CPolygonMeshBuilder::TInt32Vector faceMaterials;
    if ( m_materials.ReadFaceMaterials( mayaNode, faceCount, faceMaterials ) )
        builder.SetFaceMaterials( faceMaterials );
    else
        m_report.AddInfo( SourceName, shape.GetPath(), "the mesh is in no shading group: it has no material" );

    ASSETCONVERTER::CAssetMesh mesh;
    if ( !builder.Build( shape.GetName(), mesh ) )
    {
        m_report.AddWarning( SourceName, shape.GetPath(), "the geometry has no triangles: it is left out" );
        return;
    }
    for ( size_t p=0; p<builder.GetProblems().size(); ++p )
        m_report.AddWarning( SourceName, shape.GetPath(), builder.GetProblems()[ p ] );

    if ( (UInt32) geometry != mayaNode )
    {
        CORE::CString types;
        for ( size_t h=0; h<history.size(); ++h )
            if ( history[ h ] != "skinCluster" && history[ h ] != "groupParts" && history[ h ] != "tweak" )
                types += ( types.IsNULLOrEmpty() ? "" : ", " ) + history[ h ];
        m_report.AddApproximation( SourceName, shape.GetPath(), "the mesh stores no geometry of its own: the geometry of the shape " + m_scene.GetNode( (UInt32) geometry ).GetName() + " at the start of its history is converted" +
                                   ( types.IsNULLOrEmpty() ? CORE::CString::Empty : ", and the history nodes of the types " + types + " are not evaluated" ) );
    }

    const UInt32 meshIndex = (UInt32) m_out.m_meshes.size();
    m_out.m_meshes.push_back( mesh );
    m_out.m_nodes[ assetNode ].mesh = (Int32) meshIndex;
    if ( skinCluster >= 0 )
        ReadSkin( (UInt32) skinCluster, assetNode, meshIndex, builder.GetSubMeshPoints(), shape.GetPath() );
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadSkin( UInt32 skinCluster, UInt32 assetNode, UInt32 meshIndex, const GUCEF::vector< GUCEF::vector< UInt32 > >& subMeshPoints, const CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_skins.Open( skinCluster ) )
    {
        m_report.AddWarning( SourceName, name, "the skin cluster has no joints connected: the mesh is not skinned" );
        return;
    }
    static const UInt32 MaxInfluences = 4;
    ASSETCONVERTER::CAssetSkin skin;
    skin.name = m_scene.GetNode( skinCluster ).GetName();
    GUCEF::vector< Int32 > skinJoint( m_skins.GetInfluenceCount(), -1 );
    UInt32 missingBinds = 0;
    for ( UInt32 i=0; i<m_skins.GetInfluenceCount(); ++i )
    {
        const Int32 mayaJoint = m_skins.GetInfluenceNode( i );
        if ( mayaJoint < 0 || m_nodeMap[ (size_t) mayaJoint ] < 0 )
            continue;
        MATH::TFloat32Matrix4D bind = MATH::TFloat32Matrix4D::Identity();
        if ( !m_skins.GetInverseBind( i, bind ) )
            ++missingBinds;
        skinJoint[ i ] = (Int32) skin.joints.size();
        skin.joints.push_back( (UInt32) m_nodeMap[ (size_t) mayaJoint ] );
        skin.inverseBindMatrices.push_back( bind );
    }
    if ( skin.joints.empty() )
    {
        m_report.AddWarning( SourceName, name, "none of the joints of the skin cluster is a joint of the scene: the mesh is not skinned" );
        return;
    }
    if ( missingBinds > 0 )
        m_report.AddApproximation( SourceName, name, CORE::UInt32ToString( missingBinds ) + " joints have no bind pose matrix: the identity is used" );

    // the root of the skeleton: a joint whose parent is no joint of the skin
    skin.skeletonRoot = -1;
    for ( size_t j=0; j<skin.joints.size() && skin.skeletonRoot < 0; ++j )
    {
        const Int32 parent = m_out.m_nodes[ skin.joints[ j ] ].parent;
        bool parentIsJoint = false;
        for ( size_t k=0; k<skin.joints.size(); ++k )
            parentIsJoint = parentIsJoint || (Int32) skin.joints[ k ] == parent;
        if ( !parentIsJoint )
            skin.skeletonRoot = (Int32) skin.joints[ j ];
    }

    ASSETCONVERTER::CAssetMesh& mesh = m_out.m_meshes[ meshIndex ];
    UInt32 truncated = 0;
    UInt32 unweighted = 0;
    for ( size_t s=0; s<mesh.subMeshes.size() && s<subMeshPoints.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        subMesh.m_influencesPerVertex = MaxInfluences;
        subMesh.m_joints.assign( (size_t) vertexCount * MaxInfluences, 0 );
        subMesh.m_weights.assign( (size_t) vertexCount * MaxInfluences, 0.0f );
        for ( UInt32 v=0; v<vertexCount && v<subMeshPoints[ s ].size(); ++v )
        {
            GUCEF::vector< UInt32 > influences;
            GUCEF::vector< Float32 > weights;
            m_skins.GetWeights( subMeshPoints[ s ][ v ], influences, weights );
            // only the influences of joints of the scene, the strongest first
            GUCEF::vector< UInt32 > joints;
            GUCEF::vector< Float32 > strengths;
            for ( size_t i=0; i<influences.size(); ++i )
            {
                if ( influences[ i ] >= skinJoint.size() || skinJoint[ influences[ i ] ] < 0 )
                    continue;
                size_t position = joints.size();
                while ( position > 0 && strengths[ position - 1 ] < weights[ i ] )
                    --position;
                joints.insert( joints.begin() + position, (UInt32) skinJoint[ influences[ i ] ] );
                strengths.insert( strengths.begin() + position, weights[ i ] );
            }
            if ( joints.size() > MaxInfluences )
            {
                ++truncated;
                joints.resize( MaxInfluences );
                strengths.resize( MaxInfluences );
            }
            Float32 total = 0.0f;
            for ( size_t i=0; i<strengths.size(); ++i )
                total += strengths[ i ];
            if ( joints.empty() || total <= 0.0f )
            {
                ++unweighted;
                subMesh.m_joints[ (size_t) v * MaxInfluences ] = 0;
                subMesh.m_weights[ (size_t) v * MaxInfluences ] = 1.0f;
                continue;
            }
            for ( size_t i=0; i<joints.size(); ++i )
            {
                subMesh.m_joints[ (size_t) v * MaxInfluences + i ] = joints[ i ];
                subMesh.m_weights[ (size_t) v * MaxInfluences + i ] = strengths[ i ] / total;
            }
        }
    }
    if ( truncated > 0 )
        m_report.AddApproximation( SourceName, name, CORE::UInt32ToString( truncated ) + " vertices have more than " + CORE::UInt32ToString( MaxInfluences ) + " influences: the strongest " + CORE::UInt32ToString( MaxInfluences ) + " are kept and the weights are normalised again" );
    if ( unweighted > 0 )
        m_report.AddApproximation( SourceName, name, CORE::UInt32ToString( unweighted ) + " vertices have no weights of a joint: they are bound to the first joint" );
    m_out.m_nodes[ assetNode ].skin = (Int32) m_out.m_skins.size();
    m_out.m_skins.push_back( skin );
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReadAnimation( UInt32 mayaNode, UInt32 assetNode )
{GUCEF_TRACE;

    static const char* const Keys[ 9 ] = { "tx", "ty", "tz", "rx", "ry", "rz", "sx", "sy", "sz" };
    const CMayaNode& node = m_scene.GetNode( mayaNode );
    CMayaAnimCurve curves[ 9 ];
    bool driven[ 9 ] = { false, false, false, false, false, false, false, false, false };
    bool any = false;
    bool smooth = false;
    bool infinity = false;
    for ( UInt32 k=0; k<9; ++k )
    {
        const Int32 curveNode = m_animation.FindCurveFor( mayaNode, Keys[ k ] );
        if ( curveNode >= 0 && m_animation.ReadCurve( (UInt32) curveNode, curves[ k ] ) )
        {
            driven[ k ] = true;
            any = true;
            smooth = smooth || curves[ k ].IsSmooth();
            infinity = infinity || curves[ k ].HasInfinity();
        }
    }
    if ( !any )
        return;
    if ( infinity )
        m_report.AddApproximation( SourceName, node.GetPath(), "an animation curve continues before its first key or after its last key (linear, cycle or oscillate): the value of the first or last key is held" );

    // the frames of the keys of every curve, and every whole frame between the first and the last when a curve is smooth
    GUCEF::set< Float64 > frames;
    Float64 first = 0.0;
    Float64 last = 0.0;
    bool started = false;
    for ( UInt32 k=0; k<9; ++k )
    {
        if ( !driven[ k ] )
            continue;
        for ( UInt32 key=0; key<curves[ k ].GetKeyCount(); ++key )
        {
            const Float64 frame = curves[ k ].GetFrame( key );
            frames.insert( frame );
            if ( !started || frame < first )
                first = frame;
            if ( !started || frame > last )
                last = frame;
            started = true;
        }
    }
    static const Float64 MaxFrames = 100000.0;
    if ( smooth )
    {
        if ( last - first > MaxFrames )
        {
            m_report.AddApproximation( SourceName, node.GetPath(), "the animation is longer than " + CORE::UInt32ToString( (UInt32) MaxFrames ) + " frames: the curves are sampled at their keys only" );
        }
        else
        {
            for ( Float64 frame = ceil( first ); frame <= last; frame += 1.0 )
                frames.insert( frame );
            m_report.AddApproximation( SourceName, node.GetPath(), "the tangents of the animation curves are approximated as flat, linear or Catmull-Rom segments and the curves are sampled at every frame" );
        }
    }

    Float64 translate[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 rotate[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 scale[ 3 ] = { 1.0, 1.0, 1.0 };
    CMayaTransformReader::ReadVector3( node, "t", "tx", "ty", "tz", translate );
    CMayaTransformReader::ReadVector3( node, "r", "rx", "ry", "rz", rotate );
    CMayaTransformReader::ReadVector3( node, "s", "sx", "sy", "sz", scale );

    ASSETCONVERTER::CTransformChannelBuilder keys;
    MATH::TFloat32Transform3D lastTransform;
    bool sheared = false;
    for ( GUCEF::set< Float64 >::const_iterator f = frames.begin(); f != frames.end(); ++f )
    {
        Float64* targets[ 9 ] = { &translate[ 0 ], &translate[ 1 ], &translate[ 2 ], &rotate[ 0 ], &rotate[ 1 ], &rotate[ 2 ], &scale[ 0 ], &scale[ 1 ], &scale[ 2 ] };
        for ( UInt32 k=0; k<9; ++k )
            if ( driven[ k ] )
                *targets[ k ] = curves[ k ].Evaluate( *f );
        MATH::TFloat32Transform3D transform;
        if ( !ASSETCONVERTER::CTransformChannelBuilder::FromMatrix( m_transforms.ReadMatrix( node, translate, rotate, scale ), transform ) )
            sheared = true;
        keys.AddKey( (Float32) ( *f / m_framesPerSecond ), transform );
        lastTransform = transform;
    }
    if ( keys.GetKeyCount() < 2 )
    {
        // a single key holds one value for ever: it is the transform of the node
        if ( 1 == keys.GetKeyCount() )
            m_out.m_nodes[ assetNode ].transform = lastTransform;
        return;
    }
    keys.AppendChannels( assetNode, m_clip );
    if ( sheared )
        m_report.AddApproximation( SourceName, node.GetPath(), "the animated transform has shear, a perspective part or a zero scale at some frames: the lengths of its axes are used as the scale and the rotation is left out" );
    if ( !m_hasFrames || first < m_firstFrame )
        m_firstFrame = first;
    if ( !m_hasFrames || last > m_lastFrame )
        m_lastFrame = last;
    m_hasFrames = true;
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::FinishAnimation( void )
{GUCEF_TRACE;

    // the curves that drive anything but the transform of a node
    for ( UInt32 n=0; n<m_scene.GetNodeCount(); ++n )
    {
        if ( !CMayaAnimationReader::IsCurveType( m_scene.GetNode( n ).GetType() ) )
            continue;
        const CMayaConnectionIndex::TIndexVector& from = m_connections.GetFrom( n );
        for ( size_t c=0; c<from.size(); ++c )
        {
            const CMayaConnection& connection = m_connections.Get( from[ c ] );
            const CORE::CString& key = connection.GetDestinationKey();
            const CMayaNode& target = m_scene.GetNode( (UInt32) connection.GetDestinationNode() );
            const bool isTransformKey = key.ByteSize() == 3 && ( 't' == key.C_String()[ 0 ] || 'r' == key.C_String()[ 0 ] || 's' == key.C_String()[ 0 ] ) &&
                                         ( 'x' == key.C_String()[ 1 ] || 'y' == key.C_String()[ 1 ] || 'z' == key.C_String()[ 1 ] );
            if ( !( isTransformKey && CMayaTransformReader::IsTransformType( target.GetType() ) ) )
                ++m_otherCurves;
        }
    }
    if ( m_otherCurves > 0 )
        m_report.AddSkipped( SourceName, m_vfsPath, CORE::UInt32ToString( m_otherCurves ) + " animation curves drive something other than the translation, rotation or scale of a node (visibility, blend shape weights, material values, ...): they are not converted" );
    if ( m_clip.channels.empty() )
        return;
    m_clip.name = m_out.m_name.IsNULLOrEmpty() ? CORE::CString( "maya" ) : m_out.m_name;
    m_clip.sampled = false;
    m_clip.frameRate = (Float32) m_framesPerSecond;
    m_clip.firstFrame = (Float32) m_firstFrame;
    m_clip.lastFrame = (Float32) m_lastFrame;
    m_clip.loop = false;
    m_out.m_animations.push_back( m_clip );
}

/*-------------------------------------------------------------------------*/

void
CMayaSceneBuilder::ReportUnconverted( void )
{GUCEF_TRACE;

    if ( m_skippedShared > 0 )
        m_report.AddInfo( SourceName, m_vfsPath, CORE::UInt32ToString( m_skippedShared ) + " nodes that every Maya scene has (the start up cameras) are not converted" );
    if ( m_intermediates > 0 )
        m_report.AddInfo( SourceName, m_vfsPath, CORE::UInt32ToString( m_intermediates ) + " intermediate shapes (the shapes that deformers read their input from) are not converted as shapes" );

    GUCEF::map< CORE::CString, UInt32 > counts;
    for ( UInt32 n=0; n<m_scene.GetNodeCount(); ++n )
    {
        const CMayaNode& node = m_scene.GetNode( n );
        if ( node.IsShared() || IsQuietType( node.GetType() ) )
            continue;
        ++counts[ node.GetType() ];
    }
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator c = counts.begin(); c != counts.end(); ++c )
    {
        const CORE::CString& type = (*c).first;
        CORE::CString reason = "the nodes of this type are not converted";
        if ( IsLightType( type ) )
            reason = "lights are not converted";
        else if ( type == "blendShape" )
            reason = "blend shapes are not converted";
        m_report.AddSkipped( SourceName, m_vfsPath, CORE::UInt32ToString( (*c).second ) + " nodes of the type \"" + type + "\": " + reason );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
