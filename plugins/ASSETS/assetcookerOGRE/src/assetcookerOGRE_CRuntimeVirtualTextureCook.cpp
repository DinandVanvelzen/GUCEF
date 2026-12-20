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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#include "assetcookerOGRECOMMON_CRuntimeVirtualTexturePlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H ? */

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
CRuntimeVirtualTextureCook::MakeText( const OGRECOMMON::CRuntimeVirtualTextureVolume& volume )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CCanonicalJson J;
    CORE::CString text = volume.name + " size=" + J::FormatFloat32( volume.worldSize[ 0 ] ) + "," + J::FormatFloat32( volume.worldSize[ 1 ] ) + "," + J::FormatFloat32( volume.worldSize[ 2 ] );
    if ( !volume.terrainNodeName.IsNULLOrEmpty() )
        text += " terrain=" + volume.terrainNodeName;
    text += " type=" + volume.GetKindName();
    if ( volume.hasSurface )
    {
        if ( volume.levels > 0 )
            text += " levels=" + CORE::UInt32ToString( volume.levels );
        if ( volume.resolution > 0 )
            text += " resolution=" + CORE::UInt32ToString( volume.resolution );
        if ( volume.firstLevelSide > 0.0f )
            text += " firstLevelSide=" + J::FormatFloat32( volume.firstLevelSide );
        if ( volume.mipCount > 0 )
            text += " mips=" + CORE::UInt32ToString( volume.mipCount );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTextureCook::Cook( CDotSceneWriter& dotScene )
{GUCEF_TRACE;

    OGRECOMMON::CRuntimeVirtualTexturePlan plan( m_scene, m_report, SourceName );
    if ( GUCEF_NULL != m_sidecar )
        plan.SetSidecar( *m_sidecar );
    plan.SetNodeNames( m_nodeNames );
    OGRECOMMON::CRuntimeVirtualTexturePlan::TVolumeVector volumes;
    plan.GetVolumes( volumes );
    for ( size_t v=0; v<volumes.size(); ++v )
    {
        // the corner node: at minus half the size along the local axes of the node (the scale of the node and its parents applies to it as to the box)
        typedef ASSETCONVERTER::CCanonicalJson J;
        const OGRECOMMON::CRuntimeVirtualTextureVolume& volume = volumes[ v ];
        CORE::CString xml;
        xml += "<node name=\"" + CDotSceneWriter::Escape( volume.nodeName + ".rvt" ) + "\">\n";
        xml += "    <position x=\"" + J::FormatFloat32( -0.5f * volume.size[ 0 ] ) + "\" y=\"" + J::FormatFloat32( -0.5f * volume.size[ 1 ] ) + "\" z=\"" + J::FormatFloat32( -0.5f * volume.size[ 2 ] ) + "\" />\n";
        xml += "    <userData>\n";
        xml += "        <property type=\"str\" name=\"rvt\" data=\"" + CDotSceneWriter::Escape( MakeText( volume ) ) + "\" />\n";
        xml += "    </userData>\n";
        xml += "</node>\n";
        dotScene.SetNodeChildXml( volume.node, xml );
    }
    return (UInt32) volumes.size();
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
