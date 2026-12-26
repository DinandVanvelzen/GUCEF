/*
 *  reads the DecalProjector components of a Unity scene into the decals of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include "assetpluginUNITY_CUnityDecalReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityDecalReader::CDecalSource::CDecalSource( UInt32 node, const CORE::CDataNode& body, const CORE::CString& vfsPath )
    : m_node( node )
    , m_body( body )
    , m_vfsPath( vfsPath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CUnityDecalReader::CDecalSource::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CUnityDecalReader::CDecalSource::GetBody( void ) const
{GUCEF_TRACE;

    return m_body;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnityDecalReader::CDecalSource::GetVfsPath( void ) const
{GUCEF_TRACE;

    return m_vfsPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString CUnityDecalReader::UrpScriptGuid = "0777d029ed3dffa4692f417d4aba19ca";
const CORE::CString CUnityDecalReader::HdrpScriptGuid = "f19d9143a39eb3b46bc4563e9889cfbd";

/*-------------------------------------------------------------------------*/

CUnityDecalReader::CUnityDecalReader( CUnityProject& project, CUnityMaterialReader& materials )
    : m_project( project )
    , m_materials( materials )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityPostProcessConverter::EPipeline
CUnityDecalReader::GetProjectorPipeline( const CORE::CDataNode& body )
{GUCEF_TRACE;

    const CUnityReference script = CUnityReference::Get( body, "m_Script" );
    const CORE::CString guid = script.guid.Lowercase();
    if ( UrpScriptGuid == guid )
        return CUnityPostProcessConverter::PIPELINE_URP;
    if ( HdrpScriptGuid == guid )
        return CUnityPostProcessConverter::PIPELINE_HDRP;
    if ( "DecalProjector" == CUnityPostProcessConverter::GetComponentName( body ) && CUnityYamlReader::HasScalar( body, "m_Size" ) )
        return CUnityPostProcessConverter::GetPipeline( body );
    return CUnityPostProcessConverter::PIPELINE_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityDecalReader::ReadDecals( const TDecalSourceVector& projectors, const GUCEF::set< Int64 >& inactive )
{GUCEF_TRACE;

    CAssetScene& scene = m_project.GetScene();
    UInt32 count = 0;
    for ( TDecalSourceVector::size_type p=0; p<projectors.size(); ++p )
    {
        const CDecalSource& source = projectors[ p ];
        const CORE::CDataNode& body = source.GetBody();
        const UInt32 node = source.GetNode();
        const CORE::CString subject = scene.m_nodes[ node ].name + ".DecalProjector";
        if ( inactive.find( (Int64) node ) != inactive.end() )
        {
            m_project.Info( subject, "the projector is on an object that is not active in Unity: it is left out" );
            continue;
        }
        if ( !CUnityYamlReader::GetBool( body, "m_Enabled", true ) )
        {
            m_project.Info( subject, "the projector component is disabled in Unity: it is left out" );
            continue;
        }

        const CUnityReference materialReference = CUnityReference::Get( body, "m_Material" );
        const Int32 material = materialReference.IsNull() ? -1 : m_materials.GetMaterial( materialReference, subject );
        if ( material < 0 || (size_t) material >= scene.m_materials.size() )
        {
            m_project.Warn( subject, "the projector has no material: it is left out" );
            continue;
        }
        CAssetMaterial& decalMaterial = scene.m_materials[ material ];
        if ( CAssetMaterial::DOMAIN_DECAL != decalMaterial.m_domain )
        {
            // the material of a projector is a decal material, whatever its shader
            decalMaterial.m_domain = CAssetMaterial::DOMAIN_DECAL;
            decalMaterial.m_alphaMode = ALPHAMODE_BLEND;
            m_project.Approximate( subject, "the shader " + decalMaterial.m_source.shaderName + " of the material of the projector is not a known decal shader: the material is taken as a decal material that changes the base colour, the normal, the roughness and the metallic" );
        }

        // the lossy scale of the hierarchy of the projector
        Float32 lossy[ 3 ] = { 1.0f, 1.0f, 1.0f };
        for ( Int32 n = (Int32) node; n >= 0; n = scene.m_nodes[ n ].parent )
        {
            lossy[ 0 ] *= scene.m_nodes[ n ].transform.scale.x;
            lossy[ 1 ] *= scene.m_nodes[ n ].transform.scale.y;
            lossy[ 2 ] *= scene.m_nodes[ n ].transform.scale.z;
        }
        for ( UInt32 a=0; a<3; ++a )
            if ( fabsf( lossy[ a ] ) < 1.0e-9f )
                lossy[ a ] = 1.0f;
        const bool inheritsScale = 1 == CUnityYamlReader::GetInt32( body, "m_ScaleMode", 1 );

        CAssetDecal decal;
        decal.name = scene.m_nodes[ node ].name + ".decal";
        decal.material = material;
        Float32 size[ 3 ] = { 1.0f, 1.0f, 1.0f };
        Float32 offset[ 3 ] = { 0.0f, 0.0f, 0.0f };
        CUnityYamlReader::GetComponents( body, "m_Size", "xyz", size );
        CUnityYamlReader::GetComponents( body, "m_Offset", "xyz", offset );
        for ( UInt32 a=0; a<3; ++a )
        {
            decal.size[ a ] = size[ a ] * ( inheritsScale ? fabsf( lossy[ a ] ) : 1.0f );
            decal.offset[ a ] = offset[ a ] * ( inheritsScale ? lossy[ a ] : 1.0f );
        }

        // Unity's v runs up, the intermediate's down: v' = 1 - ( v * scale + bias ) = scale * ( 0.5 - y / size.y ) + 1 - scale - bias
        Float32 uvScale[ 2 ] = { 1.0f, 1.0f };
        Float32 uvBias[ 2 ] = { 0.0f, 0.0f };
        CUnityYamlReader::GetComponents( body, "m_UVScale", "xy", uvScale );
        CUnityYamlReader::GetComponents( body, "m_UVBias", "xy", uvBias );
        decal.uvScale[ 0 ] = uvScale[ 0 ];
        decal.uvScale[ 1 ] = uvScale[ 1 ];
        decal.uvOffset[ 0 ] = uvBias[ 0 ];
        decal.uvOffset[ 1 ] = 1.0f - uvScale[ 1 ] - uvBias[ 1 ];

        decal.opacity = CUnityYamlReader::GetFloat( body, "m_FadeFactor", 1.0f );
        decal.drawDistance = CUnityYamlReader::GetFloat( body, "m_DrawDistance", 0.0f );
        decal.fadeScale = CUnityYamlReader::GetFloat( body, "m_FadeScale", decal.fadeScale );
        decal.startAngleFade = CUnityYamlReader::GetFloat( body, "m_StartAngleFade", 180.0f );
        decal.endAngleFade = CUnityYamlReader::GetFloat( body, "m_EndAngleFade", 180.0f );
        decal.affectsTransparency = CUnityYamlReader::GetBool( body, "m_AffectsTransparency", false );
        if ( CUnityYamlReader::HasScalar( body, "m_DecalLayerMask" ) )
            decal.layerMask = (UInt32) CUnityYamlReader::GetInt32( body, "m_DecalLayerMask", -1 );
        decal.affects = decalMaterial.m_decalAffects;
        const CORE::CDataNode* floats = decalMaterial.m_source.properties.FindChild( "floats" );
        if ( GUCEF_NULL != floats && GUCEF_NULL != floats->GetAttribute( "_DrawOrder" ) )
            decal.sortOrder = floats->GetAttributeValue( "_DrawOrder" ).AsInt32();
        if ( decal.startAngleFade < 180.0f || decal.endAngleFade < 180.0f )
            m_project.Approximate( subject, "the angle fade of the projector is copied as it is: its reference direction is not measured" );
        if ( CUnityYamlReader::HasScalar( body, "m_UVScale" ) && ( fabsf( uvScale[ 0 ] - 1.0f ) > 1.0e-6f || fabsf( uvScale[ 1 ] - 1.0f ) > 1.0e-6f ) )
            m_project.Approximate( subject, "the order of the UV scale and the UV bias of the projector (scale first, then bias) is not measured" );

        scene.m_decals.push_back( decal );
        const Int32 decalIndex = (Int32) scene.m_decals.size() - 1;

        // the decal sits on a child node without scale: +Z of the projector is the forward axis of the scene, as for a light
        const UInt32 child = scene.AddNode( decal.name, (Int32) node );
        scene.m_nodes[ child ].transform.scale.x = 1.0f / lossy[ 0 ];
        scene.m_nodes[ child ].transform.scale.y = 1.0f / lossy[ 1 ];
        scene.m_nodes[ child ].transform.scale.z = 1.0f / lossy[ 2 ];
        scene.m_nodes[ child ].decal = decalIndex;
        CORE::CDataNode& extras = scene.m_nodes[ child ].extras;
        extras.SetAttribute( "unityClass", CORE::CVariant( CORE::CString( "DecalProjector" ) ) );
        extras.SetAttribute( "decalPipeline", CORE::CVariant( CORE::CString( CUnityPostProcessConverter::PIPELINE_HDRP == GetProjectorPipeline( body ) ? "hdrp" : "urp" ) ) );
        extras.SetAttribute( "decalScaleMode", inheritsScale ? 1 : 0 );
        ++count;
        m_project.Info( subject, "the projector becomes the decal " + decal.name + " of " + CORE::FloatToString( decal.size[ 0 ] ) + " x " + CORE::FloatToString( decal.size[ 1 ] ) + " x " + CORE::FloatToString( decal.size[ 2 ] ) + " m" );
    }
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
