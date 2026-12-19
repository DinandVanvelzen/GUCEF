/*
 *  assetpluginUNREAL: CurveFloat, CurveVector, CurveLinearColor and the curves of a CurveLinearColorAtlas as curves of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H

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
 *  The curve assets of Unreal as CAssetCurve entries of CAssetScene::curves, named by the object path of the asset:
 *  CurveFloat (FloatCurve: one channel), CurveVector (FloatCurves[0..2]: three channels) and CurveLinearColor
 *  (FloatCurves[0..3]: red, green, blue, alpha). The FRichCurve keys are taken as stored (time, value, interpolation,
 *  tangent mode, arrive and leave tangents); a channel without keys has the value the engine evaluates for it: the stored
 *  DefaultValue unless it is the 'not set' value MAX_flt, else 0, and 1 for an alpha channel without keys.
 *
 *  Refused by name, the curve is not added (the evaluation rule of the engine is not verified for them):
 *  - keys with the interpolation RCIM_None;
 *  - keys with weighted tangents (RCTWM_WeightedArrive, RCTWM_WeightedLeave, RCTWM_WeightedBoth);
 *  - the extrapolations RCCE_Linear and RCCE_None (RCCE_Constant, RCCE_Cycle, RCCE_CycleWithOffset and RCCE_Oscillate are taken);
 *  - colour adjustments of a CurveLinearColor that are not the defaults (AdjustHue 0, AdjustSaturation 1,
 *    AdjustBrightness 1, AdjustBrightnessCurve 1, AdjustVibrance 0, AdjustMinAlpha 0, AdjustMaxAlpha 1): the order in which
 *    the engine applies them is not verified.
 *
 *  A CurveLinearColorAtlas is a texture of the rows of its GradientCurves: the dispatch converts the texture, AddAtlasCurves()
 *  adds the curves of the rows that are in the pack.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealCurveConverter
{
    public:

    /** Whether exports of the class are curves this converter reads: CurveFloat, CurveVector, CurveLinearColor */
    static bool IsCurveClass( const CORE::CString& className );

    /** Reads the curve export; false with the reason in 'problem' when it cannot be read or holds what is refused */
    static bool Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetCurve& curve, CORE::CString& problem );

    /**
     *  Adds the curve export to the scene once (by its object path); 'curveIndex' is the index in CAssetScene::curves.
     *  False (with the reason in the report) when it cannot be read or is refused.
     */
    static bool AddToScene( CUnrealPackage& package                     ,
                            UInt32 exportIndex                          ,
                            ASSETCONVERTER::CAssetScene& scene          ,
                            ASSETCONVERTER::CConversionReport& report   ,
                            Int32& curveIndex                           );

    /** Resolves the curve asset of the object path in the pack and adds it as AddToScene() does; -1 when it is not there or not added */
    static Int32 AddCurveOfPath( const CORE::CString& objectPath               ,
                                 const CUnrealObjectPathResolver& resolver     ,
                                 ASSETCONVERTER::CAssetScene& scene            ,
                                 ASSETCONVERTER::CConversionReport& report     );

    /** Adds the curves of the rows (GradientCurves) of a CurveLinearColorAtlas export that are in the pack; the number added */
    static UInt32 AddAtlasCurves( CUnrealPackage& package                       ,
                                  UInt32 exportIndex                            ,
                                  const CUnrealObjectPathResolver& resolver     ,
                                  ASSETCONVERTER::CAssetScene& scene            ,
                                  ASSETCONVERTER::CConversionReport& report     );

    /** The index of the curve of the object path in the scene, or -1 */
    static Int32 FindCurve( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath );

    private:

    CUnrealCurveConverter( void );    /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H ? */
