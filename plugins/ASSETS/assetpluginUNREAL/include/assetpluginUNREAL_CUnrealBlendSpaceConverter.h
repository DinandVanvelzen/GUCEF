/*
 *  assetpluginUNREAL: Converts a BlendSpace asset of Unreal into an animation graph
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#include "AssetConverterLib_CAssetAnimationGraph.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H
#include "assetpluginUNREAL_CUnrealBlendSpace.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACE_H ? */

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
 *  Converts a BlendSpace, BlendSpace1D, AimOffsetBlendSpace or AimOffsetBlendSpace1D into a CAssetAnimationGraph with one
 *  blendSpace1D or blendSpace2D node as its root and the axes as float parameters; the graph goes to
 *  CAssetScene::animationGraphs. BuildNode() adds only the node, for the converter of AnimBlueprints.
 *
 *  STUB: filled in by the sub work package WS10g. Until then AddToScene() reports the asset as skipped ("not implemented
 *  yet") and returns false, and BuildNode() returns false.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlendSpaceConverter
{
    public:

    static bool AddToScene( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds the node of the blend space to 'graph' under the id 'nodeId', with the parameters 'parameterX' and 'parameterY'
     *  (an empty name: the parameter of the axis of the blend space). Notes about approximations go to 'notes'.
     */
    static bool BuildNode( const CUnrealBlendSpace& blendSpace, const CUnrealObjectPathResolver& resolver, const CORE::CString& nodeId, const CORE::CString& parameterX, const CORE::CString& parameterY,
                           ASSETCONVERTER::CAssetAnimationGraph& graph, CORE::CString::StringVector& notes );

    /** The name of the animation of an object path: the object name after the last dot, without a sub object suffix */
    static CORE::CString AnimationNameOf( const CORE::CString& objectPath );

    private:
    CUnrealBlendSpaceConverter( void );     /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H ? */
