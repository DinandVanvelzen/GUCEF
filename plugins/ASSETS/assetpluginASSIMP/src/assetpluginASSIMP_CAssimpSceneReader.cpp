/*
 *  assetpluginASSIMP: CAssimpSceneReader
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

#include <assimp/Importer.hpp>
#include <assimp/importerdesc.h>
#include <assimp/postprocess.h>
#include <assimp/version.h>

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_DIRECTIONS_H
#include "gucefMATH_directions.h"
#define GUCEF_MATH_DIRECTIONS_H
#endif /* GUCEF_MATH_DIRECTIONS_H ? */

#ifndef GUCEF_MATH_CTPOLYNOMIALSOLVER_H
#include "gucefMATH_CTPolynomialSolver.h"
#define GUCEF_MATH_CTPOLYNOMIALSOLVER_H
#endif /* GUCEF_MATH_CTPOLYNOMIALSOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#include "assetpluginASSIMP_CAssimpConversions.h"
#include "assetpluginASSIMP_CAssimpVfsIOSystem.h"
#include "assetpluginASSIMP_CAssimpMaterialReader.h"
#include "assetpluginASSIMP_CAssimpAnimationReader.h"
#include "assetpluginASSIMP_CAssimpSceneReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "assimp";

/** The light that has fallen to this part of its strength is out of reach: 1/256 */
static const Float64 RangeCutoff = 256.0;

/*-------------------------------------------------------------------------*/

/** The rotation of a node of the model that turns the forward and up axes of the scene to a direction and an up hint of the source; false when it is none */
static bool
TurnTo( const MATH::CCoordinateSystem& system, const aiVector3D& direction, const aiVector3D& up, MATH::TFloat32Quaternion& turn )
{
    MATH::TFloat32DirectionVector3D forward;
    if ( !MATH::TFloat32DirectionVector3D::TryCreate( CAssimpConversions::ToVector( direction ), forward ) )
        return false;
    turn = MATH::TFloat32Quaternion::LookRotation( forward, CAssimpConversions::ToVector( up ), system );
    return fabs( turn.w ) < 1.0f - 1e-6f;
}

/*-------------------------------------------------------------------------*/

/** The distance at which the attenuation c + l d + q d^2 of assimp reaches the cutoff: 0 (no range) when the light does not fade */
static Float32
RangeOfAttenuation( Float32 constant, Float32 linear, Float32 quadratic )
{
    if ( linear <= 0.0f && quadratic <= 0.0f )
        return 0.0f;
    Float64 roots[ 2 ] = { 0.0, 0.0 };
    const UInt32 count = MATH::CTPolynomialSolver< Float64 >::SolveQuadratic( (Float64) quadratic, (Float64) linear, (Float64) constant - RangeCutoff, roots );
    Float64 best = 0.0;
    for ( UInt32 r=0; r<count; ++r )
        if ( roots[ r ] > 0.0 && ( 0.0 == best || roots[ r ] < best ) )
            best = roots[ r ];
    return (Float32) best;
}

/*-------------------------------------------------------------------------*/

CAssimpSceneReader::CAssimpSceneReader( const CORE::CString& vfsPath                ,
                                        ASSETCONVERTER::CAssetPackContext& context  ,
                                        ASSETCONVERTER::CAssetScene& scene          ,
                                        ASSETCONVERTER::CConversionReport& report   )
    : m_vfsPath( vfsPath )
    , m_context( context )
    , m_scene( scene )
    , m_report( report )
    , m_nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpSceneReader::~CAssimpSceneReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssimpSceneReader::Read( void )
{GUCEF_TRACE;

    Assimp::Importer importer;

    // assimp owns the file system and deletes it with the importer; the opened files are read before that
    CAssimpVfsIOSystem* files = new CAssimpVfsIOSystem();
    importer.SetIOHandler( files );

    const unsigned int flags = aiProcess_Triangulate | aiProcess_JoinIdenticalVertices | aiProcess_GenSmoothNormals |
                               aiProcess_SortByPType | aiProcess_GenUVCoords | aiProcess_ValidateDataStructure |
                               aiProcess_PopulateArmatureData;
    const aiScene* source = importer.ReadFile( m_vfsPath.C_String(), flags );
    if ( GUCEF_NULL == source || GUCEF_NULL == source->mRootNode )
    {
        const CORE::CString reason( importer.GetErrorString() );
        m_report.AddError( SourceName, m_vfsPath, reason.IsNULLOrEmpty() ? CORE::CString( "assimp cannot read the file" ) : reason );
        return false;
    }
    if ( 0 != ( source->mFlags & AI_SCENE_FLAGS_VALIDATION_WARNING ) )
        m_report.AddWarning( SourceName, m_vfsPath, "assimp found problems in the data of the file: " + CORE::CString( importer.GetErrorString() ) );

    // the importer of assimp that read the file
    CORE::CString importerName;
    const size_t importerIndex = importer.GetImporterIndex( ( "." + ASSETCONVERTER::CVfsPaths::ExtensionOf( m_vfsPath ) ).C_String() );
    if ( importerIndex != (size_t) -1 && GUCEF_NULL != importer.GetImporterInfo( importerIndex ) )
        importerName = CORE::CString( importer.GetImporterInfo( importerIndex )->mName );
    ReadFacts( *source, importerName );

    // the nodes first: lights, cameras, bones and animation channels refer to them
    ReadNode( *source->mRootNode, -1 );

    CAssimpMaterialReader materials( *source, m_vfsPath, m_context, m_scene, m_report );
    materials.ReadMaterials();

    CAssimpMeshReader meshes( *source, m_nodes, m_scene, m_report );
    ReadMeshes( *source->mRootNode, meshes );
    ReadLights( *source );
    ReadCameras( *source );

    CAssimpAnimationReader animations( *source, m_nodes, m_scene, m_report );
    animations.ReadAnimations();

    // the files next to the model that assimp opened: material libraries, animation files and the like
    const CORE::CString model = CAssimpVfsIOSystem::ResolveFile( m_vfsPath.C_String() );
    const CORE::CString::StringVector& opened = files->GetOpenedFiles();
    for ( size_t f=0; f<opened.size(); ++f )
    {
        if ( opened[ f ] == model )
            continue;
        m_scene.AddDependency( opened[ f ] );
        m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, opened[ f ], CORE::CString::Empty );
    }

    m_report.AddInfo( SourceName, m_vfsPath, "read " + CORE::UInt32ToString( (UInt32) m_scene.m_nodes.size() ) + " nodes, " + CORE::UInt32ToString( (UInt32) m_scene.m_meshes.size() ) + " meshes, " +
                      CORE::UInt32ToString( (UInt32) m_scene.m_materials.size() ) + " materials, " + CORE::UInt32ToString( (UInt32) m_scene.m_animations.size() ) + " animations" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssimpSceneReader::ReadFacts( const aiScene& source, const CORE::CString& importerName )
{GUCEF_TRACE;

    if ( m_scene.m_provenance.sourceFormat.IsNULLOrEmpty() )
        m_scene.m_provenance.sourceFormat = ASSETCONVERTER::CVfsPaths::ExtensionOf( m_vfsPath );
    m_scene.m_name = source.mName.length > 0 ? CAssimpConversions::ToString( source.mName ) : ASSETCONVERTER::CVfsPaths::StemOf( m_vfsPath );
    m_scene.m_normalMapConvention = ASSETCONVERTER::NORMALMAPCONVENTION_OPENGL;

    // Y up, right handed, metres: what glTF has
    m_scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Y, MATH::SIGNEDAXIS_NEGATIVE_Z, 1.0 );
    m_report.AddInfo( SourceName, m_vfsPath, "the format does not state its axes and unit: Y up, right handed, metres is assumed" );

    CORE::CDataNode* facts = m_scene.m_extras.AddChild( "assimp", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "version", CORE::UInt32ToString( aiGetVersionMajor() ) + "." + CORE::UInt32ToString( aiGetVersionMinor() ) + "." + CORE::UInt32ToString( aiGetVersionPatch() ) );
    facts->SetAttribute( "importer", importerName );
    if ( GUCEF_NULL != source.mMetaData )
        ReadMetaData( *source.mMetaData, *facts->AddChild( "metaData", GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

void
CAssimpSceneReader::ReadMetaData( const aiMetadata& source, CORE::CDataNode& node )
{GUCEF_TRACE;

    for ( unsigned int p=0; p<source.mNumProperties; ++p )
    {
        const CORE::CString key = CAssimpConversions::ToString( source.mKeys[ p ] );
        if ( key.IsNULLOrEmpty() )
            continue;
        const aiMetadataEntry& entry = source.mValues[ p ];
        switch ( entry.mType )
        {
            case AI_BOOL : node.SetAttribute( key, *static_cast< const bool* >( entry.mData ) ); break;
            case AI_INT32 : node.SetAttribute( key, (Int64) *static_cast< const Int32* >( entry.mData ) ); break;
            case AI_UINT32 : node.SetAttribute( key, (Int64) *static_cast< const UInt32* >( entry.mData ) ); break;
            case AI_INT64 : node.SetAttribute( key, (Int64) *static_cast< const Int64* >( entry.mData ) ); break;
            case AI_UINT64 : node.SetAttribute( key, (Int64) *static_cast< const UInt64* >( entry.mData ) ); break;
            case AI_FLOAT : node.SetAttribute( key, (Float32) *static_cast< const float* >( entry.mData ) ); break;
            case AI_DOUBLE : node.SetAttribute( key, (Float32) *static_cast< const double* >( entry.mData ) ); break;
            case AI_AISTRING : node.SetAttribute( key, CAssimpConversions::ToString( *static_cast< const aiString* >( entry.mData ) ) ); break;
            case AI_AIVECTOR3D :
            {
                const aiVector3D& vector = *static_cast< const aiVector3D* >( entry.mData );
                CORE::CDataNode::TVariantVector values;
                values.push_back( CORE::CVariant( (Float32) vector.x ) );
                values.push_back( CORE::CVariant( (Float32) vector.y ) );
                values.push_back( CORE::CVariant( (Float32) vector.z ) );
                node.SetValuesOfChildByName( key, values );
                break;
            }
            case AI_AIMETADATA : ReadMetaData( *static_cast< const aiMetadata* >( entry.mData ), *node.AddChild( key, GUCEF_DATATYPE_OBJECT ) ); break;
            default : break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpSceneReader::ReadNode( const aiNode& node, Int32 parent )
{GUCEF_TRACE;

    const UInt32 index = m_scene.AddNode( CAssimpConversions::ToString( node.mName ), parent );
    m_nodes.Add( &node, index );

    MATH::TFloat32Transform3D transform;
    if ( MATH::TFloat32Transform3D::FromMatrix( CAssimpConversions::ToMatrix( node.mTransformation ), transform ) )
        m_scene.m_nodes[ index ].transform = transform;
    else
        m_report.AddWarning( SourceName, CAssimpConversions::ToString( node.mName ), "the transform of the node is not a transform of position, rotation and scale: the node stays at the origin" );

    if ( GUCEF_NULL != node.mMetaData )
        ReadMetaData( *node.mMetaData, *m_scene.m_nodes[ index ].extras.AddChild( "assimp", GUCEF_DATATYPE_OBJECT ) );

    for ( unsigned int c=0; c<node.mNumChildren; ++c )
        ReadNode( *node.mChildren[ c ], (Int32) index );
}

/*-------------------------------------------------------------------------*/

void
CAssimpSceneReader::ReadMeshes( const aiNode& node, CAssimpMeshReader& meshes )
{GUCEF_TRACE;

    const Int32 index = m_nodes.FindByNode( &node );
    if ( index >= 0 && node.mNumMeshes > 0 )
    {
        Int32 mesh = -1;
        Int32 skin = -1;
        if ( meshes.ReadNodeMeshes( node, mesh, skin ) )
        {
            m_scene.m_nodes[ index ].mesh = mesh;
            m_scene.m_nodes[ index ].skin = skin;
        }
    }
    for ( unsigned int c=0; c<node.mNumChildren; ++c )
        ReadMeshes( *node.mChildren[ c ], meshes );
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpSceneReader::AddHolder( Int32 node, const CORE::CString& name, const aiVector3D& position, const aiVector3D& direction, const aiVector3D& up, bool useDirection )
{GUCEF_TRACE;

    MATH::TFloat32Quaternion turn;
    const bool turned = useDirection && TurnTo( m_scene.m_coordinateSystem, direction, up, turn );
    const bool moved = position.SquareLength() > 1e-12f;
    if ( !turned && !moved )
        return node;

    const UInt32 holder = m_scene.AddNode( name, node );
    if ( turned )
        m_scene.m_nodes[ holder ].transform.rotation = turn;
    if ( moved )
        m_scene.m_nodes[ holder ].transform.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) position.x, (Float32) position.y, (Float32) position.z );
    return (Int32) holder;
}

/*-------------------------------------------------------------------------*/

void
CAssimpSceneReader::ReadLights( const aiScene& source )
{GUCEF_TRACE;

    for ( unsigned int l=0; l<source.mNumLights; ++l )
    {
        const aiLight& light = *source.mLights[ l ];
        const CORE::CString name = CAssimpConversions::ToString( light.mName );
        const Int32 node = m_nodes.FindByName( name );
        if ( node < 0 )
        {
            m_report.AddWarning( SourceName, name, "the light names a node that the model does not have: the light is dropped" );
            continue;
        }

        ASSETCONVERTER::CAssetLight result;
        result.name = name;
        switch ( light.mType )
        {
            case aiLightSource_DIRECTIONAL : result.type = ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL; break;
            case aiLightSource_POINT : result.type = ASSETCONVERTER::LIGHTTYPE_POINT; break;
            case aiLightSource_SPOT : result.type = ASSETCONVERTER::LIGHTTYPE_SPOT; break;
            case aiLightSource_AREA : result.type = ASSETCONVERTER::LIGHTTYPE_RECT; break;
            case aiLightSource_AMBIENT :
            {
                m_report.AddSkipped( SourceName, name, "ambient lights are not part of the model" );
                continue;
            }
            default :
            {
                m_report.AddSkipped( SourceName, name, "the light has no known type" );
                continue;
            }
        }

        // the colour of assimp carries the intensity: the strongest channel is the intensity
        const Float32 most = light.mColorDiffuse.r > light.mColorDiffuse.g ? ( light.mColorDiffuse.r > light.mColorDiffuse.b ? light.mColorDiffuse.r : light.mColorDiffuse.b )
                                                                           : ( light.mColorDiffuse.g > light.mColorDiffuse.b ? light.mColorDiffuse.g : light.mColorDiffuse.b );
        if ( most > 0.0f )
        {
            result.colour[ 0 ] = light.mColorDiffuse.r / most;
            result.colour[ 1 ] = light.mColorDiffuse.g / most;
            result.colour[ 2 ] = light.mColorDiffuse.b / most;
            result.intensity = most;
        }
        else
        {
            result.intensity = 0.0f;
        }

        if ( aiLightSource_SPOT == light.mType )
        {
            // the importers of assimp give the angle of the whole cone; the model has the angle from the axis, as glTF
            Float32 outer = light.mAngleOuterCone * 0.5f;
            Float32 inner = light.mAngleInnerCone * 0.5f;
            if ( outer >= 1.5707963f )
            {
                result.type = ASSETCONVERTER::LIGHTTYPE_POINT;
            }
            else
            {
                if ( inner > outer )
                    inner = outer;
                result.innerConeAngle = inner;
                result.outerConeAngle = outer;
            }
        }
        if ( aiLightSource_AREA == light.mType )
        {
            result.sourceWidth = light.mSize.x;
            result.sourceHeight = light.mSize.y;
        }
        if ( aiLightSource_DIRECTIONAL != light.mType )
        {
            result.range = RangeOfAttenuation( light.mAttenuationConstant, light.mAttenuationLinear, light.mAttenuationQuadratic );
            if ( result.range > 0.0f )
                m_report.AddApproximation( SourceName, name, "the range of the light is the distance at which its attenuation reaches 1/256" );
        }
        m_scene.m_lights.push_back( result );

        // the light shines along the forward axis of the scene from its node
        const bool directed = aiLightSource_POINT != light.mType;
        const bool placed = aiLightSource_DIRECTIONAL != light.mType;
        const Int32 holder = AddHolder( node, name + "_light", placed ? light.mPosition : aiVector3D(), light.mDirection, light.mUp, directed );
        m_scene.m_nodes[ holder ].light = (Int32) m_scene.m_lights.size() - 1;
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpSceneReader::ReadCameras( const aiScene& source )
{GUCEF_TRACE;

    for ( unsigned int c=0; c<source.mNumCameras; ++c )
    {
        const aiCamera& camera = *source.mCameras[ c ];
        const CORE::CString name = CAssimpConversions::ToString( camera.mName );
        const Int32 node = m_nodes.FindByName( name );
        if ( node < 0 )
        {
            m_report.AddWarning( SourceName, name, "the camera names a node that the model does not have: the camera is dropped" );
            continue;
        }

        ASSETCONVERTER::CAssetCamera result;
        result.name = name;
        result.nearClip = camera.mClipPlaneNear;
        result.farClip = camera.mClipPlaneFar;
        if ( camera.mAspect > 0.0f )
            result.aspectRatio = camera.mAspect;
        if ( camera.mOrthographicWidth > 0.0f )
        {
            // assimp has the half width, the model the width
            result.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC;
            result.orthoWidth = camera.mOrthographicWidth * 2.0f;
        }
        else
        if ( camera.mHorizontalFOV > 0.0f )
        {
            // the header of assimp says the angle from the centre line to a border, the importers of assimp (Collada, 3DS, ASE, NFF,
            // MD5, IRR, OpenGEX and Blender) give the whole horizontal angle, which is what the model has
            result.horizontalFov = camera.mHorizontalFOV;
        }
        m_scene.m_cameras.push_back( result );

        // the camera looks along the forward axis of the scene with the up axis up
        const Int32 holder = AddHolder( node, name + "_camera", camera.mPosition, camera.mLookAt, camera.mUp, true );
        m_scene.m_nodes[ holder ].camera = (Int32) m_scene.m_cameras.size() - 1;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
