/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#include "assetpluginUSD_CUsdLayerFile.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include <math.h>

#include "assetpluginUSD_CUsdSceneBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdSceneBuilder::CUsdSceneBuilder( CUsdImportContext& context )
    : m_context( &context )
    , m_shade( context )
    , m_geom( context, m_shade )
    , m_skel( context )
    , m_lux( context )
    , m_instancer( context, m_geom )
    , m_isZUp( false )
    , m_animatedNodes()
    , m_skeletonNodes()
    , m_boundMeshes()
    , m_morphNodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::SetUpScene( void )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    const CUsdStage& stage = m_context->GetStage();
    scene.m_name = ASSETCONVERTER::CVfsPaths::StemOf( m_context->GetSourcePath() );
    scene.m_normalMapConvention = ASSETCONVERTER::NORMALMAPCONVENTION_OPENGL;
    scene.m_provenance.sourceFormat = "usd";

    const Float64 metersPerUnit = stage.GetMetersPerUnit();
    Float64 unitsPerMetre = metersPerUnit > 0.0 ? 1.0 / metersPerUnit : 1.0;
    const Float64 rounded = floor( unitsPerMetre + 0.5 );
    if ( rounded > 0.0 && fabs( unitsPerMetre - rounded ) < 1.0e-6 * unitsPerMetre )
        unitsPerMetre = rounded;
    m_isZUp = 'Z' == stage.GetUpAxis();
    if ( m_isZUp )
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, unitsPerMetre );
    else
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Y, MATH::SIGNEDAXIS_NEGATIVE_Z, unitsPerMetre );
    scene.m_settings.SetAttribute( "usdMetersPerUnit", CORE::ToString( metersPerUnit ) );
    scene.m_settings.SetAttribute( "usdUpAxis", m_isZUp ? "Z" : "Y" );
}

/*-------------------------------------------------------------------------*/

bool
CUsdSceneBuilder::IsDataPrim( const CORE::CString& typeName )
{GUCEF_TRACE;

    return "Material" == typeName || "NodeGraph" == typeName || "Shader" == typeName || "GeomSubset" == typeName ||
           "SkelAnimation" == typeName || "BlendShape" == typeName || "MaterialX" == typeName;
}

/*-------------------------------------------------------------------------*/

bool
CUsdSceneBuilder::IsExcluded( const CUsdPrim& prim ) const
{GUCEF_TRACE;

    if ( !prim.IsActive() || prim.IsAbstract() || !prim.IsDefined() )
        return true;
    const CORE::CString subject = prim.GetPath().GetText();
    CORE::CString text;
    if ( CUsdAttributeReader::GetText( prim, "purpose", text ) && ( "guide" == text || "proxy" == text ) )
    {
        m_context->SkippedOnce( "purpose", subject, "A prim with the purpose " + text + " is not part of the render: it is left out" );
        return true;
    }
    if ( CUsdAttributeReader::GetText( prim, "visibility", text ) && "invisible" == text )
    {
        m_context->SkippedOnce( "invisible", subject, "A prim that is invisible is left out" );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdSceneBuilder::AddNodeFor( const CUsdPrim& prim, Int32 parentNode )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    const UInt32 node = scene.AddNode( prim.GetName(), parentNode );
    if ( "Scope" == prim.GetTypeName() || "" == prim.GetTypeName() )
        return node;
    MATH::TFloat64Matrix4D local;
    bool resetsStack = false;
    const CORE::CString subject = prim.GetPath().GetText();
    if ( !CUsdXformReader::ReadLocalMatrix( prim, 0.0, local, resetsStack ) )
        m_context->ApproximatedOnce( "xformop", subject, "A transform operation of the prim cannot be read: the transform is what could be read" );
    if ( resetsStack )
        m_context->ApproximatedOnce( "resetxformstack", subject, "The prim resets the transform stack of its parents: the transform is relative to the parent" );
    MATH::TFloat32Transform3D transform;
    if ( !CUsdXformReader::ToTransform( local, transform ) )
        m_context->ApproximatedOnce( "shear", subject, "The transform of the prim has a shear or a zero scale, which translation, rotation and scale cannot hold: the axes are kept without the shear" );
    scene.m_nodes[ node ].transform = transform;
    if ( CUsdXformReader::IsAnimated( prim ) )
        m_animatedNodes[ prim.GetPath().GetText() ] = node;
    return node;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdSceneBuilder::AddAimNode( UInt32 node )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    if ( !m_isZUp )
        return node;
    // looking along -Z with +Y up becomes looking along +Y with +Z up: a turn of -90 degrees about X
    const UInt32 aim = scene.AddNode( scene.m_nodes[ node ].name + "_aim", (Int32) node );
    const Float32 half = 0.70710678118654752f;
    scene.m_nodes[ aim ].transform.rotation = MATH::TFloat32Quaternion::FromXYZW( -half, 0.0f, 0.0f, half );
    return aim;
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::ConvertMesh( const CUsdPrim& prim, UInt32 node )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    CUsdPrim skeleton;
    const bool bound = m_skel.FindSkeleton( prim, skeleton ) && prim.HasProperty( "primvars:skel:jointIndices" );
    if ( bound || prim.HasProperty( "skel:blendShapes" ) )
    {
        m_boundMeshes[ prim.GetPath().GetText() ] = node;
        return;
    }
    // instances of a prototype share the mesh as long as they bind the same material
    const CORE::CString key = prim.GetSourcePath().GetText() + "|" + m_shade.FindBoundMaterialPath( prim );
    Int32 index = m_context->Lookup( CUsdImportContext::CACHE_MESH, key );
    if ( index < 0 )
    {
        ASSETCONVERTER::CAssetMesh mesh;
        GUCEF::vector< GUCEF::vector< UInt32 > > pointIndices;
        if ( !m_geom.ReadMesh( prim, mesh, pointIndices ) )
            return;
        scene.m_meshes.push_back( mesh );
        index = (Int32) scene.m_meshes.size() - 1;
        m_context->Remember( CUsdImportContext::CACHE_MESH, key, index );
    }
    scene.m_nodes[ node ].mesh = index;
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::ConvertCamera( const CUsdPrim& prim, UInt32 node )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    ASSETCONVERTER::CAssetCamera camera;
    if ( !m_geom.ReadCamera( prim, camera ) )
        return;
    scene.m_cameras.push_back( camera );
    scene.m_nodes[ AddAimNode( node ) ].camera = (Int32) scene.m_cameras.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::ConvertLight( const CUsdPrim& prim, UInt32 node )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    if ( "DomeLight" == prim.GetTypeName() )
    {
        m_lux.ReadDome( prim );
        return;
    }
    ASSETCONVERTER::CAssetLight light;
    if ( !m_lux.ReadLight( prim, light ) )
        return;
    scene.m_lights.push_back( light );
    scene.m_nodes[ AddAimNode( node ) ].light = (Int32) scene.m_lights.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::Visit( const CUsdPrim& prim, Int32 parentNode, UInt32 depth )
{GUCEF_TRACE;

    const CORE::CString type = prim.GetTypeName();
    const CORE::CString subject = prim.GetPath().GetText();
    if ( depth > 256 || IsDataPrim( type ) || IsExcluded( prim ) )
        return;
    if ( "Points" == type || "BasisCurves" == type || "NurbsCurves" == type || "NurbsPatch" == type || "HermiteCurves" == type || "TetMesh" == type )
    {
        m_context->SkippedOnce( type, subject, "Prims of the type " + type + " are not converted" );
        return;
    }
    if ( "Cube" == type || "Sphere" == type || "Cylinder" == type || "Cone" == type || "Capsule" == type || "Plane" == type )
    {
        m_context->SkippedOnce( type, subject, "Prims of the type " + type + " (implicit shapes) are not converted" );
        return;
    }
    if ( "DomeLight" == type )
    {
        ConvertLight( prim, 0 );
        return;
    }

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    const UInt32 node = AddNodeFor( prim, parentNode );
    if ( "Mesh" == type )
        ConvertMesh( prim, node );
    else if ( "Camera" == type )
        ConvertCamera( prim, node );
    else if ( CUsdLuxReader::IsLight( type ) )
        ConvertLight( prim, node );
    else if ( "Skeleton" == type )
    {
        m_skeletonNodes[ subject ] = node;
        m_skel.ReadSkeleton( prim, node );
    }
    else if ( "PointInstancer" == type )
    {
        if ( m_instancer.Read( prim, node ) )
            scene.m_nodes[ node ].extras.SetAttribute( "usdPointInstancer", "true" );
        return;
    }
    else if ( !type.IsNULLOrEmpty() && "Xform" != type && "Scope" != type && "SkelRoot" != type )
        m_context->SkippedOnce( "type:" + type, subject, "The prim has the type " + type + ", which is not converted: its transform and what is below it are kept" );

    CORE::CString::StringVector children;
    prim.GetChildNames( children );
    for ( size_t c=0; c<children.size(); ++c )
    {
        CUsdPrim child;
        if ( prim.GetChild( children[ c ], child ) )
            Visit( child, (Int32) node, depth + 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::ConvertBoundMeshes( void )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    for ( TNodeMap::const_iterator it = m_boundMeshes.begin(); it != m_boundMeshes.end(); ++it )
    {
        CUsdPrim prim;
        if ( !m_context->GetStage().GetPrim( CUsdPath( it->first ), prim ) )
            continue;
        ASSETCONVERTER::CAssetMesh mesh;
        GUCEF::vector< GUCEF::vector< UInt32 > > pointIndices;
        if ( !m_geom.ReadMesh( prim, mesh, pointIndices ) )
            continue;

        Int32 skin = -1;
        CORE::CString skeletonPath;
        CUsdPrim skeleton;
        if ( m_skel.FindSkeleton( prim, skeleton ) && prim.HasProperty( "primvars:skel:jointIndices" ) )
        {
            skeletonPath = skeleton.GetPath().GetText();
            TNodeMap::const_iterator found = m_skeletonNodes.find( skeletonPath );
            if ( found == m_skeletonNodes.end() )
            {
                // a skeleton outside of the scene that is converted: its joints get a node of their own
                const UInt32 skeletonNode = scene.AddNode( skeleton.GetName(), -1 );
                m_skeletonNodes[ skeletonPath ] = skeletonNode;
                m_context->Warning( skeletonPath, "The skeleton is not part of the scene that is converted: it is added at the top" );
            }
            skin = m_skel.ReadSkeleton( skeleton, m_skeletonNodes[ skeletonPath ] );
            if ( skin >= 0 && !m_skel.SkinMesh( prim, skeleton, skin, mesh, pointIndices ) )
                skin = -1;
        }
        const UInt32 shapes = m_skel.ReadBlendShapes( prim, mesh, pointIndices );
        scene.m_meshes.push_back( mesh );
        const Int32 meshIndex = (Int32) scene.m_meshes.size() - 1;
        scene.m_nodes[ it->second ].mesh = meshIndex;
        scene.m_nodes[ it->second ].skin = skin;
        if ( shapes > 0 )
            m_morphNodes[ skeletonPath ].push_back( it->second );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::ConvertSkeletonAnimations( void )
{GUCEF_TRACE;

    for ( TNodeMap::const_iterator it = m_skeletonNodes.begin(); it != m_skeletonNodes.end(); ++it )
    {
        CUsdPrim skeleton;
        if ( !m_context->GetStage().GetPrim( CUsdPath( it->first ), skeleton ) )
            continue;
        const Int32 skin = m_context->Lookup( CUsdImportContext::CACHE_SKIN, it->first );
        m_skel.ReadAnimation( skeleton, skin, m_morphNodes[ it->first ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::ConvertTransformAnimations( void )
{GUCEF_TRACE;

    if ( m_animatedNodes.empty() )
        return;
    const Float64 rate = m_context->GetStage().GetTimeCodesPerSecond();
    ASSETCONVERTER::CAssetAnimation animation;
    animation.name = m_context->GetScene().m_name;
    Float64 first = 1.0e300;
    Float64 last = -1.0e300;
    for ( TNodeMap::const_iterator it = m_animatedNodes.begin(); it != m_animatedNodes.end(); ++it )
    {
        CUsdPrim prim;
        if ( !m_context->GetStage().GetPrim( CUsdPath( it->first ), prim ) )
            continue;
        GUCEF::vector< Float64 > times;
        CUsdXformReader::GetSampleTimes( prim, times );
        if ( times.empty() )
            continue;
        ASSETCONVERTER::CAssetAnimationChannel translation;
        ASSETCONVERTER::CAssetAnimationChannel rotation;
        ASSETCONVERTER::CAssetAnimationChannel scale;
        translation.targetNode = rotation.targetNode = scale.targetNode = it->second;
        translation.path = ASSETCONVERTER::ANIMATIONPATH_TRANSLATION;
        rotation.path = ASSETCONVERTER::ANIMATIONPATH_ROTATION;
        scale.path = ASSETCONVERTER::ANIMATIONPATH_SCALE;
        for ( size_t t=0; t<times.size(); ++t )
        {
            MATH::TFloat64Matrix4D local;
            bool resetsStack = false;
            CUsdXformReader::ReadLocalMatrix( prim, times[ t ], local, resetsStack );
            MATH::TFloat32Transform3D transform;
            CUsdXformReader::ToTransform( local, transform );
            const Float32 seconds = (Float32) ( times[ t ] / rate );
            translation.times.push_back( seconds );
            rotation.times.push_back( seconds );
            scale.times.push_back( seconds );
            translation.values.push_back( transform.position.x ); translation.values.push_back( transform.position.y ); translation.values.push_back( transform.position.z );
            scale.values.push_back( transform.scale.x ); scale.values.push_back( transform.scale.y ); scale.values.push_back( transform.scale.z );
            Float32 q[ 4 ] = { transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w };
            const size_t previous = rotation.values.size();
            if ( previous >= 4 && q[ 0 ] * rotation.values[ previous - 4 ] + q[ 1 ] * rotation.values[ previous - 3 ] + q[ 2 ] * rotation.values[ previous - 2 ] + q[ 3 ] * rotation.values[ previous - 1 ] < 0.0f )
                for ( UInt32 c=0; c<4; ++c )
                    q[ c ] = -q[ c ];
            for ( UInt32 c=0; c<4; ++c )
                rotation.values.push_back( q[ c ] );
            if ( times[ t ] < first )
                first = times[ t ];
            if ( times[ t ] > last )
                last = times[ t ];
        }
        animation.channels.push_back( translation );
        animation.channels.push_back( rotation );
        animation.channels.push_back( scale );
    }
    if ( animation.channels.empty() )
        return;
    animation.firstFrame = (Float32) first;
    animation.lastFrame = (Float32) last;
    animation.frameRate = (Float32) rate;
    animation.sampled = false;
    m_context->GetScene().m_animations.push_back( animation );
}

/*-------------------------------------------------------------------------*/

void
CUsdSceneBuilder::Build( void )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    const CUsdStage& stage = m_context->GetStage();
    SetUpScene();

    CORE::CString::StringVector roots;
    stage.GetChildNames( CUsdPath::AbsoluteRoot(), roots );
    for ( size_t r=0; r<roots.size(); ++r )
    {
        CUsdPrim prim;
        if ( stage.GetPrim( CUsdPath::AbsoluteRoot().AppendChild( roots[ r ] ), prim ) )
            Visit( prim, -1, 0 );
    }
    ConvertBoundMeshes();
    ConvertSkeletonAnimations();
    ConvertTransformAnimations();

    const CORE::CString::StringVector& warnings = stage.GetWarnings();
    for ( size_t w=0; w<warnings.size(); ++w )
        m_context->Warning( stage.GetRootIdentifier(), warnings[ w ] );
    m_context->Info( m_context->GetSourcePath(), "Converted " + CORE::UInt32ToString( (UInt32) scene.m_nodes.size() ) + " nodes, " + CORE::UInt32ToString( (UInt32) scene.m_meshes.size() ) + " meshes, " +
                     CORE::UInt32ToString( (UInt32) scene.m_materials.size() ) + " materials, " + CORE::UInt32ToString( (UInt32) scene.m_skins.size() ) + " skins, " +
                     CORE::UInt32ToString( (UInt32) scene.m_lights.size() ) + " lights, " + CORE::UInt32ToString( (UInt32) scene.m_cameras.size() ) + " cameras, " +
                     CORE::UInt32ToString( (UInt32) scene.m_animations.size() ) + " animations and " + CORE::UInt32ToString( (UInt32) scene.m_instanceBatches.size() ) + " instance batches" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
