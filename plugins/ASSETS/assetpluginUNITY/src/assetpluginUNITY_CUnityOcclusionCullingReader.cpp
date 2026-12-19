/*
 *  the reader of the precomputed occlusion culling data of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityOcclusionCullingReader.h"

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

bool
CUnityOcclusionCullingReader::Read( const CUnityYamlFile& file, CORE::CDataNode& notConverted, CORE::CString& problem )
{GUCEF_TRACE;

    const CUnityYamlDocument* document = file.FindFirstOfClass( OcclusionCullingDataClassId );
    if ( GUCEF_NULL == document )
    {
        problem = "the file has no OcclusionCullingData";
        return false;
    }
    const CORE::CDataNode& body = document->body;

    UInt32 pvsBytes = 0;
    if ( GUCEF_NULL != body.FindChild( "m_PVSData" ) || CUnityYamlReader::HasScalar( body, "m_PVSData" ) )
    {
        GUCEF::vector< UInt8 > bytes;
        if ( !CUnityYamlReader::GetByteArray( body, "m_PVSData", bytes ) )
        {
            problem = "m_PVSData cannot be read";
            return false;
        }
        pvsBytes = (UInt32) bytes.size();
    }

    CUnityYamlReader::TNodeList scenes, renderers, portals;
    CUnityYamlReader::GetItems( body.FindChild( "m_Scenes" ), scenes );
    CUnityYamlReader::GetItems( body.FindChild( "m_StaticRenderers" ), renderers );
    CUnityYamlReader::GetItems( body.FindChild( "m_Portals" ), portals );

    notConverted.SetAttribute( "occlusionCullingPvsBytes", pvsBytes );
    notConverted.SetAttribute( "occlusionCullingScenes", (UInt32) scenes.size() );
    notConverted.SetAttribute( "occlusionCullingStaticRenderers", (UInt32) renderers.size() );
    notConverted.SetAttribute( "occlusionCullingPortals", (UInt32) portals.size() );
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
