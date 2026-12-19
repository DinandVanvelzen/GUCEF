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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CIMPOSTORCOOK_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CIMPOSTORCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H
#include "assetcookerOGRECOMMON_CImpostorCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

class COgreNextCookEnvironment;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The impostor level of a mesh for OgreNext (OGRECOMMON::CImpostorCook). A level of a mesh of OgreNext has the material of the mesh, so the impostor is a
 *  mesh of its own, the last of 'lodMeshes' of the nodes that show the mesh. Its datablock names the definition in its member "gucef"
 *  (COgreNextImpostorMaterial).
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CImpostorCook : public OGRECOMMON::CImpostorCook
{
    public:

    /** The parameters are those of the class it derives from; the environment has to outlive the cook */
    CImpostorCook( const COgreNextCookEnvironment& environment, const ASSETCONVERTER::CAssetScene& scene, OGRECOMMON::COutputNames& names, ASSETCONVERTER::CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report );

    virtual ~CImpostorCook() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual CORE::CString GetMaterialExtension( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString MakeMaterial( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveQuad( const ASSETCONVERTER::CAssetScene& quadScene, const CORE::CString& quadName, const CORE::CString& materialName, const OGRECOMMON::CImpostorBaker::SResult& result, const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CImpostorCook( const CImpostorCook& src );              /**< not implemented */
    CImpostorCook& operator=( const CImpostorCook& src );   /**< not implemented */

    const COgreNextCookEnvironment& m_environment;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CIMPOSTORCOOK_H ? */
