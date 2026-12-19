/*
 *  assetcookerOGRE: Cooks the runtime virtual texture volumes of a scene of an asset of the intermediate into node user data of the DotScene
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CSCENEMATH_H
#include "assetcookerOGRE_CSceneMath.h"
#define GUCEF_ASSETCOOKER_OGRE_CSCENEMATH_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CSCENEMATH_H ? */

#include "assetcookerOGRE_CRuntimeVirtualTextureCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/** Whether a name can be one word of the text of the user data: not empty, no whitespace, no '=' and no ',' */
static bool
IsWord( const CORE::CString& name )
{GUCEF_TRACE;

    return !name.IsNULLOrEmpty() && 0 == name.GetCharactersCount( " \t\r\n=,", 6 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRuntimeVirtualTextureCook::CRuntimeVirtualTextureCook( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_sidecar( GUCEF_NULL )
    , m_nodeNames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTextureCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTextureCook::SetNodeNames( const CDotSceneWriter::TNameMap& nodeNames )
{GUCEF_TRACE;

    m_nodeNames = nodeNames;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRuntimeVirtualTextureCook::MakeText( const CORE::CString& name, const Float32 size[ 3 ], const CORE::CString& terrainNodeName, const ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume& volume, bool hasWorldHeight, bool hasSurface )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CCanonicalJson J;
    CORE::CString text = name + " size=" + J::FormatFloat32( size[ 0 ] ) + "," + J::FormatFloat32( size[ 1 ] ) + "," + J::FormatFloat32( size[ 2 ] );
    if ( !terrainNodeName.IsNULLOrEmpty() )
        text += " terrain=" + terrainNodeName;
    const ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::EKind kind = hasWorldHeight ? ( hasSurface ? ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE : ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT )
                                                                                          : ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_SURFACE;
    text += " type=" + ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::GetKindName( kind );
    if ( hasSurface )
    {
        if ( volume.levels > 0 )
            text += " levels=" + CORE::UInt32ToString( volume.levels );
        if ( volume.resolution > 0 )
            text += " resolution=" + CORE::UInt32ToString( volume.resolution );
        if ( volume.firstLevelSide > 0.0f )
            text += " firstLevelSide=" + J::FormatFloat32( volume.firstLevelSide );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTextureCook::Cook( CDotSceneWriter& dotScene )
{GUCEF_TRACE;

    // the volumes: those of the scene, else those of the sidecar with the nodes found by name
    ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector volumes( m_scene.runtimeVirtualTextureVolumes );
    if ( volumes.empty() && GUCEF_NULL != m_sidecar )
    {
        if ( !ASSETCONVERTER::CConversionSidecar::ReadRuntimeVirtualTextureVolumes( *m_sidecar, volumes ) )
            m_report.AddWarning( SourceName, "runtime virtual texture volumes", "a volume of the sidecar cannot be read: it is left out" );
        const CORE::CDataNode* list = m_sidecar->FindChild( "runtimeVirtualTextureVolumes" );
        const CORE::CDataNode* entry = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild();
        for ( size_t v=0; v<volumes.size(); ++v )
        {
            // the node indices of the model that wrote the sidecar are not those of the intermediate read back
            if ( GUCEF_NULL != entry )
            {
                const CORE::CString nodeName = entry->GetAttributeValueOrChildValueByName( "nodeName" ).AsString();
                const CORE::CString terrainName = entry->GetAttributeValueOrChildValueByName( "terrainNodeName" ).AsString();
                volumes[ v ].node = nodeName.IsNULLOrEmpty() ? -1 : m_scene.FindNode( nodeName );
                volumes[ v ].terrainNode = terrainName.IsNULLOrEmpty() ? -1 : m_scene.FindNode( terrainName );
                entry = entry->GetNext();
            }
        }
    }

    UInt32 cooked = 0;
    CORE::CString::StringVector usedNames;
    for ( size_t v=0; v<volumes.size(); ++v )
    {
        const ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume& volume = volumes[ v ];
        const CORE::CString subject = volume.name.IsNULLOrEmpty() ? "runtime virtual texture volume " + CORE::UInt32ToString( (UInt32) v ) : volume.name;
        if ( !IsWord( volume.name ) )
        {
            m_report.AddWarning( SourceName, subject, "the volume is left out: its name is empty or holds a space, a comma or '=', which the text of the runtime cannot hold" );
            continue;
        }
        bool isUsed = false;
        for ( size_t u=0; u<usedNames.size() && !isUsed; ++u )
            isUsed = usedNames[ u ] == volume.name;
        if ( isUsed )
        {
            m_report.AddWarning( SourceName, subject, "the volume is left out: an earlier volume has the same name, which the runtime knows it by" );
            continue;
        }
        if ( !( volume.size[ 0 ] > 0.0f ) || !( volume.size[ 1 ] > 0.0f ) || !( volume.size[ 2 ] > 0.0f ) )
        {
            m_report.AddWarning( SourceName, subject, "the volume is left out: its size is not above 0 along every axis" );
            continue;
        }
        CDotSceneWriter::TNameMap::const_iterator written = volume.node < 0 ? m_nodeNames.end() : m_nodeNames.find( (UInt32) volume.node );
        if ( written == m_nodeNames.end() || volume.node < 0 || (size_t) volume.node >= m_scene.nodes.size() )
        {
            m_report.AddWarning( SourceName, subject, "the volume is left out: its node is not in the scene file" );
            continue;
        }

        bool hasWorldHeight = volume.HasWorldHeight();
        const bool hasSurface = volume.HasSurface();
        CORE::CString terrainName;
        if ( hasWorldHeight )
        {
            CDotSceneWriter::TNameMap::const_iterator terrain = volume.terrainNode < 0 ? m_nodeNames.end() : m_nodeNames.find( (UInt32) volume.terrainNode );
            if ( terrain == m_nodeNames.end() )
            {
                m_report.AddWarning( SourceName, subject, "the world height of the volume is left out: it has no terrain node in the scene file" );
                hasWorldHeight = false;
            }
            else
            if ( !IsWord( (*terrain).second ) )
            {
                m_report.AddWarning( SourceName, subject, "the world height of the volume is left out: the name of its terrain node " + (*terrain).second + " holds a space, a comma or '=', which the text of the runtime cannot hold" );
                hasWorldHeight = false;
            }
            else
                terrainName = (*terrain).second;
        }
        if ( !hasWorldHeight && !hasSurface )
        {
            m_report.AddWarning( SourceName, subject, "the volume is left out: nothing is left of what it holds" );
            continue;
        }

        // the size in world metres: along every local axis of the node, the size times the length of that axis of the world matrix
        const Ogre::Affine3 world = CSceneMath::GetWorld( m_scene, volume.node );
        Float32 worldSize[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            const Ogre::Vector3 axis( world[ 0 ][ a ], world[ 1 ][ a ], world[ 2 ][ a ] );
            worldSize[ a ] = volume.size[ a ] * (Float32) axis.length();
        }
        if ( !( worldSize[ 0 ] > 0.0f ) || !( worldSize[ 1 ] > 0.0f ) || !( worldSize[ 2 ] > 0.0f ) )
        {
            m_report.AddWarning( SourceName, subject, "the volume is left out: the scale of its node leaves it without size" );
            continue;
        }

        // the corner node: at minus half the size along the local axes of the node (the scale of the node and its parents applies to it as to the box)
        typedef ASSETCONVERTER::CCanonicalJson J;
        const CORE::CString cornerName = (*written).second + ".rvt";
        const CORE::CString text = MakeText( volume.name, worldSize, terrainName, volume, hasWorldHeight, hasSurface );
        CORE::CString xml;
        xml += "<node name=\"" + CDotSceneWriter::Escape( cornerName ) + "\">\n";
        xml += "    <position x=\"" + J::FormatFloat32( -0.5f * volume.size[ 0 ] ) + "\" y=\"" + J::FormatFloat32( -0.5f * volume.size[ 1 ] ) + "\" z=\"" + J::FormatFloat32( -0.5f * volume.size[ 2 ] ) + "\" />\n";
        xml += "    <userData>\n";
        xml += "        <property type=\"str\" name=\"rvt\" data=\"" + CDotSceneWriter::Escape( text ) + "\" />\n";
        xml += "    </userData>\n";
        xml += "</node>\n";
        dotScene.SetNodeChildXml( (UInt32) volume.node, xml );
        usedNames.push_back( volume.name );
        ++cooked;
        m_report.AddInfo( SourceName, subject, "runtime virtual texture volume " + ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::GetKindName( hasWorldHeight ? ( hasSurface ? ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE : ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT ) : ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_SURFACE ) +
                          ", " + J::FormatFloat32( worldSize[ 0 ] ) + " by " + J::FormatFloat32( worldSize[ 1 ] ) + " by " + J::FormatFloat32( worldSize[ 2 ] ) + " metres" );
    }
    return cooked;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
