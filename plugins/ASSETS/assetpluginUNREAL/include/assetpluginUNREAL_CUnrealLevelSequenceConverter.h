/*
 *  assetpluginUNREAL: Puts a LevelSequence into the scene as node animation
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#include "assetpluginUNREAL_CUnrealMovieScene.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H ? */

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
 *  Converts a CUnrealMovieScene into a root node named after the sequence with a node per object binding, and one animation named after
 *  the sequence. The scene uses the coordinate system of static content (CUnrealStaticMeshConverter::GetCoordinateSystem()) when it
 *  holds nothing else.
 *
 *  Spawnables: the node carries the components of the object template that are static meshes (a child node per component with its
 *  relative transform and the mesh of the component read through the resolver) and the camera components (extras "camera"). Possessables
 *  are bound to objects of a level that the package cannot load: the node has the identity transform and the extras "possessedObject"
 *  with the object path of the binding; this is reported. The binding of sequences to nodes of a converted level is not done.
 *
 *  Transform tracks become translation, rotation and scale channels of the node: every frame of the display rate from the start to the
 *  end of the union of the sections is a linear key; a tick before a section holds the first value of the section, a tick after it the
 *  last value (Sequencer holds the edge values of the first and last section). Channels that no section keys use 0 (scale 1). Times are
 *  seconds of the sequence. Float and double property tracks are kept as keys in the extras "propertyCurves" of the node, the camera
 *  cuts in the extras "cameraCuts" of the root node (time in seconds, binding guid, node name): the intermediate has no cameras.
 *  Audio, skeletal animation and other tracks are reported. The provider reads meshes whose data is compressed with Oodle; it may be NULL.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLevelSequenceConverter
{
    public:

    static bool AddToScene( CUnrealPackage& package, const CUnrealMovieScene& movieScene, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode, CIUnrealOodleProvider* provider = GUCEF_NULL );

    private:
    CUnrealLevelSequenceConverter( void );  /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H ? */
