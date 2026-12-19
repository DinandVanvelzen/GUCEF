/*
 *  the baked lighting of a Unity scene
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

#include "assetpluginUNITY_CUnityLightingData.h"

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

CUnityLightingData::SLightmap::SLightmap( void )
    : lightmap()
    , dirLightmap()
    , shadowMask()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityLightingData::SRenderer::SRenderer( void )
    : targetObject( 0 )
    , targetPrefab( 0 )
    , lightmapIndex( 65535 )
    , lightmapIndexDynamic( 65535 )
{GUCEF_TRACE;

    lightmapST[ 0 ] = lightmapST[ 1 ] = 1.0f;
    lightmapST[ 2 ] = lightmapST[ 3 ] = 0.0f;
    lightmapSTDynamic[ 0 ] = lightmapSTDynamic[ 1 ] = 1.0f;
    lightmapSTDynamic[ 2 ] = lightmapSTDynamic[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnityLightingData::SLight::SLight( void )
    : targetObject( 0 )
    , targetPrefab( 0 )
    , probeOcclusionLightIndex( -1 )
    , occlusionMaskChannel( -1 )
    , lightmapBakeType( 4 )
    , mixedLightingMode( 0 )
    , isBaked( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityLightingData::CUnityLightingData( void )
    : lightmaps()
    , renderers()
    , lights()
    , lightmapsMode( 0 )
    , hasAmbientProbe( false )
    , lightProbes()
    , bakedReflectionProbeCubemaps()
    , bakedReflectionProbeObjects()
    , bakedReflectionProbePrefabs()
    , notes( "notes", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<27; ++i )
        bakedAmbientProbe[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityLightingData::GetLightmappedRendererCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t r=0; r<renderers.size(); ++r )
        if ( renderers[ r ].lightmapIndex >= 0 && renderers[ r ].lightmapIndex < FirstInvalidLightmapIndex )
            ++count;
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
