/*
 *  assetcookerOGRE: The impostor level of a mesh for Ogre 1.x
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
#include <algorithm>

#include "Ogre.h"

#ifndef GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#include "assetcookerOGRE_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H ? */

#include "assetcookerOGRE_CImpostorCook.h"

#ifdef far
#undef far
#endif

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImpostorCook::CImpostorCook( const ASSETCONVERTER::CAssetScene& scene, OGRECOMMON::COutputNames& names, ASSETCONVERTER::CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report )
    : OGRECOMMON::CImpostorCook( scene, names, textures, profileDir, resourcePath, report, "ogre" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorCook::~CImpostorCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CImpostorCook::GetMaterialExtension( void ) const
{GUCEF_TRACE;

    return "material";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImpostorCook::MakeMaterialScript( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended )
{GUCEF_TRACE;

    CORE::CString text = "material \"" + materialName + "\"\n{\n    technique\n    {\n        pass\n        {\n            cull_hardware none\n";
    if ( blended )
        text += "            scene_blend alpha_blend\n            depth_write off\n";
    if ( !lit )
        text += "            lighting off\n";
    else
        // the roughness, the metalness: the lighting that the cooked materials have, without a shine
        text += "            specular 1 0 0 1 0\n";
    text += "            rtshader_system\n            {\n";
    if ( lit )
        text += "                lighting_stage metal_roughness\n";
    text += "                gucef_impostor definition \"" + definitionResource + "\"\n            }\n        }\n    }\n}\n";
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImpostorCook::MakeMaterial( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended ) const
{GUCEF_TRACE;

    return MakeMaterialScript( materialName, definitionResource, lit, blended );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::SaveQuad( const ASSETCONVERTER::CAssetScene& quadScene, const CORE::CString& quadName, const CORE::CString& materialName, const OGRECOMMON::CImpostorBaker::SResult& result, const CORE::CString& path )
{GUCEF_TRACE;

    Ogre::DefaultHardwareBufferManagerBase buffers;
    CMeshCooker cooker( quadScene, GetReport() );
    cooker.SetBufferManager( &buffers );
    CORE::CString::StringVector materialNames;
    materialNames.push_back( materialName );
    if ( !cooker.Build( 0, quadName, materialNames, materialName, -1, Ogre::SkeletonPtr(), GUCEF::vector< UInt32 >() ) )
        return false;

    // the bounds are the box of the sphere of the impostor, whatever the shader draws
    const Ogre::Vector3 low( result.centre.x - result.radius, result.centre.y - result.radius, result.centre.z - result.radius );
    const Ogre::Vector3 high( result.centre.x + result.radius, result.centre.y + result.radius, result.centre.z + result.radius );
    const Ogre::Vector3 far( std::max( fabsf( low.x ), fabsf( high.x ) ), std::max( fabsf( low.y ), fabsf( high.y ) ), std::max( fabsf( low.z ), fabsf( high.z ) ) );
    cooker.GetMesh()->_setBounds( Ogre::AxisAlignedBox( low, high ), false );
    cooker.GetMesh()->_setBoundingSphereRadius( far.length() );

    return cooker.Save( path );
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
