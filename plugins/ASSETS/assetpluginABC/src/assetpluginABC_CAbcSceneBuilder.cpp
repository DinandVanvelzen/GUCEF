/*
 *  assetpluginABC: CAbcSceneBuilder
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#include "AssetConverterLib_CPolygonMeshBuilder.h"
#define ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#endif /* ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H
#include "AssetConverterLib_CTransformChannelBuilder.h"
#define ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H
#endif /* ASSETCONVERTERLIB_CTRANSFORMCHANNELBUILDER_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H
#include "assetpluginABC_CAbcMeshReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCFACESETREADER_H
#include "assetpluginABC_CAbcFaceSetReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCFACESETREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCFACESETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCXFORMREADER_H
#include "assetpluginABC_CAbcXformReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCXFORMREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCXFORMREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCAMERAREADER_H
#include "assetpluginABC_CAbcCameraReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCAMERAREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCAMERAREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCPOINTSREADER_H
#include "assetpluginABC_CAbcPointsReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCPOINTSREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCPOINTSREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCURVESREADER_H
#include "assetpluginABC_CAbcCurvesReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCURVESREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCURVESREADER_H ? */

#include "assetpluginABC_CAbcSceneBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "alembic";

// one morph target is three numbers per vertex: the number of numbers of all targets together is limited
static const UInt64 MaxMorphNumbers = 33554432;
static const UInt32 MaxMorphTargets = 1024;
static const UInt32 MaxExtraNumbers = 786432;

/*-------------------------------------------------------------------------*/

CAbcSceneBuilder::CAbcSceneBuilder( const CAbcArchive& archive                   ,
                                    const CORE::CString& vfsPath                 ,
                                    ASSETCONVERTER::CAssetScene& scene           ,
                                    ASSETCONVERTER::CConversionReport& report    )
    : m_archive( archive )
    , m_vfsPath( vfsPath )
    , m_scene( scene )
    , m_report( report )
    , m_animation()
    , m_firstTime( 0.0f )
    , m_lastTime( 0.0f )
    , m_frameRate( 0.0f )
    , m_hasTimes( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcSceneBuilder::~CAbcSceneBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcSceneBuilder::Build( void )
{GUCEF_TRACE;

    ReadFacts();
    if ( m_archive.GetObjectCount() > 0 )
    {
        const CAbcObject& top = m_archive.GetObject( 0 );
        for ( size_t c=0; c<top.GetChildren().size(); ++c )
            ReadObject( top.GetChildren()[ c ], -1 );
    }
    FinishAnimation();

    m_report.AddInfo( SourceName, m_vfsPath, "read " + CORE::UInt32ToString( (UInt32) m_scene.m_nodes.size() ) + " nodes, " + CORE::UInt32ToString( (UInt32) m_scene.m_meshes.size() ) + " meshes, " +
                      CORE::UInt32ToString( (UInt32) m_scene.m_materials.size() ) + " materials, " + CORE::UInt32ToString( (UInt32) m_scene.m_cameras.size() ) + " cameras and " +
                      CORE::UInt32ToString( (UInt32) m_scene.m_animations.size() ) + " animations" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadFacts( void )
{GUCEF_TRACE;

    if ( m_scene.m_provenance.sourceFormat.IsNULLOrEmpty() )
        m_scene.m_provenance.sourceFormat = "abc";
    if ( m_scene.m_name.IsNULLOrEmpty() )
        m_scene.m_name = ASSETCONVERTER::CVfsPaths::StemOf( m_vfsPath );

    // right is +X, up is +Y and the camera looks along -Z
    m_scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Y, MATH::SIGNEDAXIS_NEGATIVE_Z, 1.0f );
    m_report.AddApproximation( SourceName, m_vfsPath, "the archive does not state the unit of its lengths: one unit is taken as one metre" );

    CORE::CDataNode* facts = m_scene.m_extras.AddChild( "alembic", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "libraryVersion", m_archive.GetLibraryVersion() );
    facts->SetAttribute( "objects", m_archive.GetObjectCount() );
    CORE::CDataNode* meta = facts->AddChild( "metaData", GUCEF_DATATYPE_OBJECT );
    m_archive.GetMetaData().CopyTo( *meta );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CAbcSceneBuilder::GetNodeFacts( UInt32 node )
{GUCEF_TRACE;

    CORE::CDataNode& extras = m_scene.m_nodes[ node ].extras;
    CORE::CDataNode* facts = extras.FindChild( "alembic" );
    return GUCEF_NULL != facts ? facts : extras.AddChild( "alembic", GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::NoteTimes( const CAbcTimeSampling& sampling, UInt64 sampleCount )
{GUCEF_TRACE;

    if ( 0 == sampleCount )
        return;
    const Float32 first = (Float32) sampling.GetSampleTime( 0 );
    const Float32 last = (Float32) sampling.GetSampleTime( sampleCount - 1 );
    if ( !m_hasTimes )
    {
        m_firstTime = first;
        m_lastTime = last;
        m_hasTimes = true;
    }
    else
    {
        if ( first < m_firstTime )
            m_firstTime = first;
        if ( last > m_lastTime )
            m_lastTime = last;
    }
    if ( m_frameRate <= 0.0f && sampling.IsUniform() && sampling.GetTimePerCycle() > 0.0 )
        m_frameRate = (Float32) ( 1.0 / sampling.GetTimePerCycle() );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadObject( UInt32 object, Int32 parentNode )
{GUCEF_TRACE;

    const CAbcObject& source = m_archive.GetObject( object );
    // the face sets belong to the shape that holds them
    if ( source.IsSchema( "AbcGeom_FaceSet" ) )
        return;

    const UInt32 node = m_scene.AddNode( source.GetName(), parentNode );
    ReadVisibility( object, node );

    if ( source.IsSchema( "AbcGeom_Xform" ) )
        ReadXform( object, node );
    else if ( source.IsSchema( "AbcGeom_PolyMesh" ) )
        ReadMesh( object, node, false );
    else if ( source.IsSchema( "AbcGeom_SubD" ) )
        ReadMesh( object, node, true );
    else if ( source.IsSchema( "AbcGeom_Camera" ) )
        ReadCamera( object, node );
    else if ( source.IsSchema( "AbcGeom_Points" ) )
        ReadPoints( object, node );
    else if ( source.IsSchema( "AbcGeom_Curves" ) )
        ReadCurves( object, node );
    else if ( !source.GetSchema().IsNULLOrEmpty() )
        m_report.AddSkipped( SourceName, source.GetFullName(), "the object of the schema \"" + source.GetSchema() + "\" is not converted: it becomes an empty node" );

    for ( size_t c=0; c<source.GetChildren().size(); ++c )
        ReadObject( source.GetChildren()[ c ], (Int32) node );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadVisibility( UInt32 object, UInt32 node )
{GUCEF_TRACE;

    // the property "visible" holds -1 (deferred to the parent), 0 (hidden) or 1 (visible)
    CAbcCompound properties;
    CORE::CString error;
    if ( !m_archive.OpenProperties( object, properties, error ) )
        return;
    const Int32 index = properties.Find( "visible" );
    if ( index < 0 )
        return;
    const UInt64 samples = properties.GetHeader( (UInt32) index ).GetSampleCount();
    bool hidden = false;
    bool changes = false;
    for ( UInt64 s=0; s<samples && s<4096; ++s )
    {
        GUCEF::vector< Float64 > values;
        if ( !properties.ReadNumbers( (UInt32) index, s, values ) || values.empty() )
            return;
        const bool sampleHidden = 0.0 == values[ 0 ];
        if ( 0 == s )
            hidden = sampleHidden;
        else if ( sampleHidden != hidden )
            changes = true;
    }
    if ( hidden )
    {
        GetNodeFacts( node )->SetAttribute( "visible", false );
        m_report.AddWarning( SourceName, m_archive.GetObject( object ).GetFullName(), "the object is hidden in the first sample: it is converted, and the node extras say it is hidden" );
    }
    if ( changes )
        m_report.AddSkipped( SourceName, m_archive.GetObject( object ).GetFullName(), "the visibility of the object changes over time: the animation of the visibility is not converted" );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadXform( UInt32 object, UInt32 node )
{GUCEF_TRACE;

    const CORE::CString& fullName = m_archive.GetObject( object ).GetFullName();
    CAbcXformReader reader;
    CORE::CString error;
    if ( !reader.Open( m_archive, object, error ) )
    {
        m_report.AddWarning( SourceName, fullName, "the transform is not read: " + error );
        return;
    }
    if ( reader.GetUnknownOperationCount() > 0 )
    {
        m_report.AddWarning( SourceName, fullName, "the transform has operations of an unknown type: the transform is left as the identity" );
        return;
    }
    if ( !reader.GetInheritsTransform() )
        m_report.AddApproximation( SourceName, fullName, "the object does not inherit the transform of its parent: the transform is applied on top of the one of the parent" );

    MATH::TFloat64Matrix4D matrix;
    MATH::TFloat32Transform3D transform;
    if ( !reader.ReadMatrix( 0, matrix ) )
    {
        m_report.AddWarning( SourceName, fullName, "the values of the transform do not fit its operations: the transform is left as the identity" );
        return;
    }
    bool sheared = !ASSETCONVERTER::CTransformChannelBuilder::FromMatrix( matrix, transform );
    m_scene.m_nodes[ node ].transform = transform;

    const UInt64 samples = reader.GetSampleCount();
    if ( !reader.IsConstant() && samples > 1 )
    {
        ASSETCONVERTER::CTransformChannelBuilder keys;
        for ( UInt64 s=0; s<samples; ++s )
        {
            if ( !reader.ReadMatrix( s, matrix ) )
                break;
            if ( !ASSETCONVERTER::CTransformChannelBuilder::FromMatrix( matrix, transform ) )
                sheared = true;
            keys.AddKey( (Float32) reader.GetTimeSampling().GetSampleTime( s ), transform );
        }
        if ( keys.GetKeyCount() > 1 )
        {
            keys.AppendChannels( node, m_animation );
            NoteTimes( reader.GetTimeSampling(), samples );
        }
    }
    if ( sheared )
        m_report.AddApproximation( SourceName, fullName, "the transform has shear, a perspective part or a zero scale: the lengths of its axes are used as the scale and the rotation is left out" );
}

/*-------------------------------------------------------------------------*/

Int32
CAbcSceneBuilder::FindOrAddMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t m=0; m<m_scene.m_materials.size(); ++m )
        if ( m_scene.m_materials[ m ].m_name == name )
            return (Int32) m;

    ASSETCONVERTER::CAssetMaterial material;
    material.m_name = name;
    m_scene.m_materials.push_back( material );
    m_report.AddApproximation( SourceName, name, "an Alembic archive holds no material data: the face set \"" + name + "\" becomes a material with default values, named like the face set" );
    return (Int32) ( m_scene.m_materials.size() - 1 );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadMesh( UInt32 object, UInt32 node, bool isSubD )
{GUCEF_TRACE;

    const CAbcObject& source = m_archive.GetObject( object );
    const CORE::CString& fullName = source.GetFullName();
    CAbcMeshReader reader;
    CORE::CString error;
    if ( !reader.Open( m_archive, object, isSubD, error ) )
    {
        m_report.AddWarning( SourceName, fullName, "the geometry is not read: " + error );
        return;
    }

    GUCEF::vector< UInt32 > faceCounts;
    GUCEF::vector< UInt32 > cornerPoints;
    ASSETCONVERTER::CPolygonMeshBuilder builder;
    if ( !reader.ReadTopology( 0, faceCounts, cornerPoints ) || !reader.Prepare( 0, builder ) )
    {
        m_report.AddWarning( SourceName, fullName, "the first sample of the geometry cannot be read: the geometry is left out" );
        return;
    }

    // the face sets that are children of the shape give the materials
    ASSETCONVERTER::CPolygonMeshBuilder::TInt32Vector faceMaterials( faceCounts.size(), -1 );
    bool hasSets = false;
    for ( size_t c=0; c<source.GetChildren().size(); ++c )
    {
        const UInt32 child = source.GetChildren()[ c ];
        const CAbcObject& childObject = m_archive.GetObject( child );
        if ( !childObject.IsSchema( "AbcGeom_FaceSet" ) )
            continue;
        CAbcFaceSetReader sets;
        GUCEF::vector< UInt32 > faces;
        UInt64 sampleCount = 0;
        if ( !sets.Read( m_archive, child, faces, sampleCount, error ) )
        {
            m_report.AddWarning( SourceName, childObject.GetFullName(), "the face set is not read: " + error );
            continue;
        }
        if ( sampleCount > 1 )
            m_report.AddSkipped( SourceName, childObject.GetFullName(), "the faces of the face set change over time: the first sample is used" );
        const Int32 material = FindOrAddMaterial( childObject.GetName() );
        UInt32 overlaps = 0;
        UInt32 outside = 0;
        for ( size_t f=0; f<faces.size(); ++f )
        {
            if ( faces[ f ] >= faceMaterials.size() )
                ++outside;
            else if ( faceMaterials[ faces[ f ] ] >= 0 )
                ++overlaps;
            else
                faceMaterials[ faces[ f ] ] = material;
        }
        if ( overlaps > 0 )
            m_report.AddApproximation( SourceName, childObject.GetFullName(), CORE::UInt32ToString( overlaps ) + " faces of the face set are in an earlier face set as well: a face has one material, the first face set wins" );
        if ( outside > 0 )
            m_report.AddWarning( SourceName, childObject.GetFullName(), CORE::UInt32ToString( outside ) + " faces of the face set are not faces of the shape: they are left out" );
        hasSets = true;
    }
    if ( hasSets )
        builder.SetFaceMaterials( faceMaterials );

    ASSETCONVERTER::CAssetMesh mesh;
    if ( !builder.Build( source.GetName(), mesh ) )
    {
        m_report.AddWarning( SourceName, fullName, "the geometry has no triangles: it is left out" );
        return;
    }
    for ( size_t p=0; p<builder.GetProblems().size(); ++p )
        m_report.AddWarning( SourceName, fullName, builder.GetProblems()[ p ] );

    if ( isSubD )
    {
        GetNodeFacts( node )->SetAttribute( "subdivisionScheme", reader.GetSubdivisionScheme() );
        m_report.AddApproximation( SourceName, fullName, "the surface is a subdivision surface of the scheme \"" + reader.GetSubdivisionScheme() + "\": its control cage is converted as a polygon mesh, and the surface is not subdivided" );
        if ( reader.HasCreases() )
            m_report.AddSkipped( SourceName, fullName, "the creases and corners of the subdivision surface are not converted" );
        if ( reader.HasHoles() )
            m_report.AddSkipped( SourceName, fullName, "the holes of the subdivision surface are not converted: its faces are in the mesh" );
    }
    if ( !reader.GetUnusedParameters().empty() )
    {
        CORE::CString names;
        for ( size_t u=0; u<reader.GetUnusedParameters().size(); ++u )
            names += ( 0 == u ? "" : ", " ) + reader.GetUnusedParameters()[ u ];
        m_report.AddSkipped( SourceName, fullName, "the geometry parameters " + names + " are not converted: they are no normals, texture coordinates or colours" );
    }

    if ( reader.GetSampleCount() > 1 && !reader.ArePositionsConstant() )
    {
        GUCEF::vector< Float32 > basePositions;
        reader.ReadPositions( 0, basePositions );
        ReadMorphSamples( reader, mesh, builder.GetSubMeshPoints(), basePositions, faceCounts, cornerPoints, node, source.GetName() );
        NoteTimes( reader.GetTimeSampling(), reader.GetSampleCount() );
    }
    else if ( reader.GetSampleCount() > 1 && !reader.IsTopologyConstant() )
    {
        m_report.AddApproximation( SourceName, fullName, "the faces change over time: the first sample is converted" );
    }

    m_scene.m_nodes[ node ].mesh = (Int32) m_scene.m_meshes.size();
    m_scene.m_meshes.push_back( mesh );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadMorphSamples( const CAbcMeshReader& reader, ASSETCONVERTER::CAssetMesh& mesh, const GUCEF::vector< GUCEF::vector< UInt32 > >& submeshPoints, const GUCEF::vector< Float32 >& basePositions, const GUCEF::vector< UInt32 >& faceCounts, const GUCEF::vector< UInt32 >& cornerPoints, UInt32 node, const CORE::CString& name )
{GUCEF_TRACE;

    // every sample after the first becomes a morph target with the positions of the sample as the offsets from the first, and the
    // animation is a weight that is 1 on the key of its sample: between two keys the weights blend the two samples
    const UInt64 sampleCount = reader.GetSampleCount();
    UInt64 vertexNumbers = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        vertexNumbers += 3 * (UInt64) mesh.subMeshes[ s ].GetVertexCount();
    if ( 0 == vertexNumbers )
        vertexNumbers = 1;
    UInt64 allowed = MaxMorphNumbers / vertexNumbers;
    if ( allowed > MaxMorphTargets )
        allowed = MaxMorphTargets;
    if ( allowed < 1 )
        allowed = 1;

    UInt32 targets = 0;
    bool topologyChanged = false;
    for ( UInt64 s=1; s<sampleCount && targets < allowed; ++s )
    {
        GUCEF::vector< Float32 > positions;
        if ( !reader.ReadPositions( s, positions ) )
            break;
        if ( positions.size() != basePositions.size() )
        {
            topologyChanged = true;
            break;
        }
        if ( !reader.IsTopologyConstant() )
        {
            GUCEF::vector< UInt32 > counts;
            GUCEF::vector< UInt32 > corners;
            if ( !reader.ReadTopology( s, counts, corners ) || counts != faceCounts || corners != cornerPoints )
            {
                topologyChanged = true;
                break;
            }
        }
        for ( size_t sm=0; sm<mesh.subMeshes.size() && sm<submeshPoints.size(); ++sm )
        {
            ASSETCONVERTER::CAssetMorphTarget target;
            target.name = "sample" + CORE::UInt32ToString( (UInt32) s );
            const GUCEF::vector< UInt32 >& points = submeshPoints[ sm ];
            target.positionDeltas.resize( points.size() * 3 );
            for ( size_t v=0; v<points.size(); ++v )
                for ( UInt32 c=0; c<3; ++c )
                    target.positionDeltas[ v * 3 + c ] = positions[ points[ v ] * 3 + c ] - basePositions[ points[ v ] * 3 + c ];
            mesh.subMeshes[ sm ].m_morphTargets.push_back( target );
        }
        ++targets;
    }
    if ( topologyChanged )
        m_report.AddApproximation( SourceName, name, "the number of points or the faces change at sample " + CORE::UInt32ToString( targets + 1 ) + ": the samples from there on are not converted" );
    else if ( (UInt64) targets + 1 < sampleCount )
        m_report.AddApproximation( SourceName, name, "the vertex animation has " + CORE::UInt32ToString( (UInt32) sampleCount ) + " samples: only the first " + CORE::UInt32ToString( targets + 1 ) + " are converted, to keep the morph targets within the memory limit" );
    m_report.AddApproximation( SourceName, name, "the vertex animation becomes morph targets: the normals, texture coordinates and colours of the first sample are used for every sample" );
    if ( 0 == targets )
        return;

    ASSETCONVERTER::CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = ASSETCONVERTER::ANIMATIONPATH_WEIGHTS;
    channel.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;
    for ( UInt32 key=0; key<=targets; ++key )
    {
        channel.times.push_back( (Float32) reader.GetTimeSampling().GetSampleTime( key ) );
        for ( UInt32 t=0; t<targets; ++t )
            channel.values.push_back( key == t + 1 ? 1.0f : 0.0f );
    }
    m_animation.channels.push_back( channel );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadCamera( UInt32 object, UInt32 node )
{GUCEF_TRACE;

    const CAbcObject& source = m_archive.GetObject( object );
    CAbcCameraReader reader;
    CORE::CString error;
    ASSETCONVERTER::CAssetCamera camera;
    if ( !reader.Open( m_archive, object, error ) || !reader.ReadCamera( 0, camera ) )
    {
        m_report.AddWarning( SourceName, source.GetFullName(), "the camera is not read: " + error );
        return;
    }
    camera.name = source.GetName();
    if ( reader.GetSampleCount() > 1 )
        m_report.AddSkipped( SourceName, source.GetFullName(), "the camera has " + CORE::UInt32ToString( (UInt32) reader.GetSampleCount() ) + " samples: the lens values of the first are converted, the animation of the transform of the camera is converted" );
    if ( reader.HasFilmBackOperations() )
        m_report.AddSkipped( SourceName, source.GetFullName(), "the film back operations of the camera are not applied" );
    m_scene.m_nodes[ node ].camera = (Int32) m_scene.m_cameras.size();
    m_scene.m_cameras.push_back( camera );
}

/*-------------------------------------------------------------------------*/

static bool
AddNumbers( CORE::CDataNode& parent, const char* name, const GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    CORE::CDataNode* array = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    const size_t count = values.size() < MaxExtraNumbers ? values.size() : MaxExtraNumbers;
    for ( size_t v=0; v<count; ++v )
        array->AddValueAsChild( CORE::CVariant( values[ v ] ) );
    return count == values.size();
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadPoints( UInt32 object, UInt32 node )
{GUCEF_TRACE;

    const CAbcObject& source = m_archive.GetObject( object );
    CAbcPointsReader reader;
    CORE::CString error;
    GUCEF::vector< Float32 > positions;
    UInt64 samples = 0;
    if ( !reader.Read( m_archive, object, positions, samples, error ) )
    {
        m_report.AddWarning( SourceName, source.GetFullName(), "the points are not read: " + error );
        return;
    }
    CORE::CDataNode* points = GetNodeFacts( node )->AddChild( "points", GUCEF_DATATYPE_OBJECT );
    points->SetAttribute( "count", (UInt32) ( positions.size() / 3 ) );
    const bool whole = AddNumbers( *points, "positions", positions );
    m_report.AddApproximation( SourceName, source.GetFullName(), "the " + CORE::UInt32ToString( (UInt32) ( positions.size() / 3 ) ) + " points have no counterpart in the model: they are kept as extras of the node" +
                               ( whole ? CORE::CString::Empty : ", cut after " + CORE::UInt32ToString( MaxExtraNumbers / 3 ) + " points" ) );
    if ( samples > 1 )
        m_report.AddSkipped( SourceName, source.GetFullName(), "the points have " + CORE::UInt32ToString( (UInt32) samples ) + " samples: the first is converted" );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::ReadCurves( UInt32 object, UInt32 node )
{GUCEF_TRACE;

    const CAbcObject& source = m_archive.GetObject( object );
    CAbcCurvesReader reader;
    CORE::CString error;
    if ( !reader.Read( m_archive, object, error ) )
    {
        m_report.AddWarning( SourceName, source.GetFullName(), "the curves are not read: " + error );
        return;
    }
    CORE::CDataNode* curves = GetNodeFacts( node )->AddChild( "curves", GUCEF_DATATYPE_OBJECT );
    curves->SetAttribute( "count", (UInt32) reader.GetPointCounts().size() );
    curves->SetAttribute( "type", reader.GetTypeName() );
    curves->SetAttribute( "basis", reader.GetBasisName() );
    curves->SetAttribute( "periodic", reader.IsPeriodic() );
    CORE::CDataNode* counts = curves->AddChild( "pointCounts", GUCEF_DATATYPE_ARRAY );
    for ( size_t c=0; c<reader.GetPointCounts().size(); ++c )
        counts->AddValueAsChild( CORE::CVariant( reader.GetPointCounts()[ c ] ) );
    const bool whole = AddNumbers( *curves, "positions", reader.GetPositions() );
    m_report.AddApproximation( SourceName, source.GetFullName(), "the " + CORE::UInt32ToString( (UInt32) reader.GetPointCounts().size() ) + " curves have no counterpart in the model: they are kept as extras of the node" +
                               ( whole ? CORE::CString::Empty : ", cut after " + CORE::UInt32ToString( MaxExtraNumbers / 3 ) + " points" ) );
    if ( reader.GetSampleCount() > 1 )
        m_report.AddSkipped( SourceName, source.GetFullName(), "the curves have " + CORE::UInt32ToString( (UInt32) reader.GetSampleCount() ) + " samples: the first is converted" );
}

/*-------------------------------------------------------------------------*/

void
CAbcSceneBuilder::FinishAnimation( void )
{GUCEF_TRACE;

    if ( m_animation.channels.empty() )
        return;
    const Float32 rate = m_frameRate > 0.0f ? m_frameRate : 24.0f;
    m_animation.name = m_scene.m_name.IsNULLOrEmpty() ? CORE::CString( "alembic" ) : m_scene.m_name;
    m_animation.sampled = false;
    m_animation.frameRate = rate;
    m_animation.firstFrame = m_firstTime * rate;
    m_animation.lastFrame = m_lastTime * rate;
    m_animation.loop = false;
    m_scene.m_animations.push_back( m_animation );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
