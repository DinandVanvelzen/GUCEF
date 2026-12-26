/*
 *  assetcookerOGRENEXT: The impostor level of a mesh for OgreNext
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

#include <OgreMesh2.h>

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CImpostorCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImpostorCook::CImpostorCook( const COgreNextCookEnvironment& environment, const ASSETCONVERTER::CAssetScene& scene, OGRECOMMON::COutputNames& names, ASSETCONVERTER::CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report )
    : OGRECOMMON::CImpostorCook( scene, names, textures, profileDir, resourcePath, report, COgreNextCooker::TargetName )
    , m_environment( environment )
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

    return "material.json";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImpostorCook::MakeMaterial( const CORE::CString& materialName, const CORE::CString& definitionResource, bool /* lit */, bool blended ) const
{GUCEF_TRACE;

    // whether it is lit and its atlases come from the definition
    CORE::CDataNode document( "document", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* pbs = GUCEF_NULL;
    if ( blended )
    {
        CORE::CDataNode* macroblock = document.AddChild( "macroblocks", GUCEF_DATATYPE_OBJECT )->AddChild( materialName + "/macro", GUCEF_DATATYPE_OBJECT );
        macroblock->SetAttribute( "cull_mode", CORE::CString( "none" ) );
        macroblock->SetAttribute( "depth_write", false );
        CORE::CDataNode* blendblock = document.AddChild( "blendblocks", GUCEF_DATATYPE_OBJECT )->AddChild( materialName + "/blend", GUCEF_DATATYPE_OBJECT );
        blendblock->SetAttribute( "src_blend_factor", CORE::CString( "src_alpha" ) );
        blendblock->SetAttribute( "dst_blend_factor", CORE::CString( "one_minus_src_alpha" ) );
    }
    pbs = document.AddChild( "pbs", GUCEF_DATATYPE_OBJECT )->AddChild( materialName, GUCEF_DATATYPE_OBJECT );
    // the atlases have no roughness, and the normals of an impostor are those of parts that face any way: a reflection would show at the rim
    pbs->SetAttribute( "workflow", CORE::CString( "specular_ogre" ) );
    CORE::CDataNode* specular = pbs->AddChild( "specular", GUCEF_DATATYPE_OBJECT )->AddChild( "value", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 c=0; c<3; ++c )
        specular->AddValueAsChild( CORE::CVariant( 0.0f ) );
    if ( blended )
    {
        pbs->SetAttribute( "macroblock", materialName + "/macro" );
        pbs->SetAttribute( "blendblock", materialName + "/blend" );
        CORE::CDataNode* transparency = pbs->AddChild( "transparency", GUCEF_DATATYPE_OBJECT );
        transparency->SetAttribute( "mode", CORE::CString( "Fade" ) );
        transparency->SetAttribute( "value", 1.0f );
        transparency->SetAttribute( "use_alpha_from_textures", true );
    }
    pbs->AddChild( "roughness", GUCEF_DATATYPE_OBJECT )->SetAttribute( "value", 1.0f );
    pbs->AddChild( "gucef", GUCEF_DATATYPE_OBJECT )->SetAttribute( "impostor", definitionResource );
    return ASSETCONVERTER::CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::SaveQuad( const ASSETCONVERTER::CAssetScene& quadScene, const CORE::CString& quadName, const CORE::CString& materialName, const OGRECOMMON::CImpostorBaker::SResult& result, const CORE::CString& path )
{GUCEF_TRACE;

    const CMaterialPlanTable plans( quadScene, GetReport() );
    CMeshCooker cooker( m_environment, quadScene, plans, GetReport() );
    CORE::CString::StringVector materialNames;
    materialNames.push_back( materialName );
    if ( !cooker.Build( 0, quadName, materialNames, materialName, PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), GUCEF::vector< UInt32 >() ) || !cooker.GetMesh() )
        return false;
    // the bounds are the box of the sphere of the impostor, whatever the shader draws
    const Ogre::Vector3 centre( result.centre.x, result.centre.y, result.centre.z );
    cooker.GetMesh()->_setBounds( Ogre::Aabb( centre, Ogre::Vector3( result.radius ) ), false );
    cooker.GetMesh()->_setBoundingSphereRadius( centre.length() + result.radius );
    return cooker.Save( path );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
