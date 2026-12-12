/*
 *  assetpluginUNREAL: Bakes the material graphs of particle materials into textures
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCONVERTER_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define GUCEF_ASSETCONVERTER_CASSETSCENE_H
#endif /* GUCEF_ASSETCONVERTER_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETCONVERTER_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define GUCEF_ASSETCONVERTER_CCONVERSIONREPORT_H
#endif /* GUCEF_ASSETCONVERTER_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CUnrealObjectPathResolver;
class CIUnrealOodleProvider;

/**
 *  Gives the materials of the particle systems of a scene the picture their material graph draws on a particle: the
 *  colour output (EmissiveColor, else BaseColor) and the opacity (Opacity of a translucent or additive material,
 *  OpacityMask of a masked one) are evaluated over the texture coordinates of the quad and written as one RGBA texture,
 *  which becomes the base colour texture of the material.
 *
 *  - The particle colour is white while baking: the renderer multiplies the texture with it, as the graph usually does.
 *  - Colours above 1 (emissive strength) are compressed into 0..1 with the brightest value at 1, so the shape of a bright
 *    glow stays.
 *  - A graph that samples a flipbook is baked as a sheet of the frames the particles play (their sub image size); the
 *    particles of a graph without one show the whole picture (their texture sheet is switched off), as in Unreal.
 *  - Time is 0 and the scene is left out (CUnrealMaterialGraphEvaluator); what that changes is in the report.
 *  - A graph that cannot be evaluated keeps the texture the material mapper chose, and the report says why.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealParticleMaterialBaker
{
    public:

    /** @return the number of materials baked */
    static UInt32 Bake( const CUnrealObjectPathResolver& resolver        ,
                        CIUnrealOodleProvider* provider                  ,
                        const CORE::CString& folder                      ,
                        ASSETCONVERTER::CAssetScene& scene               ,
                        ASSETCONVERTER::CConversionReport& report        );

    private:

    CUnrealParticleMaterialBaker( void );   /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H ? */
