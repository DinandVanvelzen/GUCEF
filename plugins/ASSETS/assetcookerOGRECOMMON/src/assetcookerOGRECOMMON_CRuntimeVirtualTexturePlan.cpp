/*
 *  assetcookerOGRECOMMON: The runtime virtual texture volumes that a cooked scene can hold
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#include "assetcookerOGRECOMMON_CRuntimeVirtualTexturePlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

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

CRuntimeVirtualTexturePlan::CRuntimeVirtualTexturePlan( const ASSETCONVERTER::CAssetScene& scene     ,
                                                        ASSETCONVERTER::CConversionReport& report    ,
                                                        const CORE::CString& sourceName              )
    : m_scene( scene )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_sidecar( GUCEF_NULL )
    , m_nodeNames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexturePlan::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexturePlan::SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames )
{GUCEF_TRACE;

    m_nodeNames = nodeNames;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexturePlan::GetVolumes( TVolumeVector& volumes ) const
{GUCEF_TRACE;

    volumes.clear();

    // the volumes: those of the scene, else those of the sidecar with the nodes found by name
    ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector sources( m_scene.m_runtimeVirtualTextureVolumes );
    if ( sources.empty() && GUCEF_NULL != m_sidecar )
    {
        if ( !ASSETCONVERTER::CConversionSidecar::ReadRuntimeVirtualTextureVolumes( *m_sidecar, sources ) )
            m_report.AddWarning( m_sourceName, "runtime virtual texture volumes", "a volume of the sidecar cannot be read: it is left out" );
        const CORE::CDataNode* list = m_sidecar->FindChild( "runtimeVirtualTextureVolumes" );
        const CORE::CDataNode* entry = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild();
        for ( size_t v=0; v<sources.size(); ++v )
        {
            // the node indices of the model that wrote the sidecar are not those of the intermediate read back
            if ( GUCEF_NULL != entry )
            {
                const CORE::CString nodeName = entry->GetAttributeValueOrChildValueByName( "nodeName" ).AsString();
                const CORE::CString terrainName = entry->GetAttributeValueOrChildValueByName( "terrainNodeName" ).AsString();
                sources[ v ].m_node = nodeName.IsNULLOrEmpty() ? -1 : m_scene.FindNode( nodeName );
                sources[ v ].m_terrainNode = terrainName.IsNULLOrEmpty() ? -1 : m_scene.FindNode( terrainName );
                entry = entry->GetNext();
            }
        }
    }

    CORE::CString::StringVector usedNames;
    for ( size_t v=0; v<sources.size(); ++v )
    {
        const ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume& volume = sources[ v ];
        const CORE::CString subject = volume.m_name.IsNULLOrEmpty() ? "runtime virtual texture volume " + CORE::UInt32ToString( (UInt32) v ) : volume.m_name;
        if ( !IsWord( volume.m_name ) )
        {
            m_report.AddWarning( m_sourceName, subject, "the volume is left out: its name is empty or holds a space, a comma or '=', which the text of the runtime cannot hold" );
            continue;
        }
        bool isUsed = false;
        for ( size_t u=0; u<usedNames.size() && !isUsed; ++u )
            isUsed = usedNames[ u ] == volume.m_name;
        if ( isUsed )
        {
            m_report.AddWarning( m_sourceName, subject, "the volume is left out: an earlier volume has the same name, which the runtime knows it by" );
            continue;
        }
        if ( !( volume.m_size[ 0 ] > 0.0f ) || !( volume.m_size[ 1 ] > 0.0f ) || !( volume.m_size[ 2 ] > 0.0f ) )
        {
            m_report.AddWarning( m_sourceName, subject, "the volume is left out: its size is not above 0 along every axis" );
            continue;
        }
        CIScenePropertySink::TNameMap::const_iterator written = volume.m_node < 0 ? m_nodeNames.end() : m_nodeNames.find( (UInt32) volume.m_node );
        if ( written == m_nodeNames.end() || volume.m_node < 0 || (size_t) volume.m_node >= m_scene.m_nodes.size() )
        {
            m_report.AddWarning( m_sourceName, subject, "the volume is left out: its node is not in the scene file" );
            continue;
        }

        bool hasWorldHeight = volume.HasWorldHeight();
        const bool hasSurface = volume.HasSurface();
        CORE::CString terrainName;
        if ( hasWorldHeight )
        {
            CIScenePropertySink::TNameMap::const_iterator terrain = volume.m_terrainNode < 0 ? m_nodeNames.end() : m_nodeNames.find( (UInt32) volume.m_terrainNode );
            if ( terrain == m_nodeNames.end() )
            {
                m_report.AddWarning( m_sourceName, subject, "the world height of the volume is left out: it has no terrain node in the scene file" );
                hasWorldHeight = false;
            }
            else
            if ( !IsWord( (*terrain).second ) )
            {
                m_report.AddWarning( m_sourceName, subject, "the world height of the volume is left out: the name of its terrain node " + (*terrain).second + " holds a space, a comma or '=', which the text of the runtime cannot hold" );
                hasWorldHeight = false;
            }
            else
                terrainName = (*terrain).second;
        }
        if ( !hasWorldHeight && !hasSurface )
        {
            m_report.AddWarning( m_sourceName, subject, "the volume is left out: nothing is left of what it holds" );
            continue;
        }

        // the size in world metres: along every local axis of the node, the size times the length of that axis of the world matrix
        const MATH::TFloat32Matrix4D world = ASSETCONVERTER::CSceneMath::GetWorld( m_scene, volume.m_node );
        Float32 worldSize[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            worldSize[ a ] = volume.m_size[ a ] * sqrtf( world( 0, a ) * world( 0, a ) + world( 1, a ) * world( 1, a ) + world( 2, a ) * world( 2, a ) );
        }
        if ( !( worldSize[ 0 ] > 0.0f ) || !( worldSize[ 1 ] > 0.0f ) || !( worldSize[ 2 ] > 0.0f ) )
        {
            m_report.AddWarning( m_sourceName, subject, "the volume is left out: the scale of its node leaves it without size" );
            continue;
        }

        CRuntimeVirtualTextureVolume cooked;
        cooked.name = volume.m_name;
        cooked.node = (UInt32) volume.m_node;
        cooked.nodeName = (*written).second;
        for ( UInt32 a=0; a<3; ++a )
        {
            cooked.size[ a ] = volume.m_size[ a ];
            cooked.worldSize[ a ] = worldSize[ a ];
        }
        cooked.terrainNodeName = terrainName;
        cooked.hasWorldHeight = hasWorldHeight;
        cooked.hasSurface = hasSurface;
        cooked.levels = volume.m_levels;
        cooked.resolution = volume.m_resolution;
        cooked.firstLevelSide = volume.m_firstLevelSide;
        cooked.mipCount = volume.m_mipCount;
        cooked.isCompressed = volume.m_isCompressed;
        volumes.push_back( cooked );
        usedNames.push_back( volume.m_name );
        typedef ASSETCONVERTER::CCanonicalJson J;
        m_report.AddInfo( m_sourceName, subject, "runtime virtual texture volume " + cooked.GetKindName() + ", " + J::FormatFloat32( worldSize[ 0 ] ) + " by " + J::FormatFloat32( worldSize[ 1 ] ) + " by " + J::FormatFloat32( worldSize[ 2 ] ) + " metres" );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
