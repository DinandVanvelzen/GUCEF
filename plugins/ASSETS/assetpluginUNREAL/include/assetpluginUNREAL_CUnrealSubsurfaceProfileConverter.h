/*
 *  assetpluginUNREAL: SubsurfaceProfile assets as subsurface profiles of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H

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
 *  A SubsurfaceProfile as an entry of CAssetScene::subsurfaceProfiles named by the object path of the asset, which is the
 *  "subsurfaceProfile" that the lowered material graphs name (CUnrealMaterialLowering); the cooker writes the entry as the
 *  ".gupsss" of the graphs that use it.
 *
 *  The struct "Settings" (FSubsurfaceProfileStruct) of the asset stores only the fields that differ from the defaults of the
 *  engine; Epic does not publish those defaults, so a field that the asset does not store is taken from the optional
 *  'defaults' tree (the entry "subsurfaceProfileDefaults" of the settings of the conversion: the fields of the struct by
 *  their names of the engine, values of the engine version that made the pack, colours as r, g, b attributes or children).
 *  Without it the profile is refused with the fields it lacks named.
 *
 *  What is converted: the Burley profile (bEnableBurley) with the mean free path parametrisation (bEnableMeanFreePath) and
 *  WorldUnitScale 1, where the mean free path in centimetres is MeanFreePathColor times MeanFreePathDistance. Refused by name:
 *  the separable profile (ScatterRadius, SubsurfaceColor, FalloffColor: CSubsurfaceProfile has the Burley model only), the
 *  diffuse mean free path parametrisation, and a WorldUnitScale other than 1 (how it combines with MeanFreePathDistance is
 *  not stated by Epic).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSubsurfaceProfileConverter
{
    public:

    /** The name of the entry of the settings of the conversion that holds the defaults of the engine of the fields the asset does not store */
    static const char* const DefaultsSettingName;

    /**
     *  Converts the "Settings" struct of the asset (the tree of CUnrealPropertyReader) with the defaults tree (may be null);
     *  false with the reason, naming the fields that are lacking or not convertible, in 'problem'. The name of 'profile' is not set.
     */
    static bool Convert( const CORE::CDataNode& settings                        ,
                         const CORE::CDataNode* defaults                        ,
                         ASSETCONVERTER::CAssetSubsurfaceProfile& profile       ,
                         CORE::CString& problem                                 );

    /** Reads the profile export; false with the reason in 'problem'. The name is the object path of the export. */
    static bool Read( CUnrealPackage& package                                   ,
                      UInt32 exportIndex                                        ,
                      const CORE::CDataNode* defaults                           ,
                      ASSETCONVERTER::CAssetSubsurfaceProfile& profile          ,
                      CORE::CString& problem                                    );

    /** Adds the profile export to the scene once (by its object path); its index in CAssetScene::subsurfaceProfiles, -1 when it cannot be converted (reported) */
    static Int32 AddToScene( CUnrealPackage& package                     ,
                             UInt32 exportIndex                          ,
                             ASSETCONVERTER::CAssetScene& scene          ,
                             ASSETCONVERTER::CConversionReport& report   );

    /**
     *  Resolves the profile of the object path in the pack and adds it as AddToScene() does; -1 with the reason in 'problem' when
     *  it is not in the pack or cannot be converted (not reported: the caller decides what the refusal means for the material)
     */
    static Int32 AddProfileOfPath( const CORE::CString& objectPath               ,
                                   const CUnrealObjectPathResolver& resolver     ,
                                   ASSETCONVERTER::CAssetScene& scene            ,
                                   CORE::CString& problem                        );

    /** The index of the profile of the object path in the scene, or -1 */
    static Int32 FindProfile( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath );

    private:

    CUnrealSubsurfaceProfileConverter( void );    /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H ? */
