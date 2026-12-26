/*
 *  the conversion of the baked lighting of a Unity scene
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

#include "assetpluginUNITY_CUnityBakedLightingConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnityBakedLightingConverter::FlipScaleOffset( const Float32 unity[ 4 ], Float32 intermediate[ 4 ] )
{GUCEF_TRACE;

    const Float32 scaleX = unity[ 0 ];
    const Float32 scaleY = unity[ 1 ];
    const Float32 offsetX = unity[ 2 ];
    const Float32 offsetY = unity[ 3 ];
    intermediate[ 0 ] = scaleX;
    intermediate[ 1 ] = scaleY;
    intermediate[ 2 ] = offsetX;
    intermediate[ 3 ] = 1.0f - scaleY - offsetY;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBakedLightingConverter::AddScene( const CUnityLightingData& lighting, const CUnityLightProbes& probes, const TObjectNodeMap& objectNodes,
                                        const CORE::CString::StringVector& lightmapFiles, const CORE::CString::StringVector& directionFiles,
                                        const CORE::CString::StringVector& shadowMaskFiles, const CORE::CString::StringVector& cubemapFiles,
                                        ASSETCONVERTER::CAssetScene& scene, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetBakedLighting& baked = scene.m_bakedLighting;
    const size_t lightmapCount = lighting.lightmaps.size();
    if ( lightmapFiles.size() < lightmapCount )
    {
        notes.push_back( "the baked lighting has " + CORE::UInt32ToString( (UInt32) lightmapCount ) + " lightmaps and " + CORE::UInt32ToString( (UInt32) lightmapFiles.size() ) + " files for them" );
        return false;
    }

    // the pages: the lightmap pages first, then the shadow mask pages of the lightmaps that have one
    const size_t pagesBefore = baked.pages.size();
    GUCEF::vector< Int32 > shadowPageOf( lightmapCount, -1 );
    for ( size_t l=0; l<lightmapCount; ++l )
    {
        ASSETCONVERTER::CAssetLightmapPage page;
        page.m_file = lightmapFiles[ l ];
        if ( l < directionFiles.size() && !directionFiles[ l ].IsNULLOrEmpty() && 1 == lighting.lightmapsMode )
        {
            page.m_encoding = ASSETCONVERTER::CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL;
            page.m_directionFile = directionFiles[ l ];
        }
        else
            page.m_encoding = ASSETCONVERTER::CAssetLightmapPage::ENCODING_LINEAR;
        baked.pages.push_back( page );
    }
    for ( size_t l=0; l<lightmapCount; ++l )
    {
        if ( l < shadowMaskFiles.size() && !shadowMaskFiles[ l ].IsNULLOrEmpty() )
        {
            ASSETCONVERTER::CAssetLightmapPage page;
            page.m_encoding = ASSETCONVERTER::CAssetLightmapPage::ENCODING_SHADOWMASK;
            page.m_file = shadowMaskFiles[ l ];
            shadowPageOf[ l ] = (Int32) baked.pages.size();
            baked.pages.push_back( page );
        }
    }

    // the lights: the baking mode and the shadow mask channel, and the light behind each channel
    GUCEF::vector< Int32 > lightOfChannel( 4, -1 );
    for ( size_t l=0; l<lighting.lights.size(); ++l )
    {
        const CUnityLightingData::SLight& source = lighting.lights[ l ];
        TObjectNodeMap::const_iterator found = objectNodes.find( source.targetObject );
        if ( found == objectNodes.end() || (*found).second < 0 || (size_t) (*found).second >= scene.m_nodes.size() )
            continue;
        const Int32 light = scene.m_nodes[ (*found).second ].light;
        if ( light < 0 || (size_t) light >= scene.m_lights.size() )
            continue;
        ASSETCONVERTER::CAssetLight& target = scene.m_lights[ light ];
        target.bakeMode = 2 == source.lightmapBakeType ? ASSETCONVERTER::CAssetLight::BAKEMODE_BAKED :
                          ( 1 == source.lightmapBakeType ? ASSETCONVERTER::CAssetLight::BAKEMODE_MIXED : ASSETCONVERTER::CAssetLight::BAKEMODE_REALTIME );
        target.shadowChannel = source.occlusionMaskChannel;
        if ( source.occlusionMaskChannel >= 0 && source.occlusionMaskChannel < 4 )
            lightOfChannel[ source.occlusionMaskChannel ] = light;
    }

    // the bindings: a renderer with a lightmap
    UInt32 missing = 0;
    for ( size_t r=0; r<lighting.renderers.size(); ++r )
    {
        const CUnityLightingData::SRenderer& renderer = lighting.renderers[ r ];
        if ( renderer.lightmapIndex < 0 || renderer.lightmapIndex >= CUnityLightingData::FirstInvalidLightmapIndex )
            continue;
        if ( (size_t) renderer.lightmapIndex >= lightmapCount )
        {
            notes.push_back( "a renderer names the lightmap " + CORE::Int32ToString( renderer.lightmapIndex ) + " that the lighting data does not have" );
            continue;
        }
        TObjectNodeMap::const_iterator found = objectNodes.find( renderer.targetObject );
        if ( found == objectNodes.end() || (*found).second < 0 || (size_t) (*found).second >= scene.m_nodes.size() )
        {
            ++missing;
            continue;
        }
        ASSETCONVERTER::CAssetLightmapBinding binding;
        binding.node = (*found).second;
        binding.page = (Int32) pagesBefore + renderer.lightmapIndex;
        FlipScaleOffset( renderer.lightmapST, binding.scaleBias );
        binding.uvSet = 1;
        const Int32 shadowPage = shadowPageOf[ renderer.lightmapIndex ];
        if ( shadowPage >= 0 )
        {
            binding.shadowPage = shadowPage;
            for ( UInt32 c=0; c<4; ++c )
                binding.shadowChannelLight[ c ] = lightOfChannel[ c ];
        }
        baked.bindings.push_back( binding );
        const Int32 mesh = scene.m_nodes[ binding.node ].mesh;
        if ( mesh >= 0 && (size_t) mesh < scene.m_meshes.size() )
            scene.m_meshes[ mesh ].lightmapUvSet = 1;
    }
    if ( missing > 0 )
        notes.push_back( CORE::UInt32ToString( missing ) + " lightmapped renderer(s) of the lighting data are not in the scene: they have no binding" );

    // the light probes
    if ( probes.GetProbeCount() > 0 )
    {
        ASSETCONVERTER::CAssetLightProbeField field;
        field.kind = ASSETCONVERTER::CAssetLightProbeField::KIND_TETRAHEDRA;
        field.sourceAxes = "unity";
        field.positions = probes.positions;
        field.sh = probes.coefficients;
        field.tetrahedra = probes.tetrahedra;
        field.tetraMatrices = probes.tetraMatrices;
        field.hullRays = probes.hullRays;
        CORE::CString problem;
        if ( field.IsValid( problem ) )
            baked.probeFields.push_back( field );
        else
            notes.push_back( "the light probes are not used: " + problem );
    }

    // the ambient probe
    if ( lighting.hasAmbientProbe )
    {
        scene.m_environment.hasAmbientSH = true;
        for ( UInt32 i=0; i<27; ++i )
            scene.m_environment.ambientSH[ i ] = lighting.bakedAmbientProbe[ i ];
    }

    // the baked reflection probes: the cube that the lighting data names for a probe component goes to the probe of the scene at its node
    UInt32 unlinked = 0;
    for ( size_t c=0; c<lighting.bakedReflectionProbeCubemaps.size(); ++c )
    {
        bool linked = false;
        const CORE::CString file = c < cubemapFiles.size() ? cubemapFiles[ c ] : CORE::CString::Empty;
        TObjectNodeMap::const_iterator found = c < lighting.bakedReflectionProbeObjects.size() ? objectNodes.find( lighting.bakedReflectionProbeObjects[ c ] ) : objectNodes.end();
        if ( !file.IsNULLOrEmpty() && found != objectNodes.end() )
        {
            for ( size_t p=0; p<baked.reflectionProbes.size(); ++p )
            {
                ASSETCONVERTER::CAssetReflectionProbe& probe = baked.reflectionProbes[ p ];
                if ( probe.node == (*found).second && probe.cubeFile.IsNULLOrEmpty() )
                {
                    probe.cubeFile = file;
                    linked = true;
                    break;
                }
            }
        }
        if ( !linked )
            ++unlinked;
    }
    if ( unlinked > 0 )
    {
        baked.notConverted.SetAttribute( "bakedReflectionProbeCubemaps", unlinked );
        baked.notConverted.SetAttribute( "bakedReflectionProbeCubemapsReason", CORE::CString( "the lighting data names a cube for a probe component that has no reflection probe in the scene "
                                         "(the component is not in the scene, or the probe is left out: see the report), or the file of the cube is not in the package" ) );
    }
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = lighting.notes.AttributeBegin(); a != lighting.notes.AttributeEnd(); ++a )
        baked.notConverted.SetAttribute( (*a).first, (*a).second );

    if ( !baked.pages.empty() || !baked.bindings.empty() || !baked.probeFields.empty() || !baked.reflectionProbes.empty() || baked.notConverted.HasChildren() || baked.notConverted.GetAttCount() > 0 )
        baked.source = "unity";
    return true;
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
