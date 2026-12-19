/*
 *  assetpluginUNREAL: MaterialParameterCollection assets as parameter collections of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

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

/**
 *  A MaterialParameterCollection as an entry of CAssetScene::parameterCollections named by the object path of the asset,
 *  which is the "collection" that the lowered material graphs name (CUnrealMaterialLowering): the cooker writes the entry
 *  as the ".gupmpc" of the graphs that read it. ScalarParameters give the scalars (DefaultValue, 0 when not stored),
 *  VectorParameters the vectors (the FLinearColor DefaultValue, all zero when not stored). A parameter without a stored
 *  ParameterName is left out with a report line (the default name of the engine is not verified).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealParameterCollectionConverter
{
    public:

    /** Reads the collection export; false with the reason in 'problem'. 'notes' gets the parameters left out. */
    static bool Read( CUnrealPackage& package                                   ,
                      UInt32 exportIndex                                        ,
                      ASSETCONVERTER::CAssetParameterCollection& collection     ,
                      CORE::CString::StringVector& notes                        ,
                      CORE::CString& problem                                    );

    /** Adds the collection export to the scene once (by its object path); its index in CAssetScene::parameterCollections, -1 when it cannot be read */
    static Int32 AddToScene( CUnrealPackage& package                     ,
                             UInt32 exportIndex                          ,
                             ASSETCONVERTER::CAssetScene& scene          ,
                             ASSETCONVERTER::CConversionReport& report   );

    /** Resolves the collection of the object path in the pack and adds it as AddToScene() does; -1 when it is not there or cannot be read */
    static Int32 AddCollectionOfPath( const CORE::CString& objectPath               ,
                                      const CUnrealObjectPathResolver& resolver     ,
                                      ASSETCONVERTER::CAssetScene& scene            ,
                                      ASSETCONVERTER::CConversionReport& report     );

    /** Adds the collections that the entries of "collections" of the graph name (except the engine's own "gucef:" ones); the number in the scene after the call */
    static UInt32 AddCollectionsOfGraph( const ASSETCONVERTER::CAssetMaterialGraph& graph   ,
                                         const CUnrealObjectPathResolver& resolver          ,
                                         ASSETCONVERTER::CAssetScene& scene                 ,
                                         ASSETCONVERTER::CConversionReport& report          );

    /** The index of the collection of the object path in the scene, or -1 */
    static Int32 FindCollection( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath );

    private:

    CUnrealParameterCollectionConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H ? */
