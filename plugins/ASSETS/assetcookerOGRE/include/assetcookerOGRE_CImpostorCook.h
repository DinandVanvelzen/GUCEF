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

#ifndef GUCEF_ASSETCOOKER_OGRE_CIMPOSTORCOOK_H
#define GUCEF_ASSETCOOKER_OGRE_CIMPOSTORCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H
#include "assetcookerOGRECOMMON_CImpostorCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The impostor level of a mesh for Ogre 1.x (OGRECOMMON::CImpostorCook): the last manual level of the mesh (CLodCooker::AppendManualLevel) */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CImpostorCook : public OGRECOMMON::CImpostorCook
{
    public:

    /** The parameters are those of the class it derives from */
    CImpostorCook( const ASSETCONVERTER::CAssetScene& scene, OGRECOMMON::COutputNames& names, ASSETCONVERTER::CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report );

    virtual ~CImpostorCook() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The material script of the impostor level: lit with the normal atlas when the definition has one, else unlit; 'blended' draws it
     *  with alpha blending and without depth write. Both sides are drawn: the square that the shader makes has no fixed winding.
     */
    static CORE::CString MakeMaterialScript( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended = false );

    protected:

    virtual CORE::CString GetMaterialExtension( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString MakeMaterial( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveQuad( const ASSETCONVERTER::CAssetScene& quadScene, const CORE::CString& quadName, const CORE::CString& materialName, const OGRECOMMON::CImpostorBaker::SResult& result, const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CImpostorCook( const CImpostorCook& src );              /**< not implemented */
    CImpostorCook& operator=( const CImpostorCook& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CIMPOSTORCOOK_H ? */
