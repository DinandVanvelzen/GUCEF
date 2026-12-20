/*
 *  assetcookerOGRENEXT: The cooked material graphs of a scene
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#include "assetcookerOGRENEXT_CMaterialGraphFacts.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The cooked material graphs of the materials of a scene. They are cooked before the meshes and datablocks, which depend on what the graphs read */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialGraphSet
{
    public:

    CMaterialGraphSet( void );

    /** Cooks the graphs of the materials, whose cooked names are 'materialNames', but not those that only the 'decals' have: CDecalArrayCook runs them.
     *  The outputs of a graph that the PBS does not have are reported */
    void Cook( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CORE::CString::StringVector& materialNames, OGRECOMMON::CMaterialGraphCook& cook, ASSETCONVERTER::CConversionReport& report );

    /** NULL for a material that has no cooked graph */
    const OGRECOMMON::CMaterialGraphCook::SCookedGraph* GetGraph( Int32 materialIndex ) const;

    /** Whether the material has a cooked graph that is not made of its plain values */
    bool HasOwnGraph( Int32 materialIndex ) const;

    /** NULL for a material that has no cooked graph */
    const CMaterialGraphFacts* GetFacts( Int32 materialIndex ) const;

    /** The resource names of the files of the textures of the graphs, each once */
    const CORE::CString::StringVector& GetTextureFiles( void ) const;

    /** The resource names of the graphs and of the collections and profiles they name, each once */
    const CORE::CString::StringVector& GetFiles( void ) const;

    private:

    class SEntry
    {
        public:

        OGRECOMMON::CMaterialGraphCook::SCookedGraph graph;
        CMaterialGraphFacts facts;
    };
    typedef GUCEF::map< Int32, SEntry > TEntryMap;

    static void AddNames( const CORE::CString::StringVector& names, CORE::CString::StringVector& all );

    private:

    TEntryMap m_entries;    /**< by the index of the material */
    CORE::CString::StringVector m_textureFiles;
    CORE::CString::StringVector m_files;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H ? */
