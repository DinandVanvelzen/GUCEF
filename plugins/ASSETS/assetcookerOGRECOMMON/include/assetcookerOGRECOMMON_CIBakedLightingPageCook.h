/*
 *  assetcookerOGRECOMMON: The lightmap pages of a line that does not read them as the bake has them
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Makes the textures of all lightmap pages of a scene at once: CBakedLightingCook leaves them to it, for a line that does not read them as the bake has them */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CIBakedLightingPageCook
{
    public:

    /** The files of a page: VFS paths, empty for none */
    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP SPageFiles
    {
        public:

        CORE::CString light;            /**< the light or the shadow map of the page */
        CORE::CString direction;
        CORE::CString skyOcclusion;
        CORE::CString aoMask;
    };
    typedef GUCEF::vector< SPageFiles > TPageFilesVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    virtual ~CIBakedLightingPageCook() {}

    /**
     *  Writes the textures and sets the encodings, textures and sizes of the pages of the definition; the places and coefficients of the bindings change with them.
     *  @param files per page of the definition
     *  @param sceneStem the stem of the cooked scene
     *  @param definition has the pages with the encodings of the bake, and the bindings
     *  @param instanceBiases the blocks of the instance biases, which are in units of a page like the places of the bindings
     *  @param biasBlocks per binding the index in 'instanceBiases' + 1, 0 for none
     *  @param written gets the resource names of the textures
     *  @return false when a file cannot be written. A page that cannot be made keeps an empty texture
     */
    virtual bool CookPages( const TPageFilesVector& files                                  ,
                            const CORE::CString& sceneStem                                 ,
                            MATERIAL::CBakedLightingDefinition& definition                 ,
                            MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases ,
                            const TUInt32Vector& biasBlocks                                ,
                            CFoliageCook::TFileCallback addFile                            ,
                            void* context                                                  ,
                            CORE::CString::StringVector& written                           ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H ? */
