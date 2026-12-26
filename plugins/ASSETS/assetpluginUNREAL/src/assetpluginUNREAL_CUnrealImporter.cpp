/*
 *  assetpluginUNREAL: The importer unreal: recognises Unreal packages and reports what it can read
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

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include <algorithm>
#include <ctype.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGESOURCE_H
#include "assetpluginUNREAL_CUnrealPackageSource.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGESOURCE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGESOURCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMORPHTARGETREADER_H
#include "assetpluginUNREAL_CUnrealMorphTargetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMORPHTARGETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMORPHTARGETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H
#include "assetpluginUNREAL_CUnrealStaticMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_COODLETOOLPROVIDER_H
#include "assetpluginUNREAL_COodleToolProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_COODLETOOLPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_COODLETOOLPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAPABILITIES_H
#include "assetpluginUNREAL_CUnrealCapabilities.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAPABILITIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAPABILITIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFERHEADER_H
#include "assetpluginUNREAL_CUnrealCompressedBufferHeader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFERHEADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFERHEADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#include "assetpluginUNREAL_CUnrealSkeletonReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#include "assetpluginUNREAL_CUnrealSkeletonRigFacts.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H
#include "assetpluginUNREAL_CUnrealLodSettingsConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H
#include "assetpluginUNREAL_CUnrealParticleMaterialBaker.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H
#include "assetpluginUNREAL_CUnrealCharacterAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANCHARACTER_H
#include "assetpluginUNREAL_CUnrealMetaHumanCharacter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANCHARACTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANCHARACTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H
#include "assetpluginUNREAL_CUnrealGroomConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMMESHIMPORTER_H
#include "assetpluginUNREAL_CUnrealGroomMeshImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMMESHIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMMESHIMPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#include "AssetConverterLib_CHairRootBinder.h"
#define ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#endif /* ASSETCONVERTERLIB_CHAIRROOTBINDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANTEXTURES_H
#include "assetpluginUNREAL_CUnrealMetaHumanTextures.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANTEXTURES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANTEXTURES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALWARDROBEITEM_H
#include "assetpluginUNREAL_CUnrealWardrobeItem.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALWARDROBEITEM_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALWARDROBEITEM_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#include "assetpluginUNREAL_CUnrealOutfitConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H
#include "assetpluginUNREAL_CUnrealDeferredPackages.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H
#include "assetpluginUNREAL_CUnrealDnaConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H
#include "assetpluginUNREAL_CUnrealOutfitResizer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITRESIZER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H
#include "assetpluginUNREAL_CUnrealOutfitSelection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALHIDDENFACEMAP_H
#include "assetpluginUNREAL_CUnrealHiddenFaceMap.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALHIDDENFACEMAP_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALHIDDENFACEMAP_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPRESENTATIONHINTS_H
#include "assetpluginUNREAL_CUnrealPresentationHints.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPRESENTATIONHINTS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPRESENTATIONHINTS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#include "assetpluginUNREAL_CUnrealNiagaraSystemConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCECONVERTER_H
#include "assetpluginUNREAL_CUnrealAnimSequenceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#include "assetpluginUNREAL_CUnrealBlendSpaceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETCONVERTER_H
#include "assetpluginUNREAL_CUnrealPoseAssetConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealAnimBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H
#include "assetpluginUNREAL_CUnrealAnimBlueprintConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H
#include "assetpluginUNREAL_CUnrealIkRigReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H
#include "assetpluginUNREAL_CUnrealRetargeterReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H
#include "assetpluginUNREAL_CUnrealRigConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H
#include "assetpluginUNREAL_CUnrealRigVMModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H
#include "assetpluginUNREAL_CUnrealControlRigConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealCollisionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#include "assetpluginUNREAL_CUnrealSocketReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureCubeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#include "assetpluginUNREAL_CUnrealCascadeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#include "assetpluginUNREAL_CUnrealCascadeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#include "assetpluginUNREAL_CUnrealBlueprintConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H
#include "assetpluginUNREAL_CUnrealBlueprintDataConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTCONVERTER_H
#include "assetpluginUNREAL_CUnrealInputConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H
#include "assetpluginUNREAL_CUnrealBehaviorConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGRAPHREPORTER_H
#include "assetpluginUNREAL_CUnrealGraphReporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGRAPHREPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGRAPHREPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALCONVERTER_H
#include "assetpluginUNREAL_CUnrealPhysicalMaterialConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H
#include "assetpluginUNREAL_CUnrealCurveConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealParameterCollectionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H
#include "assetpluginUNREAL_CUnrealSubsurfaceProfileConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSUBSURFACEPROFILECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundConcurrencyConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#include "assetpluginUNREAL_CUnrealUserTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#include "assetpluginUNREAL_CUnrealFoliageConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#include "assetpluginUNREAL_CUnrealMovieSceneReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#include "assetpluginUNREAL_CUnrealLevelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELCONVERTER_H
#include "assetpluginUNREAL_CUnrealLevelConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELCONVERTER_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALIMPORTER_H
#include "assetpluginUNREAL_CUnrealImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKRECOGNISER_H
#include "assetpluginUNREAL_CUnrealPackRecogniser.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKRECOGNISER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKRECOGNISER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUnrealImporter::PackageIndexName = "unreal.package";

/*-------------------------------------------------------------------------*/

CUnrealImporter::CUnrealImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealImporter::~CUnrealImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealImporter::GetName( void ) const
{GUCEF_TRACE;

    return "unreal";
}

/*-------------------------------------------------------------------------*/

void
CUnrealImporter::GetMissingTools( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    CORE::CString path;
    if ( !CUnrealCapabilities::FindOodleTool( path ) )
        names.push_back( "ooz_extract" );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealImporter::GetVersion( void ) const
{GUCEF_TRACE;

    // 2: masks of the vertices, the face material of the UV tile of the head, garments moved into the bind pose of the body
    // 3: texture sources stored as TSCF_UEDELTA are decoded (garment textures, hidden face maps)
    // 4: the hidden face map of each wardrobe item hides the body faces under its outfit (hidden face sets, faces kept)
    // 5: records the normalized relations of the object paths it resolves, engine and plugin content kept unresolved
    // 6: static meshes of UE 4.25 to 4.27, texture sources compressed with zlib in chunks, the editor bulk data of UE 5.0 to 5.2,
    //    skeletal meshes with imported mesh infos; packages that hold nothing to convert are skipped with the reason
    // 7: sound waves and sound cues as audio effects with their lossless audio, the PlayAudio of Niagara emitters as sound emitters
    // 8: MetaSound sources as audio effects, their limiters as limiter nodes
    // 9: data objects: user defined enumerations and structures, instances of Blueprint classes, the variables and defaults of Blueprints
    // 10: input actions and input mapping contexts as input binding data objects
    // 11: physical materials as data objects and as the materials of colliders and terrain layers
    // 12: every SoundConcurrency of a sound as a concurrency group of its effect (per owner for bLimitToOwner), sound concurrency assets as data objects
    // 13: behavior trees, blackboards and environment queries as data objects of the documents of gucefBEHAVETREE
    // 14: the graph logic of Blueprints, widget Blueprints and animation Blueprints as graphReport data objects
    // 15: the world position offset of materials as a material graph (extension GUCEF_material_graph)
    // 16: repeats, cooldowns, time limits, forced results and environment queries of behavior trees as runtime types, composites
    //     without a counterpart with their children, the places and comments of the editor graph and the descriptions of the
    //     Blueprint tasks, decorators and services as data objects
    // 17: the textures and factors of materials from the material graph, more names of texture parameters, textures built from channels,
    //     the raw animation tracks of engine 5.0 and 5.1, skeletal meshes with sections that a cloth simulation moves
    // 18: PNG sources of BGRA pixels are written with red first
    // 19: the static switches of material instances of the engine versions 4 to 5.1
    // 20: half float texture sources are half float DDS files only where the engine keeps floats, else 8 bit PNG files
    // 21: packed textures with the occlusion, roughness and metallic in any order are told by their names, packages that hold only a
    //     parameter collection, a curve or a profile
    return 21;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealImporter::GetCapabilities( void )
{GUCEF_TRACE;

    return CORE::CString( "Reads the package structure of editor packages of engine releases 4.0 to 5.8 (summary, tables, soft object paths, payload table) and their tagged properties in both tag layouts. Recognises .uasset, .umap and .mhpkg. Skeletal meshes with their skeletons and materials are converted, static meshes of 4.0 to 5.8 (their raw meshes before 4.25, their mesh descriptions from 4.22) with their materials, textures with the source forms PNG, JPEG, raw and the delta form (Oodle payloads when the oodle tool is found, see CUnrealCapabilities; zlib payloads of UE 4 through the zlib codec); sounds of editor packages (a SoundWave becomes a lossless audio file and an audio effect, a SoundCue an audio effect with the variations, ranges, looping and attenuation of its node graph, SoundAttenuation through the sounds that use it, a MetaSoundSource an audio effect with its graph and parameters, the PlayAudio of Niagara emitters a sound emitter); a .mhpkg archive becomes one character (the body and its garments on one skeleton, the stored PNG textures of the character asset, presentation hints for a portrait view); animation, levels and other classes are not yet supported: packages that hold only those are skipped with the reason" ) + ". " + CUnrealCapabilities::GetOodleStatus();}

/*-------------------------------------------------------------------------*/

bool
CUnrealImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ).Lowercase();
    if ( "mhpkg" == extension )
        return true;
    if ( "uasset" != extension && "umap" != extension )
        return false;

    // the tag at the start of the file
    CUnrealPackageSource source;
    CUnrealArchiveReader reader;
    if ( !source.OpenVfs( vfsPath ) || source.GetSize() < 4 || !source.OpenRange( 0, 4, reader, 4096 ) )
        return false;
    return UE_PACKAGE_FILE_TAG == reader.ReadUInt32() && !reader.HasError();
}

void
CUnrealImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    CUnrealPackRecogniser::GetFileKinds( kinds );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealImporter::RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
{GUCEF_TRACE;

    return CUnrealPackRecogniser::Recognise( listing, profile );
}

/*-------------------------------------------------------------------------*/

/** The payloads of the trailer of a package that are compressed with Oodle (method 3 of the compressed buffer header) */
static UInt32
CountOodlePayloads( CUnrealPackage& package )
{GUCEF_TRACE;

    UInt32 count = 0;
    if ( !package.HasTrailer() )
        return 0;
    const CUnrealPackageTrailer::TEntryVector& entries = package.GetTrailer().GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        CUnrealArchiveReader payload;
        CUnrealCompressedBufferHeader header;
        const UInt64 peek = entries[ e ].compressedSize < 4096 ? entries[ e ].compressedSize : 4096;
        if ( package.GetSource().OpenRange( package.GetTrailer().GetPayloadOffset( entries[ e ] ), peek, payload, 4096 ) && header.Read( payload, entries[ e ].compressedSize ) && 3 == header.method )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** A skeletal mesh of an archive of packages that waits for the assembly of the character */
struct SPendingMesh
{
    CUnrealSkeletalMesh mesh;
    CORE::CString packageFile;      /**< the VFS path of the package */
    CORE::CString packageName;      /**< the package name, for example /Game/EditableCharacters/Name/Name/Meshes/SKM_Name_CombinedBody */
    CORE::CString outfitClass;      /**< ChaosOutfitAsset or ChaosClothAsset for a garment made from a cloth collection, empty for a skeletal mesh */
    CORE::CString outfitDataflow;   /**< the package of the Dataflow graph of the outfit, empty for none or an embedded one */
    CORE::CString::StringVector outfitSources;  /**< the skeletal mesh packages the package of the outfit imports (an embedded Dataflow graph) */
    bool excluded;                  /**< left out of the assembly with the reason already reported */
    const CUnrealChaosClothReader* cloth;   /**< the outfit of a piece with a simulation mesh, for its cloth once the garment is assembled; owned */
    UInt32 clothPiece;              /**< the piece of 'cloth' the garment is made from */
    const CUnrealManagedArrayCollection* outfitCollection;  /**< the outfit collection of an outfit asset with body parts (resizing RBF) or measurements; owned */
    bool outfitCustomResizing;      /**< a collection of the piece asks for resizing by custom regions */
    CUnrealOutfitResizer::SPlan resizePlan;                 /**< the decision of the resizing to the body of the character */
    bool resizePlanned;
    const CUnrealOutfitConverter::CResizeField* resize;     /**< the field the garment was moved by, null when it was not; owned */

    SPendingMesh( void ) : mesh(), packageFile(), packageName(), outfitClass(), outfitDataflow(), outfitSources(), excluded( false ), cloth( GUCEF_NULL ), clothPiece( 0 ),
                           outfitCollection( GUCEF_NULL ), outfitCustomResizing( false ), resizePlan(), resizePlanned( false ), resize( GUCEF_NULL ) {}
    ~SPendingMesh() { delete cloth; delete outfitCollection; delete resize; }

    private:
    SPendingMesh( const SPendingMesh& );
    SPendingMesh& operator=( const SPendingMesh& );
};

/** What one import of a package or an archive of packages collects */
struct SImportState
{
    ASSETCONVERTER::CAssetScene* scene;
    ASSETCONVERTER::CConversionReport* report;
    const CUnrealObjectPathResolver* resolver;
    CORE::CString::StringSet reportedClasses;
    UInt32 meshCount;
    bool sceneFactsSet;

    // the import of an archive: the skeletal meshes are collected and assembled into one character
    bool assemble;
    GUCEF::vector< SPendingMesh* > pending;
    CUnrealMetaHumanCharacter* character;
    bool haveCharacter;
    GUCEF::vector< Int32 > textureIndices;
    CORE::CString intermediateFolder;
    CORE::CString assetName;
    UInt32 socketCount;             /**< sockets and virtual bones that the Skeleton assets of the archive declare; counted, not read */
    UInt32 virtualBoneCount;
    CIUnrealOodleProvider* provider;    /**< the oodle provider of this load session, started when the first payload needs it */
    CORE::CString textureFolder;        /**< the VFS folder that receives the image files of the textures, empty without an intermediate folder */
    UInt32 textureCount;
    UInt32 soundCount;                  /**< the audio effects of sounds (SoundWave, SoundCue) of the package */
    GUCEF::vector< CUnrealWardrobeItem > wardrobeItems;     /**< the wardrobe items of the archive, for the hidden face maps of their outfits */
    GUCEF::map< CORE::CString, CORE::CString::StringVector > dataflowSources;   /**< per Dataflow package the skeletal mesh packages it imports */
    GUCEF::vector< CUnrealGroomReader* > grooms;               /**< the grooms of the archive, bound when the character is assembled */
    CORE::CString::StringVector groomPackages;                  /**< the package of each groom */
    GUCEF::vector< CUnrealGroomBinding > groomBindings;         /**< the groom binding assets of the archive */
    CORE::CString::StringVector groomBindingPackages;           /**< the package of each groom binding */
    CUnrealDnaReader* faceDna;                                  /**< the DNA of the face in the character asset, null for none */
    CUnrealDnaReader* bodyDna;                                  /**< the DNA of the body (engine 5.7), null for none */
    CUnrealDeferredPackages deferred;                           /**< packages of an archive whose use is decided when the character is made */

    SImportState( void ) : scene( GUCEF_NULL ), report( GUCEF_NULL ), resolver( GUCEF_NULL ), meshCount( 0 ), sceneFactsSet( false ), assemble( false ), character( GUCEF_NULL ), haveCharacter( false ), socketCount( 0 ), virtualBoneCount( 0 ), provider( GUCEF_NULL ), textureCount( 0 ), soundCount( 0 ), wardrobeItems(), faceDna( GUCEF_NULL ), bodyDna( GUCEF_NULL ) {}
    ~SImportState() { for ( size_t i=0; i<pending.size(); ++i ) delete pending[ i ]; delete character; delete faceDna; delete bodyDna; for ( size_t g=0; g<grooms.size(); ++g ) delete grooms[ g ]; }
};

/*-------------------------------------------------------------------------*/

/** Reports an asset kind whose reader fails: a reader that is not implemented yet is a skip per class, any other failure an error of the asset */
static void
ReportKindReadFailure( SImportState& state, const CORE::CString& className, const CORE::CString& objectName, const CORE::CString& error )
{GUCEF_TRACE;

    if ( error.HasSubstr( "not implemented" ) < 0 )
        state.report->AddError( "unreal", objectName, error );
    else
    if ( state.reportedClasses.insert( className ).second )
        state.report->AddSkipped( "unreal", objectName, "Class " + className + ": the conversion of this asset kind is not implemented yet" );
}

/*-------------------------------------------------------------------------*/

/** The reason an animation asset kind of Unreal is left out, empty for a kind that is converted or not an animation asset kind named here */
static CORE::CString
GetUnconvertedAnimationKindReason( const CORE::CString& className )
{GUCEF_TRACE;

    if ( "AnimMontage" == className || "AnimComposite" == className )
        return "montages and composites sequence animations by game logic and are not converted";
    if ( "PoseSearchDatabase" == className || "PoseSearchSchema" == className )
        return "motion matching databases are not converted";
    if ( "ChooserTable" == className || "MirrorDataTable" == className )
        return "chooser and mirror tables are game logic and are not converted";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Whether the class name is that of the class default object of a Blueprint: the generated class, named after the Blueprint with the suffix _C */
static bool
IsGeneratedClassName( const CORE::CString& className )
{GUCEF_TRACE;

    const UInt32 length = className.Length();
    return length > 2 && '_' == className[ length - 2 ] && 'C' == className[ length - 1 ];
}

/*-------------------------------------------------------------------------*/

/** Reads the packages of one file: skeletal meshes are converted, the other asset kinds are reported */
static void ReadDnaRecords( CUnrealPackage& package, const CORE::CString& characterName, SImportState& state );

/*-------------------------------------------------------------------------*/

static void
ImportPackageFile( const CORE::CString& vfsPath, SImportState& state )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = *state.report;
    ASSETCONVERTER::CAssetScene& scene = *state.scene;
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddError( "unreal", vfsPath, package.GetError() );
        return;
    }
    const CUnrealPackageSummary& summary = package.GetSummary();
    report.AddInfo( "unreal", vfsPath, "Package " + summary.packageName + ", saved by " + summary.savedByEngineVersion.ToString() + ", UE4 file version " +
        CORE::Int32ToString( summary.versions.GetUe4Version() ) + ", UE5 file version " + CORE::Int32ToString( summary.versions.GetUe5Version() ) + ", " +
        CORE::UInt32ToString( package.GetNames().GetCount() ) + " names, " + CORE::UInt64ToString( package.GetImports().size() ) + " imports, " + CORE::UInt64ToString( package.GetExports().size() ) + " exports" );
    for ( size_t i=0; i<package.GetProblems().size(); ++i )
        report.AddWarning( "unreal", vfsPath, package.GetProblems()[ i ] );

    if ( !state.sceneFactsSet )
    {
        state.sceneFactsSet = true;
        scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
        scene.m_normalMapConvention = ASSETCONVERTER::NORMALMAPCONVENTION_DIRECTX;
        scene.m_provenance.sourceFormat = "unreal";
        scene.m_provenance.sourceEngine = summary.savedByEngineVersion.ToString();
        scene.m_provenance.sourceFormatVersion = "UE4 " + CORE::Int32ToString( summary.versions.GetUe4Version() ) + ", UE5 " + CORE::Int32ToString( summary.versions.GetUe5Version() );
    }

    // every class of a top level export is an asset kind
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    UInt32 topLevelAssets = 0;
    for ( size_t i=0; i<exports.size(); ++i )
        if ( exports[ i ].outerIndex.IsNull() && "MetaData" != package.GetClassName( exports[ i ] ) )
            ++topLevelAssets;
    if ( 0 == topLevelAssets && !state.assemble )
    {
        // the actors of a level that the editor keeps in packages of their own: their outer is the level in another package
        CORE::CString::StringSet classes;
        for ( size_t i=0; i<exports.size(); ++i )
            if ( "MetaData" != package.GetClassName( exports[ i ] ) )
                classes.insert( package.GetClassName( exports[ i ] ) );
        CORE::CString classList;
        for ( CORE::CString::StringSet::const_iterator c=classes.begin(); c!=classes.end() && classList.Length() < 200; ++c )
            classList += ( classList.IsNULLOrEmpty() ? "" : ", " ) + (*c);
        const CORE::CString subject = ( !summary.packageName.IsNULLOrEmpty() && '/' == summary.packageName[ 0 ] ) ? summary.packageName : ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
        if ( classList.IsNULLOrEmpty() )
            report.AddSkipped( "unreal", subject, "The package holds no asset: only the editor notes of a package (MetaData)" );
        else
            report.AddSkipped( "unreal", subject, "The package holds no asset of its own: its " + CORE::UInt64ToString( exports.size() ) + " exports (" + classList +
                               ") belong to an object of another package, as the actors of a level that the editor stores one package per actor; levels are not yet converted" );
        return;
    }
    for ( size_t i=0; i<exports.size(); ++i )
    {
        if ( !exports[ i ].outerIndex.IsNull() )
            continue;
        const CORE::CString className = package.GetClassName( exports[ i ] );
        if ( "SkeletalMesh" == className )
        {
            CUnrealSkeletalMeshReader reader;
            CUnrealSkeletalMesh mesh;
            if ( !reader.Read( package, (UInt32) i, mesh ) )
            {
                report.AddError( "unreal", exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            {
                CUnrealMorphTargetReader morphReader;
                const UInt32 morphCount = morphReader.ReadAll( package, (UInt32) i, mesh );
                for ( size_t n=0; n<morphReader.GetNotes().size(); ++n )
                    report.AddInfo( "unreal", exports[ i ].objectName, morphReader.GetNotes()[ n ] );
                if ( morphCount > 0 || mesh.GetMorphTargetCount() > 0 )
                {
                    UInt64 deltaCount = 0;
                    for ( size_t t=0; t<mesh.GetMorphTargets().size(); ++t )
                        if ( !mesh.GetMorphTargets()[ t ].lods.empty() )
                            deltaCount += mesh.GetMorphTargets()[ t ].lods[ 0 ].size();
                    report.AddInfo( "unreal", exports[ i ].objectName, CORE::UInt32ToString( morphCount ) + " morph targets read (" + CORE::UInt64ToString( deltaCount ) + " deltas on LOD 0), " +
                                    CORE::UInt32ToString( mesh.GetMorphTargetCount() ) + " declared" );
                }
            }
            if ( state.assemble )
            {
                SPendingMesh* item = new SPendingMesh;
                item->mesh = mesh;
                item->packageFile = vfsPath;
                item->packageName = summary.packageName;
                state.pending.push_back( item );
                continue;
            }
            GUCEF::vector< Int32 > slotMaterials( mesh.GetMaterialSlots().size(), -1 );
            CUnrealMaterialImporter::AddMaterialsOfMesh( package, mesh, *state.resolver, scene, report, slotMaterials );
            UInt32 rootNode = 0;
            if ( CUnrealSkeletalMeshConverter::AddToScene( mesh, slotMaterials, scene, report, rootNode ) )
            {
                ++state.meshCount;
                CUnrealSocketReader::AddToScene( package, (UInt32) i, mesh.GetSkeletonAsset(), *state.resolver, rootNode, scene, report );
                CUnrealSkeletonRigFacts::AddOfMesh( package, (UInt32) i, mesh.GetSkeletonAsset(), *state.resolver, scene, report );
                CUnrealLodSettingsConverter::AddToScene( package, (UInt32) i, mesh.GetLodSettingsAsset(), mesh.GetSkeleton(), *state.resolver, rootNode, scene, report );
                CUnrealCollisionConverter::AddPhysicsAssetColliders( package, (UInt32) i, *state.resolver, rootNode, scene, report );
            }
            continue;
        }
        if ( "ChaosOutfitAsset" == className || "ChaosClothAsset" == className )
        {
            // the cloth collections of the outfit become garments, one per piece
            CUnrealChaosClothReader outfit;
            CORE::CString error;
            const bool read = "ChaosOutfitAsset" == className ? outfit.ReadOutfitAsset( package, (UInt32) i, error ) : outfit.ReadClothAsset( package, (UInt32) i, error );
            if ( !read )
            {
                report.AddError( "unreal", exports[ i ].objectName, error );
                continue;
            }
            for ( size_t n=0; n<outfit.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, outfit.GetNotes()[ n ] );
            CORE::CString::StringVector sources;
            CUnrealChaosClothReader::ReadDataflowSources( package, sources );
            for ( UInt32 p=0; p<(UInt32) outfit.GetPieces().size(); ++p )
            {
                SPendingMesh* item = new SPendingMesh;
                CORE::CString::StringVector notes;
                if ( !CUnrealOutfitConverter::ToGarment( outfit, p, item->mesh, notes, error ) )
                {
                    report.AddError( "unreal", exports[ i ].objectName, error );
                    delete item;
                    continue;
                }
                const CUnrealChaosClothReader::TCollectionVector& lods = outfit.GetPieces()[ p ].GetLods();
                UInt32 simVertices = 0;
                for ( size_t l=0; l<lods.size(); ++l )
                    simVertices += CUnrealOutfitConverter::GetSimVertexCount( lods[ l ] );
                for ( size_t n=0; n<notes.size(); ++n )
                    report.AddInfo( "unreal", item->mesh.GetName(), notes[ n ] );
                if ( 0 == simVertices )
                    report.AddInfo( "unreal", item->mesh.GetName(), exports[ i ].objectName + ": render-only outfit (no simulation mesh), skinned with all its influences" );
                if ( state.assemble )
                {
                    item->packageFile = vfsPath;
                    item->packageName = summary.packageName;
                    item->outfitClass = className;
                    item->outfitDataflow = outfit.GetDataflowPackage();
                    item->outfitSources = sources;
                    if ( simVertices > 0 )
                    {
                        item->cloth = new CUnrealChaosClothReader( outfit );
                        item->clothPiece = p;
                    }
                    if ( outfit.GetOutfitCollection().GetGroupSize( CUnrealOutfitResizer::MeasurementGroupName ) > 0 || CUnrealOutfitConverter::GetBodyPartCount( outfit.GetOutfitCollection() ) > 0 )
                    {
                        item->outfitCollection = new CUnrealManagedArrayCollection( outfit.GetOutfitCollection() );
                        for ( size_t l=0; l<lods.size(); ++l )
                            item->outfitCustomResizing = item->outfitCustomResizing || CUnrealOutfitConverter::HasCustomResizing( lods[ l ] );
                    }
                    state.pending.push_back( item );
                    continue;
                }
                GUCEF::vector< Int32 > slotMaterials( item->mesh.GetMaterialSlots().size(), -1 );
                CUnrealMaterialImporter::AddMaterialsOfMesh( package, item->mesh, *state.resolver, scene, report, slotMaterials );
                UInt32 rootNode = 0;
                const UInt32 meshFirst = (UInt32) scene.m_meshes.size();
                if ( CUnrealSkeletalMeshConverter::AddToScene( item->mesh, slotMaterials, scene, report, rootNode ) )
                {
                    ++state.meshCount;
                    // the simulation mesh of each LOD: a cloth on the garment's own skeleton, colliding with the physics asset the LOD names
                    for ( UInt32 l=0; l<(UInt32) lods.size(); ++l )
                    {
                        if ( 0 == CUnrealOutfitConverter::GetSimVertexCount( lods[ l ] ) )
                            continue;
                        GUCEF::vector< UInt32 > colliderNodes;
                        CUnrealCollisionConverter::AddPhysicsAssetCollidersOfPath( CUnrealOutfitConverter::GetPhysicsAssetPath( lods[ l ] ), item->mesh.GetName(), *state.resolver, rootNode, scene, report, colliderNodes );
                        Int32 clothIndex = -1;
                        CUnrealOutfitConverter::AddCloth( outfit, p, l, meshFirst + l, (UInt32) scene.m_skins.size() - 1, colliderNodes, GUCEF_NULL, scene, report, clothIndex );
                    }
                }
                delete item;
            }
            continue;
        }
        if ( "Dataflow" == className )
        {
            // a Dataflow graph is the recipe of cloth and outfit assets; its results are baked into them
            CORE::CString::StringVector sources;
            CUnrealChaosClothReader::ReadDataflowSources( package, sources );
            CORE::CString::StringSet nodeKinds;
            UInt32 nodeCount = 0;
            for ( size_t n=0; n<exports.size(); ++n )
            {
                if ( "DataflowEdNode" != package.GetClassName( exports[ n ] ) )
                    continue;
                ++nodeCount;
                CORE::CString kind = exports[ n ].objectName;
                const Int32 underscore = kind.HasChar( '_', false );
                bool numbered = underscore > 0 && (UInt32) underscore + 1 < kind.Length();
                for ( UInt32 c=(UInt32) underscore + 1; numbered && c<kind.Length(); ++c )
                    numbered = kind[ c ] >= '0' && kind[ c ] <= '9';
                if ( numbered )
                    kind = kind.SubstrToIndex( (UInt32) underscore, true );
                nodeKinds.insert( kind );
            }
            CORE::CString kindList;
            for ( CORE::CString::StringSet::const_iterator k=nodeKinds.begin(); k!=nodeKinds.end(); ++k )
                kindList += ( kindList.IsNULLOrEmpty() ? "" : ", " ) + (*k);
            report.AddInfo( "unreal", exports[ i ].objectName, "Dataflow graph " + exports[ i ].objectName + ": " + CORE::UInt32ToString( nodeCount ) + " nodes (" + kindList +
                            "), " + CORE::UInt64ToString( sources.size() ) + " skeletal meshes imported; its results are baked into the cloth and outfit assets that use it" );
            if ( state.assemble )
                state.dataflowSources[ summary.packageName ] = sources;
            else
            {
                // a graph on its own converts as the recipe it is: its facts in the extras of the scene
                CORE::CDataNode* graph = scene.m_extras.FindOrAddChild( "dataflowGraphs", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                graph->SetAttribute( "name", exports[ i ].objectName );
                graph->SetAttribute( "package", summary.packageName );
                graph->SetAttribute( "nodes", nodeCount );
                graph->SetAttribute( "nodeKinds", kindList );
                CORE::CDataNode* imported = graph->AddChild( "skeletalMeshes", GUCEF_DATATYPE_ARRAY );
                for ( size_t m=0; m<sources.size(); ++m )
                    imported->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( sources[ m ] ) );
                report.AddInfo( "unreal", exports[ i ].objectName, "Converted as a recipe: the graph is kept in the extras of the scene (dataflowGraphs); the cloth and outfit assets carry its results" );
            }
            continue;
        }
        if ( "MetaHumanCharacter" == className && state.assemble && !state.haveCharacter )
        {
            if ( GUCEF_NULL == state.character )
                state.character = new CUnrealMetaHumanCharacter;
            if ( !state.character->Read( package, (UInt32) i ) )
            {
                report.AddWarning( "unreal", exports[ i ].objectName, state.character->GetError() );
                continue;
            }
            state.haveCharacter = true;
            report.AddInfo( "unreal", exports[ i ].objectName, "MetaHuman character: " + CORE::UInt64ToString( state.character->textures.size() ) + " textures, " + CORE::UInt64ToString( state.character->records.size() ) + " payload records, " +
                CORE::UInt32ToString( state.character->payloadsAssigned ) + " assigned to textures, " + CORE::UInt64ToString( state.character->wardrobeItems.size() ) + " wardrobe items" );
            const CORE::CString characterName = state.character->nameOverride.IsNULLOrEmpty() ? state.character->name : state.character->nameOverride;
            CUnrealMetaHumanTextures::AddToScene( package, *state.character, state.intermediateFolder, state.assetName, characterName, scene, report, state.textureIndices, state.provider );
            ReadDnaRecords( package, characterName, state );
            continue;
        }
        if ( "GroomAsset" == className )
        {
            // the strands of the hair description; in an archive bound to the character when it is assembled
            CUnrealGroomReader* groom = new CUnrealGroomReader;
            CORE::CString error;
            if ( !groom->Read( package, (UInt32) i, state.provider, &report, error ) )
            {
                if ( groom->IsProviderMissing() )
                    report.AddSkipped( "unreal", exports[ i ].objectName, "Class GroomAsset: " + CUnrealCapabilities::GetNeedsOodleText() + ": " + error );
                else
                    report.AddError( "unreal", exports[ i ].objectName, error );
                delete groom;
                continue;
            }
            if ( !groom->GetIgnoredAttributes().empty() )
            {
                CORE::CString list;
                for ( size_t a=0; a<groom->GetIgnoredAttributes().size(); ++a )
                    list += ( 0 == a ? "" : ", " ) + groom->GetIgnoredAttributes()[ a ];
                report.AddInfo( "unreal", exports[ i ].objectName, "Hair description attributes that are not converted: " + list );
            }
            if ( state.assemble )
            {
                state.grooms.push_back( groom );
                state.groomPackages.push_back( summary.packageName );
                continue;
            }
            Int32 groomIndex = -1;
            if ( CUnrealGroomConverter::AddGroom( *groom, GUCEF_NULL, -1, -1, -1, -1, GUCEF_NULL, scene, report, groomIndex ) )
            {
                if ( 0 == state.meshCount )
                    scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
                CUnrealGroomMeshImporter::AddMeshes( *groom, groomIndex, CUnrealGroomMeshImporter::SBinding(), *state.resolver, state.provider, scene, report );
                CUnrealGroomMeshImporter::AddMaterials( groomIndex, *state.resolver, scene, report );
            }
            delete groom;
            continue;
        }
        if ( "GroomBindingAsset" == className )
        {
            CUnrealGroomBinding binding;
            CORE::CString error;
            if ( !binding.Read( package, (UInt32) i, error ) )
            {
                report.AddError( "unreal", exports[ i ].objectName, error );
                continue;
            }
            if ( state.assemble )
            {
                state.groomBindings.push_back( binding );
                state.groomBindingPackages.push_back( summary.packageName );
                continue;
            }
            report.AddSkipped( "unreal", exports[ i ].objectName, "Class GroomBindingAsset: the binding of " + binding.GetGroom() + " to " + binding.GetTargetSkeletalMesh() +
                               " is computed when the groom is converted with the character that wears it" );
            continue;
        }
        if ( "MetaHumanWardrobeItem" == className && state.assemble )
        {
            CUnrealWardrobeItem item;
            if ( !item.Read( package, (UInt32) i ) )
            {
                report.AddWarning( "unreal", exports[ i ].objectName, item.GetError() );
                continue;
            }
            report.AddInfo( "unreal", item.name, "Wardrobe item: puts on " + ( item.principalAsset.IsNULLOrEmpty() ? CORE::CString( "nothing that can be read" ) : item.principalAsset ) +
                            ( item.bodyHiddenFaceMap.IsNULLOrEmpty() ? CORE::CString( ", no hidden face map of the body" ) : ", hidden face map of the body " + item.bodyHiddenFaceMap ) );
            state.wardrobeItems.push_back( item );
            continue;
        }
        if ( "Skeleton" == className )
        {
            CUnrealSkeletonReader skeletonReader;
            CUnrealReferenceSkeleton skeleton;
            if ( skeletonReader.Read( package, (UInt32) i, skeleton ) )
            {
                state.socketCount += skeletonReader.GetSocketCount();
                state.virtualBoneCount += skeletonReader.GetVirtualBoneCount();
                UInt32 facial = 0;
                for ( size_t b=0; b<skeleton.GetBones().size(); ++b )
                    if ( skeleton.GetBones()[ b ].name.HasSubstr( "FACIAL_" ) == 0 )
                        ++facial;
                report.AddInfo( "unreal", exports[ i ].objectName, "Skeleton with " + CORE::UInt64ToString( skeleton.GetBones().size() ) + " bones, " + CORE::UInt32ToString( facial ) + " of them facial joints, " + CORE::UInt32ToString( skeletonReader.GetSocketCount() ) +
                    " sockets and " + CORE::UInt32ToString( skeletonReader.GetVirtualBoneCount() ) + " virtual bones; the skinning of a mesh uses the reference skeleton of the mesh" );
            }
            else
                report.AddWarning( "unreal", exports[ i ].objectName, skeletonReader.GetError() );
            if ( !state.assemble )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class Skeleton: a skeleton is converted with the skeletal meshes that use it" );
            continue;
        }
        if ( "MetaData" == className )
            continue;       // the editor notes of the package, not an asset
        if ( "MaterialInstanceConstant" == className || "Material" == className )
        {
            // read with the meshes that use them; a package that holds only a material converts nothing of its own
            if ( !state.assemble && state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": a material is converted with the meshes that use it" );
            continue;
        }
        if ( "StaticMesh" == className && !state.assemble )
        {
            CUnrealStaticMeshReader reader;
            CUnrealStaticMesh mesh;
            if ( !reader.Read( package, (UInt32) i, state.provider, &report, mesh ) )
            {
                if ( reader.IsProviderMissing() || reader.IsWithoutGeometry() )
                    report.AddSkipped( "unreal", exports[ i ].objectName, "Class StaticMesh: " + reader.GetError() );
                else
                    report.AddError( "unreal", exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            if ( 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            GUCEF::vector< Int32 > slotMaterials;
            CUnrealMaterialImporter::AddMaterialsOfSlots( package, mesh.materialSlots, *state.resolver, scene, report, slotMaterials );
            UInt32 rootNode = 0;
            if ( CUnrealStaticMeshConverter::AddToScene( mesh, slotMaterials, scene, report, rootNode ) )
            {
                ++state.meshCount;
                CUnrealCollisionConverter::AddStaticMeshColliders( package, (UInt32) i, rootNode, *state.resolver, scene, report );
                CUnrealSocketReader::AddStaticMeshSockets( package, (UInt32) i, rootNode, scene, report );
            }
            continue;
        }
        if ( "NiagaraSystem" == className && !state.assemble )
        {
            UInt32 rootNode = 0;
            CUnrealNiagaraSystemConverter::AddToScene( package, (UInt32) i, *state.resolver, scene, report, rootNode, state.provider, state.textureFolder );
            continue;
        }
        if ( ( "NiagaraEmitter" == className || "NiagaraScript" == className || "NiagaraParameterCollection" == className ) && !state.assemble )
        {
            if ( state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": converted with the Niagara systems that use it" );
            continue;
        }
        if ( "Texture2D" == className && !state.assemble )
        {
            // a package of a project is the texture itself (the textures of a character archive are read when the character asks for them)
            Int32 textureIndex = -1;
            if ( CUnrealTextureConverter::AddToScene( package, (Int32) i, state.provider, state.textureFolder, scene, report, textureIndex, true ) )
                ++state.textureCount;
            continue;
        }
        if ( ( "SoundWave" == className || "SoundCue" == className || "MetaSoundSource" == className ) && !state.assemble )
        {
            // the sound is the asset: one audio effect, its audio files in the intermediate folder
            if ( state.textureFolder.IsNULLOrEmpty() )
            {
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": there is no intermediate folder to write the audio files to" );
                continue;
            }
            bool known = false;
            for ( size_t a=0; a<scene.m_audioEffects.size(); ++a )
                known = known || scene.m_audioEffects[ a ].name == exports[ i ].objectName;
            if ( known )
                continue;
            ASSETCONVERTER::CAssetAudioEffect effect;
            bool converted = false;
            if ( "MetaSoundSource" == className )
                converted = CUnrealSoundConverter::ConvertMetaSound( *state.resolver, package, (UInt32) i, state.provider, state.textureFolder, effect, report );
            else
            if ( "SoundCue" == className )
                converted = CUnrealSoundConverter::ConvertSoundCue( *state.resolver, package, (UInt32) i, state.provider, state.textureFolder, effect, report );
            else
            {
                CORE::CString error;
                bool unsupported = false;
                bool providerMissing = false;
                converted = CUnrealSoundConverter::ConvertSoundWave( state.resolver, package, (UInt32) i, state.provider, state.textureFolder, effect, error, unsupported, providerMissing, &report );
                if ( !converted )
                {
                    if ( unsupported || providerMissing )
                        report.AddSkipped( "unreal", exports[ i ].objectName, "Class SoundWave: " + error );
                    else
                        report.AddError( "unreal", exports[ i ].objectName, error );
                }
            }
            if ( !converted )
            {
                if ( "SoundCue" == className || "MetaSoundSource" == className )
                    report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": none of its sounds could be converted" );
                continue;
            }
            effect.name = exports[ i ].objectName;
            effect.definition.id = effect.name;
            scene.m_audioEffects.push_back( effect );
            ++state.soundCount;
            report.AddInfo( "unreal", exports[ i ].objectName, "Audio effect: " + CORE::UInt64ToString( effect.definition.variations.size() ) + " variation(s)" );
            continue;
        }
        if ( "SoundAttenuation" == className )
        {
            // read through the sounds that refer to it, an asset of its own is none
            if ( state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class SoundAttenuation: the attenuation is part of the audio effects of the sounds that use it" );
            continue;
        }
        if ( "AnimSequence" == className && !state.assemble )
        {
            if ( CUnrealAnimSequenceConverter::AddToScene( package, (UInt32) i, *state.resolver, scene, report ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "PhysicsAsset" == className && !state.assemble )
        {
            if ( state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class PhysicsAsset: converted with the skeletal meshes that use it" );
            continue;
        }
        if ( "TextureCube" == className && !state.assemble && !( CountOodlePayloads( package ) > 0 && !state.provider->IsAvailable() ) )
        {
            Int32 textureIndex = -1;
            if ( CUnrealTextureCubeConverter::AddToScene( package, (UInt32) i, state.provider, state.textureFolder, scene, report, textureIndex ) )
                ++state.textureCount;
            continue;
        }
        if ( "ParticleSystem" == className && !state.assemble )
        {
            CUnrealCascadeReader reader;
            CUnrealCascade cascade;
            if ( !reader.Read( package, (UInt32) i, cascade ) )
            {
                ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            UInt32 rootNode = 0;
            CUnrealCascadeConverter::AddToScene( package, cascade, *state.resolver, scene, report, rootNode, state.provider );
            continue;
        }
        if ( "Blueprint" == className && !state.assemble )
        {
            CUnrealBlueprintReader reader;
            CUnrealBlueprint blueprint;
            if ( !reader.Read( package, (UInt32) i, blueprint ) )
            {
                ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            UInt32 rootNode = 0;
            if ( CUnrealBlueprintConverter::AddToScene( blueprint, *state.resolver, state.provider, scene, report, rootNode ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            CUnrealBlueprintDataConverter::AddToScene( package, (UInt32) i, blueprint, *state.resolver, vfsPath, scene, report );
            CUnrealGraphReporter::AddToScene( package, (UInt32) i, *state.resolver, vfsPath, scene, report );
            continue;
        }
        if ( ( "InputAction" == className || "InputMappingContext" == className ) && !state.assemble )
        {
            CUnrealInputConverter::AddToScene( package, (UInt32) i, className, *state.resolver, vfsPath, scene, report );
            continue;
        }
        if ( ( "BehaviorTree" == className || "BlackboardData" == className || "EnvQuery" == className ) && !state.assemble )
        {
            CUnrealBehaviorConverter::AddToScene( package, (UInt32) i, className, *state.resolver, vfsPath, scene, report );
            continue;
        }
        if ( !state.assemble && CUnrealBehaviorConverter::IsPartOfAiAsset( package, (UInt32) i ) )
            continue;       // the nodes, key types, options, generators and tests are part of the asset that holds them
        if ( "PhysicalMaterial" == className && !state.assemble )
        {
            CUnrealPhysicalMaterialConverter::AddToScene( package, (UInt32) i, vfsPath, scene, report );
            continue;
        }
        if ( "MaterialParameterCollection" == className && !state.assemble )
        {
            CUnrealParameterCollectionConverter::AddToScene( package, (UInt32) i, scene, report );
            continue;
        }
        if ( CUnrealCurveConverter::IsCurveClass( className ) && !state.assemble )
        {
            Int32 curveIndex = -1;
            CUnrealCurveConverter::AddToScene( package, (UInt32) i, scene, report, curveIndex );
            continue;
        }
        if ( "CurveLinearColorAtlas" == className && !state.assemble )
        {
            // the texture of the rows, then the curves of the rows as data
            Int32 textureIndex = -1;
            if ( CUnrealTextureConverter::AddToScene( package, (Int32) i, state.provider, state.textureFolder, scene, report, textureIndex, true ) )
                ++state.textureCount;
            CUnrealCurveConverter::AddAtlasCurves( package, (UInt32) i, *state.resolver, scene, report );
            continue;
        }
        if ( "SubsurfaceProfile" == className && !state.assemble )
        {
            CUnrealSubsurfaceProfileConverter::AddToScene( package, (UInt32) i, scene, report );
            continue;
        }
        if ( "TextureLightProfile" == className && !state.assemble )
        {
            // 256 texels of a profile normalised to its peak with a TextureMultiplier; no angle mapping of the texels makes the multiplier
            // integrate the profile to 1 over the sphere (checked on the profiles of real packs), and the source IES files are not in a pack
            report.AddSkipped( "unreal", exports[ i ].objectName, "Class TextureLightProfile: the mapping of the texels of the IES texture to angles is not verifiable from the asset "
                               "(neither the angle nor the cosine of the angle makes TextureMultiplier integrate the profile to 1 over the sphere) and the engine does not publish it: the asset is not converted" );
            continue;
        }
        if ( "SoundConcurrency" == className && !state.assemble )
        {
            CUnrealSoundConcurrencyConverter::AddToScene( package, (UInt32) i, vfsPath, scene, report );
            continue;
        }
        if ( "UserDefinedEnum" == className && !state.assemble )
        {
            ASSETCONVERTER::CAssetDataObject object;
            CUnrealDataExporter exporter( package, *state.resolver );
            CUnrealUserTypeReader reader( package, exporter );
            if ( !reader.ReadEnum( (UInt32) i, object ) )
            {
                report.AddError( "unreal", exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            object.m_sourcePath = vfsPath;
            report.AddInfo( "unreal", exports[ i ].objectName, "Enumeration with " + CORE::UInt32ToString( object.m_payload.FindChild( "entries" )->GetNrOfDirectChildNodes() ) + " entries" );
            scene.m_dataObjects.push_back( object );
            continue;
        }
        if ( "UserDefinedStruct" == className && !state.assemble )
        {
            ASSETCONVERTER::CAssetDataObject object;
            CUnrealDataExporter exporter( package, *state.resolver );
            CUnrealUserTypeReader reader( package, exporter );
            if ( !reader.ReadStruct( (UInt32) i, object ) )
            {
                report.AddError( "unreal", exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            for ( size_t n=0; n<exporter.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, exporter.GetNotes()[ n ] );
            object.m_sourcePath = vfsPath;
            object.m_references = exporter.GetReferences();
            report.AddInfo( "unreal", exports[ i ].objectName, "Structure with " + CORE::UInt32ToString( object.m_payload.FindChild( "fields" )->GetNrOfDirectChildNodes() ) + " members" );
            scene.m_dataObjects.push_back( object );
            continue;
        }
        if ( !state.assemble && IsGeneratedClassName( className ) && !exports[ i ].objectName.StartsWith( "Default__" ) )
        {
            // an instance of a Blueprint class that is no class default object: a data asset
            ASSETCONVERTER::CAssetDataObject object;
            CUnrealDataExporter exporter( package, *state.resolver );
            if ( !exporter.ExportObject( (UInt32) i, object ) && object.m_name.IsNULLOrEmpty() )
            {
                report.AddError( "unreal", exports[ i ].objectName, exporter.GetNotes().empty() ? CORE::CString( "the properties cannot be read" ) : exporter.GetNotes().back() );
                continue;
            }
            for ( size_t n=0; n<exporter.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, exporter.GetNotes()[ n ] );
            object.m_sourcePath = vfsPath;
            report.AddInfo( "unreal", exports[ i ].objectName, "Data asset of the class " + className + " with " + CORE::UInt32ToString( object.m_payload.FindChild( "properties" )->GetNrOfDirectChildNodes() ) + " properties" );
            scene.m_dataObjects.push_back( object );
            continue;
        }
        if ( ( "BlendSpace" == className || "BlendSpace1D" == className || "AimOffsetBlendSpace" == className || "AimOffsetBlendSpace1D" == className ) && !state.assemble )
        {
            CUnrealBlendSpaceConverter::AddToScene( package, (UInt32) i, *state.resolver, scene, report );
            continue;
        }
        if ( "PoseAsset" == className && !state.assemble )
        {
            if ( CUnrealPoseAssetConverter::AddToScene( package, (UInt32) i, *state.resolver, scene, report ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( ( "FoliageType_InstancedStaticMesh" == className || "FoliageType_Actor" == className ) && !state.assemble )
        {
            UInt32 rootNode = 0;
            if ( CUnrealFoliageConverter::AddFoliageTypeAsset( package, (UInt32) i, *state.resolver, scene, report, rootNode ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "LandscapeGrassType" == className && !state.assemble )
        {
            UInt32 rootNode = 0;
            if ( CUnrealFoliageConverter::AddGrassTypeAsset( package, (UInt32) i, *state.resolver, scene, report, rootNode ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "ProceduralFoliageSpawner" == className && !state.assemble )
        {
            UInt32 rootNode = 0;
            if ( CUnrealFoliageConverter::AddProceduralSpawnerAsset( package, (UInt32) i, *state.resolver, scene, report, rootNode ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "AnimBlueprint" == className && !state.assemble )
        {
            CUnrealAnimBlueprintReader reader;
            CUnrealAnimBlueprint animBlueprint;
            if ( !reader.Read( package, (UInt32) i, animBlueprint ) )
            {
                ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            if ( CUnrealAnimBlueprintConverter::AddToScene( animBlueprint, package, *state.resolver, scene, report ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
            CUnrealGraphReporter::AddToScene( package, (UInt32) i, *state.resolver, vfsPath, scene, report );
            continue;
        }
        if ( ( "IKRigDefinition" == className || "IKRetargeter" == className ) && !state.assemble )
        {
            ASSETCONVERTER::CAssetRigDocument document;
            if ( "IKRigDefinition" == className )
            {
                CUnrealIkRigReader reader;
                if ( !reader.Read( package, (UInt32) i, document ) )
                {
                    ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                    continue;
                }
                for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                    report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            }
            else
            {
                CUnrealRetargeterReader reader;
                if ( !reader.Read( package, (UInt32) i, document ) )
                {
                    ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                    continue;
                }
                for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                    report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            }
            if ( CUnrealRigConverter::AddToScene( document, *state.resolver, scene, report ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "ControlRigBlueprint" == className && !state.assemble )
        {
            CUnrealRigVMModelReader reader;
            CUnrealRigVMModel model;
            reader.SetOodleProvider( state.provider );
            if ( !reader.Read( package, (UInt32) i, model ) )
            {
                if ( reader.GetError().HasSubstr( "holds no RigVM model" ) >= 0 )
                    report.AddSkipped( "unreal", exports[ i ].objectName, "Class ControlRigBlueprint: the package holds no RigVM model (the editor data is not in the package)" );
                else
                    ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            if ( CUnrealControlRigConverter::AddToScene( package, model, *state.resolver, scene, report ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "ControlRigBlueprintGeneratedClass" == className && !state.assemble )
            continue;       // the generated class of a Control Rig is part of the ControlRigBlueprint
        if ( "SkeletalMeshLODSettings" == className && !state.assemble )
        {
            if ( state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class SkeletalMeshLODSettings: applied through the meshes that use it" );
            continue;
        }
        if ( !state.assemble && ( "BlueprintGeneratedClass" == className || "AnimBlueprintGeneratedClass" == className || IsGeneratedClassName( className ) ) )
            continue;       // the generated class and its default object are part of the Blueprint
        if ( !state.assemble )
        {
            const CORE::CString unconverted = GetUnconvertedAnimationKindReason( className );
            if ( !unconverted.IsNULLOrEmpty() )
            {
                if ( state.reportedClasses.insert( className ).second )
                    report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": " + unconverted );
                continue;
            }
        }
        if ( !state.assemble && ( "WidgetBlueprint" == className || "EditorUtilityBlueprint" == className || "EditorUtilityWidgetBlueprint" == className || "WidgetBlueprintGeneratedClass" == className ) )
        {
            if ( "WidgetBlueprint" == className )
                CUnrealGraphReporter::AddToScene( package, (UInt32) i, *state.resolver, vfsPath, scene, report );
            if ( state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": holds logic (graphs) only; graphs are not converted" );
            continue;
        }
        if ( "World" == className && !state.assemble )
        {
            // the converter reads the level (and its sublevels) itself and reports the read failures and notes
            UInt32 rootNode = 0;
            if ( CUnrealLevelConverter::AddToScene( package, (UInt32) i, *state.resolver, state.provider, state.textureFolder, scene, report, rootNode ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( "LevelSequence" == className && !state.assemble )
        {
            CUnrealMovieSceneReader reader;
            CUnrealMovieScene movieScene;
            if ( !reader.Read( package, (UInt32) i, movieScene ) )
            {
                ReportKindReadFailure( state, className, exports[ i ].objectName, reader.GetError() );
                continue;
            }
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                report.AddInfo( "unreal", exports[ i ].objectName, reader.GetNotes()[ n ] );
            UInt32 rootNode = 0;
            if ( CUnrealLevelSequenceConverter::AddToScene( package, movieScene, *state.resolver, scene, report, rootNode, state.provider ) && 0 == state.meshCount )
                scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
            continue;
        }
        if ( ( "MaterialFunction" == className || "MaterialFunctionMaterialLayer" == className || "MaterialFunctionMaterialLayerBlend" == className ) && !state.assemble )
        {
            if ( state.reportedClasses.insert( className ).second )
                report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": a material function is converted with the materials that use it" );
            continue;
        }
        if ( state.assemble && CUnrealDeferredPackages::IsReferenceDriven( className ) )
        {
            const UInt32 oodle = ( "Texture2D" == className || "StaticMesh" == className ) ? CountOodlePayloads( package ) : 0;
            state.deferred.Add( className, exports[ i ].objectName, vfsPath, oodle > 0 && !state.provider->IsAvailable() ?
                                CUnrealCapabilities::GetNeedsOodleText() + ": its data is in " + CORE::UInt32ToString( oodle ) + " payloads of the package trailer that are compressed with Oodle" : CORE::CString::Empty );
            continue;
        }
        if ( !state.reportedClasses.insert( className ).second )
            continue;
        const UInt32 oodlePayloads = ( "Texture2D" == className || "StaticMesh" == className || "TextureCube" == className ) ? CountOodlePayloads( package ) : 0;
        if ( oodlePayloads > 0 && !state.provider->IsAvailable() )
            report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": " + CUnrealCapabilities::GetNeedsOodleText() + ": its data is in " + CORE::UInt32ToString( oodlePayloads ) + " payloads of the package trailer that are compressed with Oodle" );
        else
            report.AddSkipped( "unreal", exports[ i ].objectName, "Class " + className + ": the asset kind is not yet supported by the Unreal importer; the properties can be read" );
    }
}

/*-------------------------------------------------------------------------*/

/** How much a skeletal mesh looks like the body of a character by its name */
static UInt32
BodyScore( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name.HasSubstr( "CombinedBody" ) >= 0 )
        return 3;
    if ( name.HasSubstr( "FullBody" ) >= 0 )
        return 2;
    if ( name.HasSubstr( "PreviewBody" ) >= 0 )
        return 1;
    return 0;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether the package belongs to the character: it is below the folder of the character asset and not in the folder of another
 *  character that the package carries along (the presets of its library are nested in a folder "EditableCharacters")
 */
static bool
IsContentOfCharacter( const CORE::CString& packageName, const CORE::CString& characterPackage )
{GUCEF_TRACE;

    const CORE::CString prefix = characterPackage + "/";
    if ( characterPackage.IsNULLOrEmpty() )
        return true;
    if ( 0 != packageName.HasSubstr( prefix ) )
        return false;
    return packageName.SubstrFromRange( prefix.Length(), packageName.Length() ).HasSubstr( "EditableCharacters/" ) < 0;
}

/*-------------------------------------------------------------------------*/

/** The part of a wardrobe item name that names its outfit: WI_Outfit gives Outfit */
static CORE::CString
OutfitStemOf( const CORE::CString& itemName )
{GUCEF_TRACE;

    return 0 == itemName.HasSubstr( "WI_" ) ? itemName.SubstrFromRange( 3, itemName.Length() ) : itemName;
}

/*-------------------------------------------------------------------------*/

/** Reads the hidden face map of a wardrobe item from its texture package (the archive is mounted); false with the reason in 'error' */
static bool
ReadHiddenFaceMap( const CUnrealWardrobeItem& item, SImportState& state, CUnrealHiddenFaceMap& map, CORE::CString& file, CORE::CString& error )
{GUCEF_TRACE;

    CUnrealPackage package;
    Int32 textureExport = -1;
    if ( !CUnrealMetaHumanTextures::OpenTexturePackage( item.bodyHiddenFaceMap, *state.resolver, package, textureExport, error ) )
        return false;
    CUnrealTextureConverter::SResult result;
    CUnrealHiddenFaceMap::TByteVector pixels;
    if ( !CUnrealTextureConverter::ConvertWithPixels( package, (UInt32) textureExport, state.provider, state.report, state.textureFolder, result, pixels ) )
    {
        error = result.error;
        return false;
    }
    if ( pixels.empty() )
    {
        error = "the source is a " + result.sourceFormat + " file; only raw sources are sampled";
        return false;
    }
    if ( !map.SetImage( pixels, result.width, result.height, result.channels ) )
    {
        error = "the pixels do not match the sizes of the texture";
        return false;
    }
    file = result.file;
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The engine removes the body faces that the hidden face map of a wardrobe item marks when it assembles the character with that
 *  outfit. Here they become a hidden face set of the scene: the triangles stay in the body, in submeshes of their own that the set
 *  hides while the outfit is worn. The outfits of the assembly are worn: their sets are active.
 */
/** The name of the groom binding of the archive whose source or target skeletal mesh is the package, empty for none */
static CORE::CString
FindGroomBindingOfSource( const CORE::CString& packageName, const SImportState& state )
{GUCEF_TRACE;

    for ( size_t b=0; b<state.groomBindings.size(); ++b )
    {
        const CUnrealGroomBinding& binding = state.groomBindings[ b ];
        if ( CUnrealObjectPathResolver::PackageNameOf( binding.GetSourceSkeletalMesh() ) == packageName || CUnrealObjectPathResolver::PackageNameOf( binding.GetTargetSkeletalMesh() ) == packageName )
            return binding.GetName();
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The submesh of a mesh the roots of a groom lie closest to (summed distance), -1 when no submesh can carry a binding */
static Int32
ChooseGroomBindSubMesh( const ASSETCONVERTER::CAssetMesh& mesh, const CUnrealGroomReader& groom )
{GUCEF_TRACE;

    ASSETCONVERTER::CHairRootBinder::TFloatVector roots;
    roots.reserve( (size_t) groom.GetStrandCount() * 3 );
    UInt32 point = 0;
    for ( size_t s=0; s<groom.GetStrandVertexCounts().size(); ++s )
    {
        roots.insert( roots.end(), groom.GetPositions().begin() + (size_t) point * 3, groom.GetPositions().begin() + (size_t) point * 3 + 3 );
        point += (UInt32) groom.GetStrandVertexCounts()[ s ];
    }
    Int32 best = -1;
    Float64 bestSum = 0.0;
    for ( size_t m=0; m<mesh.subMeshes.size(); ++m )
    {
        ASSETCONVERTER::CHairRootBinder binder;
        CORE::CString problem;
        ASSETCONVERTER::CHairRootBinder::TUInt32Vector triangles;
        ASSETCONVERTER::CHairRootBinder::TUInt32Vector joints;
        ASSETCONVERTER::CHairRootBinder::TFloatVector barycentrics;
        ASSETCONVERTER::CHairRootBinder::TFloatVector weights;
        ASSETCONVERTER::CHairRootBinder::TFloatVector moved;
        ASSETCONVERTER::CHairRootBinder::TFloatVector distances;
        if ( !binder.SetTarget( mesh.subMeshes[ m ], GUCEF_NULL, problem ) || !binder.Bind( roots, 1, triangles, barycentrics, joints, weights, moved, distances, problem ) )
            continue;
        Float64 sum = 0.0;
        for ( size_t d=0; d<distances.size(); ++d )
            sum += distances[ d ];
        if ( best < 0 || sum < bestSum )
        {
            best = (Int32) m;
            bestSum = sum;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/**
 *  The grooms of the character: a groom is worn when a groom binding that a wardrobe item puts on binds it (every groom
 *  with a binding when no wardrobe item names a binding). Its strand roots are bound to the head of the face of the DNA
 *  (level 0, the submesh with the head material) when the character has one, else to the submesh of the body LOD 0 they lie
 *  closest to, on the skin of the character. When the groom binding names a source skeletal mesh whose level of detail has
 *  the topology of the target, the strands are carried from that source to the target by the frame of their root triangle.
 */
static void
AddGroomsOfCharacter( const CUnrealCharacterAssembler::SResult& assembly, const CUnrealDnaConverter::SFaceResult* face, const CORE::CString& characterPackage, SImportState& state )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = *state.report;
    ASSETCONVERTER::CAssetScene& scene = *state.scene;
    GUCEF::vector< bool > named( state.groomBindings.size(), false );
    bool anyNamed = false;
    for ( size_t b=0; b<state.groomBindings.size(); ++b )
    {
        for ( size_t w=0; w<state.wardrobeItems.size(); ++w )
            if ( CUnrealObjectPathResolver::PackageNameOf( state.wardrobeItems[ w ].principalAsset ) == state.groomBindingPackages[ b ] )
                named[ b ] = true;
        anyNamed = anyNamed || named[ b ];
    }
    for ( size_t g=0; g<state.grooms.size(); ++g )
    {
        const CUnrealGroomReader& groom = *state.grooms[ g ];
        if ( !IsContentOfCharacter( state.groomPackages[ g ], characterPackage ) )
        {
            report.AddSkipped( "unreal", groom.GetName(), "Not part of the character: the package " + state.groomPackages[ g ] + " is content of another character or of the engine" );
            continue;
        }
        const CUnrealGroomBinding* binding = GUCEF_NULL;
        bool bound = false;
        for ( size_t b=0; b<state.groomBindings.size(); ++b )
        {
            if ( CUnrealObjectPathResolver::PackageNameOf( state.groomBindings[ b ].GetGroom() ) != state.groomPackages[ g ] )
                continue;
            bound = true;
            if ( !anyNamed || named[ b ] )
                binding = &state.groomBindings[ b ];
        }
        if ( bound && GUCEF_NULL == binding )
        {
            report.AddSkipped( "unreal", groom.GetName(), "Not put on by a wardrobe item of the character: no worn groom binding binds it" );
            continue;
        }
        Int32 bodyMesh = (Int32) assembly.bodyMeshFirst;
        Int32 subMesh = -1;
        const bool onFace = GUCEF_NULL != face && face->meshFirst < scene.m_meshes.size() && face->skinIndex == assembly.skinIndex;
        if ( onFace )
        {
            // the head of the face of the DNA, level 0: the submesh with the head material
            bodyMesh = (Int32) face->meshFirst;
            const ASSETCONVERTER::CAssetMesh& faceMesh = scene.m_meshes[ face->meshFirst ];
            for ( size_t m=0; m<faceMesh.subMeshes.size() && subMesh < 0; ++m )
                if ( face->headMaterial >= 0 && faceMesh.subMeshes[ m ].m_materialIndex == face->headMaterial && faceMesh.subMeshes[ m ].GetTriangleCount() > 0 )
                    subMesh = (Int32) m;
            if ( subMesh < 0 )
                subMesh = ChooseGroomBindSubMesh( faceMesh, groom );
        }
        else
            subMesh = (size_t) bodyMesh < scene.m_meshes.size() ? ChooseGroomBindSubMesh( scene.m_meshes[ (size_t) bodyMesh ], groom ) : -1;
        if ( subMesh < 0 )
            report.AddWarning( "unreal", groom.GetName(), "The " + CORE::CString( onFace ? "face" : "body" ) + " has no skinned submesh the groom can be bound to: the groom is converted unbound" );

        // the template: the level of the source skeletal mesh of the groom binding, when it has the topology of the target
        ASSETCONVERTER::CAssetScene templateScene;
        const ASSETCONVERTER::CAssetSubMesh* source = GUCEF_NULL;
        if ( subMesh >= 0 && GUCEF_NULL != binding && !binding->GetSourceSkeletalMesh().IsNULLOrEmpty() )
        {
            const CORE::CString sourcePackage = CUnrealObjectPathResolver::PackageNameOf( binding->GetSourceSkeletalMesh() );
            const ASSETCONVERTER::CAssetSubMesh& target = scene.m_meshes[ (size_t) bodyMesh ].subMeshes[ (size_t) subMesh ];
            const SPendingMesh* template_ = GUCEF_NULL;
            for ( size_t i=0; i<state.pending.size() && GUCEF_NULL == template_; ++i )
                if ( state.pending[ i ]->packageName == sourcePackage && state.pending[ i ]->outfitClass.IsNULLOrEmpty() && !state.pending[ i ]->mesh.GetLods().empty() )
                    template_ = state.pending[ i ];
            if ( GUCEF_NULL == template_ )
                report.AddInfo( "unreal", groom.GetName(), "The source skeletal mesh " + sourcePackage + " of the groom binding is not in the archive: the strands are bound without a template transfer" );
            else
            {
                ASSETCONVERTER::CConversionReport scratch;
                UInt32 sourceRoot = 0;
                GUCEF::vector< Int32 > noMaterials( template_->mesh.GetMaterialSlots().size(), -1 );
                if ( CUnrealSkeletalMeshConverter::AddToScene( template_->mesh, noMaterials, templateScene, scratch, sourceRoot ) )
                {
                    const size_t level = (size_t) std::max< Int32 >( 0, binding->GetSourceMeshLod() );
                    for ( size_t l=0; l<templateScene.m_meshes.size() && GUCEF_NULL == source; ++l )
                    {
                        if ( templateScene.m_meshes.size() > 1 && l != level )
                            continue;
                        for ( size_t m=0; m<templateScene.m_meshes[ l ].subMeshes.size(); ++m )
                            if ( ASSETCONVERTER::CHairRootBinder::IsSameTopology( templateScene.m_meshes[ l ].subMeshes[ m ], target ) )
                            {
                                source = &templateScene.m_meshes[ l ].subMeshes[ m ];
                                break;
                            }
                    }
                }
                if ( GUCEF_NULL == source )
                    report.AddInfo( "unreal", groom.GetName(), "No submesh of level " + CORE::Int32ToString( binding->GetSourceMeshLod() ) + " of the source skeletal mesh " + template_->mesh.GetName() + " has the topology of the target (" +
                                    CORE::UInt32ToString( target.GetVertexCount() ) + " vertices, " + CORE::UInt32ToString( target.GetTriangleCount() ) + " triangles): the strands are bound without a template transfer" );
            }
        }
        Int32 groomIndex = -1;
        CUnrealGroomConverter::AddGroom( groom, binding, subMesh < 0 ? -1 : bodyMesh, subMesh, (Int32) assembly.skinIndex, (Int32) assembly.rootNode, source, scene, report, groomIndex );
        if ( groomIndex >= 0 )
        {
            // the hair cards and helmet meshes of the levels of detail, bound to the same submesh as the strands, and the hair materials
            CUnrealGroomMeshImporter::SBinding meshBinding;
            meshBinding.mesh = subMesh < 0 ? -1 : bodyMesh;
            meshBinding.subMesh = subMesh;
            meshBinding.skin = (Int32) assembly.skinIndex;
            meshBinding.source = source;
            CUnrealGroomMeshImporter::AddMeshes( groom, groomIndex, meshBinding, *state.resolver, state.provider, scene, report );
            CUnrealGroomMeshImporter::AddMaterials( groomIndex, *state.resolver, scene, report );
        }

        // the groom item of the wardrobe: the baked groom texture of the low levels and the mask of the highlights, as the item names them
        if ( groomIndex >= 0 && GUCEF_NULL != binding )
        {
            CORE::CString bindingPackage;
            for ( size_t b=0; b<state.groomBindings.size(); ++b )
                if ( &state.groomBindings[ b ] == binding )
                    bindingPackage = state.groomBindingPackages[ b ];
            for ( size_t w=0; w<state.wardrobeItems.size(); ++w )
            {
                const CUnrealWardrobeItem& item = state.wardrobeItems[ w ];
                if ( bindingPackage.IsNULLOrEmpty() || CUnrealObjectPathResolver::PackageNameOf( item.principalAsset ) != bindingPackage )
                    continue;
                if ( item.bakedGroomTexture.IsNULLOrEmpty() && item.highlightsMask.IsNULLOrEmpty() && item.groomTextureMinLod < 0 )
                    continue;
                ASSETCONVERTER::CAssetGroom& placed = scene.m_grooms[ (size_t) groomIndex ];
                if ( item.groomTextureMinLod >= 0 )
                    placed.bakedTextureMinLod = (UInt32) item.groomTextureMinLod;
                if ( !item.bakedGroomTexture.IsNULLOrEmpty() )
                    placed.extras.SetAttribute( "bakedTexture", item.bakedGroomTexture );
                if ( !item.highlightsMask.IsNULLOrEmpty() )
                    placed.extras.SetAttribute( "highlightsMask", item.highlightsMask );
                CUnrealGroomMeshImporter::AddTextures( groomIndex, item.bakedGroomTexture, item.highlightsMask, *state.resolver, state.provider, state.textureFolder, scene, report );
                report.AddInfo( "unreal", groom.GetName(), "Wardrobe item " + item.name + ": baked groom texture " + ( item.bakedGroomTexture.IsNULLOrEmpty() ? CORE::CString( "none" ) : item.bakedGroomTexture ) + " (scene texture " + CORE::Int32ToString( placed.bakedTexture ) + ") from level " +
                                CORE::Int32ToString( item.groomTextureMinLod ) + ", highlights mask " + ( item.highlightsMask.IsNULLOrEmpty() ? CORE::CString( "none" ) : item.highlightsMask ) + "; the paths are also kept in the groom extras" );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
ApplyHiddenFaceMaps( const CUnrealCharacterAssembler::SResult& assembly, const CORE::CString& characterPackage, SImportState& state )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = *state.report;
    ASSETCONVERTER::CAssetScene& scene = *state.scene;
    if ( state.wardrobeItems.empty() || assembly.bodyHolderNode >= scene.m_nodes.size() )
        return;

    // the meshes of the body (its levels of detail); the materials of the head tile are left alone, and when the head tile has been
    // split off the UVs of the body tile are those of its textures (tile column 0), otherwise the body is UV tile 1002 (column 1)
    GUCEF::vector< UInt32 > bodyMeshes;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh >= 0 && (size_t) scene.m_nodes[ n ].mesh < scene.m_meshes.size() && scene.IsInSubtree( (UInt32) n, assembly.bodyHolderNode ) &&
             std::find( bodyMeshes.begin(), bodyMeshes.end(), (UInt32) scene.m_nodes[ n ].mesh ) == bodyMeshes.end() )
            bodyMeshes.push_back( (UInt32) scene.m_nodes[ n ].mesh );
    CUnrealHiddenFaceMap::TInt32Set leaveAlone;
    for ( size_t m=0; m<bodyMeshes.size(); ++m )
        for ( size_t s=0; s<scene.m_meshes[ bodyMeshes[ m ] ].subMeshes.size(); ++s )
        {
            const Int32 material = scene.m_meshes[ bodyMeshes[ m ] ].subMeshes[ s ].m_materialIndex;
            if ( material >= 0 && (size_t) material < scene.m_materials.size() && scene.m_materials[ (size_t) material ].m_name.HasSubstr( "_UDIM1001" ) >= 0 )
                leaveAlone.insert( material );
        }
    const Int32 tile = leaveAlone.empty() ? 1 : 0;

    for ( size_t w=0; w<state.wardrobeItems.size(); ++w )
    {
        const CUnrealWardrobeItem& item = state.wardrobeItems[ w ];
        // the items of the character only, not those of the characters of its library that the archive carries along
        if ( item.bodyHiddenFaceMap.IsNULLOrEmpty() || !IsContentOfCharacter( item.packageName, characterPackage ) )
            continue;
        if ( scene.m_hiddenFaceSets.size() >= ASSETCONVERTER::CAssetHiddenFaceSet::MaxSets )
        {
            report.AddSkipped( "unreal", item.name, "The hidden face map is not applied: the scene has " + CORE::UInt32ToString( ASSETCONVERTER::CAssetHiddenFaceSet::MaxSets ) + " hidden face sets already" );
            continue;
        }
        CUnrealHiddenFaceMap map;
        if ( item.hasMaxCullValue )
            map.SetMaxCullValue( item.maxCullValue );
        if ( item.hasMinKeepValue )
            map.SetMinKeepValue( item.minKeepValue );
        CORE::CString file;
        CORE::CString error;
        if ( !ReadHiddenFaceMap( item, state, map, file, error ) )
        {
            report.AddWarning( "unreal", item.name, "The hidden face map " + item.bodyHiddenFaceMap + " cannot be used, the body shows through the outfit where it intersects: " + error );
            continue;
        }

        // the garments of the outfit: those named after it; when none is, the outfit is everything the assembly put on
        ASSETCONVERTER::CAssetHiddenFaceSet set;
        set.name = item.name;
        set.active = true;
        const CORE::CString stem = OutfitStemOf( item.name );
        for ( size_t g=0; g<assembly.garmentHolderNodes.size(); ++g )
            if ( assembly.garmentHolderNodes[ g ] < scene.m_nodes.size() && scene.m_nodes[ assembly.garmentHolderNodes[ g ] ].name.HasSubstr( stem ) >= 0 )
                set.garments.push_back( scene.m_nodes[ assembly.garmentHolderNodes[ g ] ].name );
        if ( set.garments.empty() )
            for ( size_t g=0; g<assembly.garmentHolderNodes.size(); ++g )
                if ( assembly.garmentHolderNodes[ g ] < scene.m_nodes.size() )
                    set.garments.push_back( scene.m_nodes[ assembly.garmentHolderNodes[ g ] ].name );

        const UInt32 bit = ASSETCONVERTER::CAssetHiddenFaceSet::BitOf( (UInt32) scene.m_hiddenFaceSets.size() );
        CORE::CString levels;
        UInt32 bandVertices = 0;
        for ( size_t m=0; m<bodyMeshes.size(); ++m )
        {
            CUnrealHiddenFaceMap::SResult result;
            map.HideFaces( scene.m_meshes[ bodyMeshes[ m ] ], bit, tile, leaveAlone, result );
            set.hiddenTriangles += result.hiddenTriangles;
            if ( 0 == m )
                bandVertices = result.bandVertices;
            levels += ( 0 == m ? "" : ", " ) + scene.m_meshes[ bodyMeshes[ m ] ].name + " " + CORE::UInt32ToString( result.hiddenTriangles ) + " of " + CORE::UInt32ToString( result.triangles );
        }
        Float32 hiddenShare = 0.0f, bandShare = 0.0f;
        map.GetCoverage( hiddenShare, bandShare );
        set.source = ASSETCONVERTER::CVfsPaths::NameOf( item.bodyHiddenFaceMap ) + ": triangles of UV tile 1002 of the body whose texels all lie below " + CORE::FloatToString( map.GetMaxCullValue() );
        scene.m_hiddenFaceSets.push_back( set );
        CORE::CString garmentList;
        for ( size_t g=0; g<set.garments.size(); ++g )
            garmentList += ( 0 == g ? "" : ", " ) + set.garments[ g ];
        report.AddInfo( "unreal", item.name, "Hidden face set of the outfit (" + garmentList + "), active: the hidden face map " + ASSETCONVERTER::CVfsPaths::NameOf( item.bodyHiddenFaceMap ) + " (" +
                        CORE::UInt32ToString( map.GetWidth() ) + " x " + CORE::UInt32ToString( map.GetHeight() ) + ", " + CORE::FloatToString( hiddenShare * 100.0f ) + " percent of the texels below " +
                        CORE::FloatToString( map.GetMaxCullValue() ) + ") hides " + levels + " triangles of the body levels in the tile of the map; the triangles stay in the body as submeshes of the set" );
        if ( bandVertices > 0 )
            report.AddApproximation( "unreal", item.name, CORE::UInt32ToString( bandVertices ) + " vertices of the first level of the body lie where the hidden face map is between " + CORE::FloatToString( map.GetMaxCullValue() ) + " and " +
                                     CORE::FloatToString( map.GetMinKeepValue() ) + " (" + CORE::FloatToString( bandShare * 100.0f ) + " percent of the texels): the engine moves them inwards along their normals, the converter keeps them in place" );
        if ( !item.hasMaxCullValue || !item.hasMinKeepValue )
            report.AddApproximation( "unreal", item.name, "the wardrobe item stores no cull and keep values for its hidden face map: the values " + CORE::FloatToString( map.GetMaxCullValue() ) + " and " + CORE::FloatToString( map.GetMinKeepValue() ) +
                                     " are assumed" );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Fits the garment of an outfit to the body of the character: the RBF of the body part of the outfit moves the garment from the body the
 *  outfit was made on to this body. The outcome is in the item: the plan, and the field when the garment moved (the cloth follows it)
 */
static void
ResizeOutfitGarment( SPendingMesh& item, const CUnrealSkeletalMesh& body, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.outfitCollection )
        return;
    if ( 0 == CUnrealOutfitConverter::GetBodyPartCount( *item.outfitCollection ) )
    {
        report.AddInfo( "unreal", item.mesh.GetName(), "The outfit has no resizing data (no body part): the garment stays in the size it was made in" );
        return;
    }
    CUnrealOutfitConverter::CResizeField* field = new CUnrealOutfitConverter::CResizeField;
    CORE::CString refusal;
    if ( !CUnrealOutfitResizer::Prepare( *item.outfitCollection, item.outfitCustomResizing, body, item.mesh.GetSkeleton(), *field, item.resizePlan, refusal ) )
    {
        delete field;
        report.AddWarning( "unreal", item.mesh.GetName(), "The outfit is not resized to the body " + body.GetName() + ": " + refusal );
        return;
    }
    item.resizePlanned = true;
    const CUnrealOutfitResizer::SPlan& plan = item.resizePlan;
    const CORE::CString facts = "body part " + CORE::UInt32ToString( plan.bodyPart ) + " of the outfit (" + CORE::UInt32ToString( plan.sampleCount ) + " samples) made on " +
                                ( plan.sourceBody.IsNULLOrEmpty() ? CORE::CString( "a body it does not name" ) : plan.sourceBody ) + ( plan.partNamesBody ? ", the body of the character" : ", not named like the body of the character" );
    if ( !plan.resize )
    {
        delete field;
        report.AddInfo( "unreal", item.mesh.GetName(), "The garment is made on this body, not resized: " + facts + ", the samples lie within " + CORE::FloatToString( (Float32) CUnrealOutfitResizer::SameBodyTolerance ) + " cm of it" );
        return;
    }
    CUnrealOutfitResizer::ResizeGarment( *field, item.mesh );
    item.resize = field;
    report.AddInfo( "unreal", item.mesh.GetName(), "The garment is resized to the body " + body.GetName() + " by the RBF of " + facts + "; the samples move up to " + CORE::FloatToString( (Float32) plan.largestDisplacement ) + " cm" );
}

/*-------------------------------------------------------------------------*/

/**
 *  Reads the records of the character asset that no texture was assigned to and keeps those that are DNA: the first face DNA and the
 *  first body DNA. The other records are the state data of the character tools, which is not converted.
 */
static void
ReadDnaRecords( CUnrealPackage& package, const CORE::CString& characterName, SImportState& state )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = *state.report;
    const CUnrealMetaHumanCharacter& character = *state.character;
    for ( size_t r=0; r<character.records.size(); ++r )
    {
        if ( character.records[ r ].texture >= 0 || character.records[ r ].method < 0 )
            continue;
        CORE::CDynamicBuffer bytes;
        CORE::CString error;
        bool providerMissing = false;
        if ( !character.ReadRecordThrough( package, (UInt32) r, state.provider, &report, bytes, error, providerMissing ) )
        {
            if ( providerMissing )
                report.AddSkipped( "unreal", characterName, "Payload record " + CORE::UInt64ToString( r ) + " of the character: " + CUnrealCapabilities::GetNeedsOodleText() + ": " + error );
            else
                report.AddWarning( "unreal", characterName, "Payload record " + CORE::UInt64ToString( r ) + " of the character cannot be read: " + error );
            continue;
        }
        if ( !CUnrealDnaReader::IsDna( bytes.GetConstBufferPtr(), bytes.GetDataSize() ) )
            continue;
        CUnrealDnaReader* dna = new CUnrealDnaReader;
        if ( !dna->Read( bytes.GetConstBufferPtr(), bytes.GetDataSize(), error ) )
        {
            report.AddError( "unreal", characterName, "The DNA in payload record " + CORE::UInt64ToString( r ) + " is refused: " + error );
            delete dna;
            continue;
        }
        const bool isBody = dna->GetDescriptor().databaseName.HasSubstr( "MHB" ) == 0;
        CUnrealDnaReader*& slot = isBody ? state.bodyDna : state.faceDna;
        if ( GUCEF_NULL != slot )
        {
            report.AddInfo( "unreal", characterName, "Payload record " + CORE::UInt64ToString( r ) + " is another " + CORE::CString( isBody ? "body" : "face" ) + " DNA: the first one is converted" );
            delete dna;
            continue;
        }
        slot = dna;
        report.AddInfo( "unreal", characterName, CORE::CString( isBody ? "Body" : "Face" ) + " DNA " + CORE::UInt32ToString( dna->GetGeneration() ) + "." + CORE::UInt32ToString( dna->GetVersion() ) + " (" + dna->GetDescriptor().databaseName + "): " +
                        CORE::UInt64ToString( dna->GetMeshes().size() ) + " meshes, " + CORE::UInt64ToString( dna->GetDefinition().joints.size() ) + " joints, " + CORE::UInt64ToString( dna->GetDefinition().blendShapes.size() ) + " blend shape channels" );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The face of the character from its DNA. The body DNA of a 5.7 character gives its rig to the skin of the body when the character has
 *  a skeletal mesh body (the body meshes of the DNA are not added: the skeletal mesh is the body); a character without a body mesh gets
 *  the face only (the body of the 5.6 characters is made by the tools of the engine from the state data and is not in the package).
 *  @return the result of the face when it was added
 */
static bool
AddFaceOfCharacter( const CORE::CString& characterName, const CUnrealCharacterAssembler::SResult* assembly, SImportState& state, CUnrealDnaConverter::SFaceResult& face )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = *state.report;
    if ( GUCEF_NULL == state.faceDna )
        return false;
    if ( !CUnrealDnaConverter::AddFace( *state.faceDna, characterName, assembly, *state.scene, report, face ) )
        return false;
    if ( GUCEF_NULL != state.bodyDna )
    {
        if ( GUCEF_NULL != assembly )
        {
            // the rig of the body DNA on the skin of the body: the skeletal mesh of the character is the body
            CUnrealDnaConverter::SFaceResult bodyRig;
            CUnrealDnaConverter::AddBodyRig( *state.bodyDna, characterName, *assembly, *state.scene, report, bodyRig );
        }
        else
            report.AddSkipped( "unreal", characterName, "The body DNA of the character (" + CORE::UInt64ToString( state.bodyDna->GetMeshes().size() ) + " meshes, " + CORE::UInt64ToString( state.bodyDna->GetDefinition().joints.size() ) +
                               " joints) is not converted: the character has no skeletal mesh to be its body, and the body meshes of the DNA are not made into a character" );
    }
    else if ( GUCEF_NULL == assembly )
        report.AddInfo( "unreal", characterName, "Body: generated by the MetaHuman tools from the body state, not in the pack; the character is the face" );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The face textures of the character (the group face) on the head material of the DNA face */
static void
AttachFaceTextures( const CUnrealDnaConverter::SFaceResult& face, SImportState& state )
{GUCEF_TRACE;

    if ( !state.haveCharacter || face.headMaterial < 0 || (size_t) face.headMaterial >= state.scene->m_materials.size() )
        return;
    const CUnrealMetaHumanCharacter& character = *state.character;
    ASSETCONVERTER::CAssetMaterial& material = state.scene->m_materials[ (size_t) face.headMaterial ];
    for ( size_t t=0; t<character.textures.size() && t<state.textureIndices.size(); ++t )
    {
        if ( state.textureIndices[ t ] < 0 || "face" != character.textures[ t ].group )
            continue;
        if ( "Basecolor" == character.textures[ t ].type )
            material.m_baseColorTexture = ASSETCONVERTER::CAssetTextureReference( state.textureIndices[ t ] );
        else if ( "Normal" == character.textures[ t ].type )
            material.m_normalTexture = ASSETCONVERTER::CAssetTextureReference( state.textureIndices[ t ] );
    }
}

/*-------------------------------------------------------------------------*/

/** Makes one scene of the character from the collected skeletal meshes: the body, the garments on its skeleton, materials, textures and the presentation hints */
static void
AssembleCharacter( const CORE::CString& archiveName, SImportState& state )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = *state.report;
    ASSETCONVERTER::CAssetScene& scene = *state.scene;
    const CUnrealMetaHumanCharacter* character = state.haveCharacter ? state.character : GUCEF_NULL;
    const CORE::CString characterName = GUCEF_NULL != character && !character->nameOverride.IsNULLOrEmpty() ? character->nameOverride : ( GUCEF_NULL != character ? character->name : archiveName );
    const CORE::CString characterPackage = GUCEF_NULL != character ? character->packageName : CORE::CString::Empty;
    if ( state.pending.empty() )
    {
        // a character without skeletal meshes is its face: the DNA of the character asset
        CUnrealDnaConverter::SFaceResult face;
        if ( !AddFaceOfCharacter( characterName, GUCEF_NULL, state, face ) )
            return;
        state.meshCount = 1;
        scene.m_name = characterName;
        scene.m_coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
        if ( GUCEF_NULL != character )
            state.textureCount += CUnrealMetaHumanTextures::ApplyOverrides( *character, characterName, *state.resolver, state.provider, state.textureFolder, scene, report, state.textureIndices );
        AttachFaceTextures( face, state );
        if ( GUCEF_NULL != character )
        {
            CORE::CDataNode record( CUnrealPresentationHints::CharacterKey );
            CUnrealMetaHumanTextures::DescribeCharacter( *character, characterName, state.textureIndices, scene, record );
            scene.m_extras.AddChild( record );
        }
        return;
    }

    // the outfits: an outfit or cloth asset is worn when a wardrobe item puts it on (all outfit assets when no item names
    // one); the skeletal meshes that the Dataflow graphs of the outfits import are their sources, converted through them
    CORE::CString wornOutfits;
    CUnrealOutfitSelection outfits;
    {
        GUCEF::vector< Int32 > outfitOfItem( state.pending.size(), -1 );
        for ( size_t i=0; i<state.pending.size(); ++i )
        {
            const SPendingMesh& item = *state.pending[ i ];
            if ( !item.outfitClass.IsNULLOrEmpty() && IsContentOfCharacter( item.packageName, characterPackage ) )
                outfitOfItem[ i ] = (Int32) outfits.AddOutfit( item.packageName, item.outfitClass, item.outfitDataflow, item.outfitSources );
        }
        for ( size_t w=0; w<state.wardrobeItems.size(); ++w )
            outfits.AddWardrobePrincipal( state.wardrobeItems[ w ].principalAsset );
        for ( GUCEF::map< CORE::CString, CORE::CString::StringVector >::const_iterator graph=state.dataflowSources.begin(); graph!=state.dataflowSources.end(); ++graph )
            outfits.AddDataflowGraph( graph->first, graph->second, IsContentOfCharacter( graph->first, characterPackage ) );
        outfits.Select();
        for ( size_t i=0; i<state.pending.size(); ++i )
        {
            SPendingMesh& item = *state.pending[ i ];
            if ( outfitOfItem[ i ] < 0 )
                continue;
            if ( outfits.IsWorn( (UInt32) outfitOfItem[ i ] ) )
                wornOutfits += ( wornOutfits.IsNULLOrEmpty() ? "" : ", " ) + item.mesh.GetName();
            else
            {
                item.excluded = true;
                report.AddSkipped( "unreal", item.mesh.GetName(), "Not put on by a wardrobe item of the character: the " + item.outfitClass + " is a source of the outfit that is worn" );
            }
        }
    }

    // the body: the best name, then the most bones and vertices, among the content of the character
    Int32 body = -1;
    for ( size_t i=0; i<state.pending.size(); ++i )
    {
        const SPendingMesh& item = *state.pending[ i ];
        if ( !item.outfitClass.IsNULLOrEmpty() )
            continue;
        if ( !IsContentOfCharacter( item.packageName, characterPackage ) || item.mesh.GetLods().empty() || item.mesh.GetSkeleton().GetBones().empty() )
            continue;
        if ( body < 0 )
        {
            body = (Int32) i;
            continue;
        }
        const SPendingMesh& best = *state.pending[ (size_t) body ];
        const UInt32 score = BodyScore( item.mesh.GetName() );
        const UInt32 bestScore = BodyScore( best.mesh.GetName() );
        if ( score > bestScore || ( score == bestScore && ( item.mesh.GetSkeleton().GetBones().size() > best.mesh.GetSkeleton().GetBones().size() ||
            ( item.mesh.GetSkeleton().GetBones().size() == best.mesh.GetSkeleton().GetBones().size() && 0 == bestScore && item.mesh.GetVertexCount( 0 ) > best.mesh.GetVertexCount( 0 ) ) ) ) )
            body = (Int32) i;
    }
    if ( body < 0 )
    {
        report.AddError( "unreal", characterName, "The archive has no skeletal mesh that can carry a character" );
        return;
    }

    // the garments: the other content of the character that fits the skeleton of the body; the rest is left out with the reason
    GUCEF::vector< size_t > parts;
    parts.push_back( (size_t) body );
    for ( size_t i=0; i<state.pending.size(); ++i )
    {
        if ( (Int32) i == body )
            continue;
        const SPendingMesh& item = *state.pending[ i ];
        if ( item.excluded )
            continue;
        if ( !IsContentOfCharacter( item.packageName, characterPackage ) )
            report.AddSkipped( "unreal", item.mesh.GetName(), "Not part of the character " + characterName + ": the package " + item.packageName + " is content of another character or of the engine" );
        else if ( item.outfitClass.IsNULLOrEmpty() && outfits.IsOutfitSource( item.packageName ) )
            report.AddSkipped( "unreal", item.mesh.GetName(), "Source of outfit " + wornOutfits + ", converted through the outfit asset" );
        else if ( BodyScore( item.mesh.GetName() ) > 0 )
            report.AddSkipped( "unreal", item.mesh.GetName(), "Not part of the character " + characterName + ": another body mesh, " + state.pending[ (size_t) body ]->mesh.GetName() + " is the body" );
        else if ( !FindGroomBindingOfSource( item.packageName, state ).IsNULLOrEmpty() )
            report.AddSkipped( "unreal", item.mesh.GetName(), "Groom binding source mesh of " + FindGroomBindingOfSource( item.packageName, state ) + ": the groom is bound to the body of the character" );
        else if ( !CUnrealCharacterAssembler::IsCompatible( state.pending[ (size_t) body ]->mesh.GetSkeleton(), item.mesh.GetSkeleton() ) )
            report.AddSkipped( "unreal", item.mesh.GetName(), "Not skinned onto the body: its skeleton of " + CORE::UInt64ToString( item.mesh.GetSkeleton().GetBones().size() ) + " bones (first bone " + ( item.mesh.GetSkeleton().GetBones().empty() ? CORE::CString( "none" ) : item.mesh.GetSkeleton().GetBones()[ 0 ].name ) +
                               ") does not fit the skeleton of " + state.pending[ (size_t) body ]->mesh.GetName() + " (" + CORE::UInt64ToString( state.pending[ (size_t) body ]->mesh.GetSkeleton().GetBones().size() ) + " bones, first bone " +
                               ( state.pending[ (size_t) body ]->mesh.GetSkeleton().GetBones().empty() ? CORE::CString( "none" ) : state.pending[ (size_t) body ]->mesh.GetSkeleton().GetBones()[ 0 ].name ) + ")" );
        else if ( item.mesh.GetLods().empty() )
            report.AddSkipped( "unreal", item.mesh.GetName(), "The garment has no LOD models" );
        else
            parts.push_back( i );
    }

    // the garments of outfits are fitted to the body, in the frame of the outfit and before the assembly moves them into the shared bind pose
    for ( size_t p=1; p<parts.size(); ++p )
        ResizeOutfitGarment( *state.pending[ parts[ p ] ], state.pending[ parts[ 0 ] ]->mesh, report );

    // the materials of the parts, each package opened again for its material references
    GUCEF::vector< GUCEF::vector< Int32 > > slotMaterials( parts.size() );
    for ( size_t p=0; p<parts.size(); ++p )
    {
        const SPendingMesh& item = *state.pending[ parts[ p ] ];
        slotMaterials[ p ].assign( item.mesh.GetMaterialSlots().size(), -1 );
        CUnrealPackage package;
        if ( !package.Open( item.packageFile ) )
        {
            report.AddWarning( "unreal", item.mesh.GetName(), "The package cannot be opened again for its materials: " + package.GetError() );
            continue;
        }
        CUnrealMaterialImporter::AddMaterialsOfMesh( package, item.mesh, *state.resolver, scene, report, slotMaterials[ p ] );
    }

    CUnrealCharacterAssembler::TPartVector garments;
    for ( size_t p=1; p<parts.size(); ++p )
        garments.push_back( CUnrealCharacterAssembler::SPart( &state.pending[ parts[ p ] ]->mesh, &slotMaterials[ p ] ) );
    CUnrealCharacterAssembler::SResult assembly;
    if ( !CUnrealCharacterAssembler::Assemble( characterName, CUnrealCharacterAssembler::SPart( &state.pending[ parts[ 0 ] ]->mesh, &slotMaterials[ 0 ] ), garments, scene, report, assembly ) )
        return;
    state.meshCount = (UInt32) parts.size();
    scene.m_name = characterName;

    // the cloths of the garments made from outfits with a simulation mesh, on the skin of the character
    for ( size_t p=1; p<parts.size(); ++p )
    {
        const SPendingMesh& item = *state.pending[ parts[ p ] ];
        if ( GUCEF_NULL == item.cloth || p - 1 >= assembly.garmentMeshFirst.size() || item.clothPiece >= item.cloth->GetPieces().size() )
            continue;
        const CUnrealChaosClothReader::TCollectionVector& lods = item.cloth->GetPieces()[ item.clothPiece ].GetLods();
        for ( UInt32 l=0; l<(UInt32) lods.size(); ++l )
        {
            if ( 0 == CUnrealOutfitConverter::GetSimVertexCount( lods[ l ] ) )
                continue;
            GUCEF::vector< UInt32 > colliderNodes;
            CUnrealCollisionConverter::AddPhysicsAssetCollidersOfPath( CUnrealOutfitConverter::GetPhysicsAssetPath( lods[ l ] ), item.mesh.GetName(), *state.resolver, assembly.rootNode, scene, report, colliderNodes );
            Int32 clothIndex = -1;
            CUnrealOutfitConverter::AddCloth( *item.cloth, item.clothPiece, l, assembly.garmentMeshFirst[ p - 1 ] + l, assembly.skinIndex, colliderNodes, &assembly, scene, report, clothIndex, item.resize );
        }
    }

    // the resizing and the measurements of the outfits, on the node of their garment
    for ( size_t p=1; p<parts.size(); ++p )
    {
        const SPendingMesh& item = *state.pending[ parts[ p ] ];
        if ( GUCEF_NULL == item.outfitCollection || p - 1 >= assembly.garmentHolderNodes.size() || assembly.garmentHolderNodes[ p - 1 ] >= scene.m_nodes.size() )
            continue;
        CORE::CDataNode* record = scene.m_nodes[ assembly.garmentHolderNodes[ p - 1 ] ].extras.AddChild( "outfitResizing", GUCEF_DATATYPE_OBJECT );
        record->SetAttribute( "resized", GUCEF_NULL != item.resize );
        if ( item.resizePlanned )
        {
            record->SetAttribute( "bodyPart", item.resizePlan.bodyPart );
            record->SetAttribute( "sourceBody", item.resizePlan.sourceBody );
            record->SetAttribute( "sampleCount", item.resizePlan.sampleCount );
            record->SetAttribute( "largestSampleDisplacement", (Float32) item.resizePlan.largestDisplacement );
        }
        CUnrealOutfitResizer::DescribeMeasurements( *item.outfitCollection, *record->AddChild( "measurements", GUCEF_DATATYPE_OBJECT ) );
    }

    // the face from the DNA of the character asset, on the skeleton of the body
    CUnrealDnaConverter::SFaceResult face;
    const bool haveFace = AddFaceOfCharacter( characterName, &assembly, state, face );

    // the textures of the character asset on the materials, and the extras for the viewer
    CORE::CString::StringVector unassigned;
    if ( GUCEF_NULL != character )
    {
        state.textureCount += CUnrealMetaHumanTextures::ApplyOverrides( *character, characterName, *state.resolver, state.provider, state.textureFolder, scene, report, state.textureIndices );
        CUnrealMetaHumanTextures::AttachToMaterials( *character, state.textureIndices, scene, report, unassigned );
        CORE::CDataNode record( CUnrealPresentationHints::CharacterKey );
        CUnrealMetaHumanTextures::DescribeCharacter( *character, characterName, state.textureIndices, scene, record );
        if ( !unassigned.empty() )
        {
            CORE::CDataNode* list = record.AddChild( "unassignedTextures" );
            for ( size_t u=0; u<unassigned.size(); ++u )
                list->SetAttribute( CORE::UInt32ToString( (UInt32) u ), unassigned[ u ] );
        }
        record.SetAttribute( "skeletonSockets", state.socketCount );
        record.SetAttribute( "skeletonVirtualBones", state.virtualBoneCount );
        scene.m_extras.AddChild( record );
    }

    // the face of the DNA has the textures of the face, and replaces the head of the body
    if ( haveFace )
    {
        AttachFaceTextures( face, state );
        CUnrealDnaConverter::HideBodyHead( assembly, characterName + " face from DNA", scene, report );
    }

    // the hair of the character, bound to the body
    AddGroomsOfCharacter( assembly, haveFace ? &face : GUCEF_NULL, characterPackage, state );

    // the body faces under the outfits: after the textures, when the UVs of the body tile are final
    ApplyHiddenFaceMaps( assembly, characterPackage, state );
    CUnrealPresentationHints::SHints hints;
    if ( CUnrealPresentationHints::Build( scene, assembly, character, characterName, report, hints ) )
    {
        CORE::CDataNode presentation( CUnrealPresentationHints::ExtrasKey );
        CUnrealPresentationHints::ToDataNode( hints, character, characterName, presentation );
        scene.m_extras.AddChild( presentation );
        report.AddInfo( "unreal", characterName, "Presentation: portrait of the head" + CORE::CString( hints.headEstimated ? " (head bounds estimated)" : "" ) + ", the character is " + CORE::FloatToString( hints.boundsMax.v[ 1 ] - hints.boundsMin.v[ 1 ] ) + " m tall" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();
    out.m_name = CORE::ExtractFilename( vfsPath );

    CUnrealObjectPathResolver resolver;
    resolver.SetContext( &context );
    resolver.SetRecorder( &out );
    SImportState state;
    state.scene = &out;
    state.report = &report;
    state.resolver = &resolver;
    state.meshCount = 0;
    state.sceneFactsSet = false;

    // the oodle provider of this load: the tool is started when the first payload needs it and ends with the load
    COodleToolProvider oodle;
    oodle.SetCancellationSource( &report );
    state.provider = &oodle;
    CUnrealCapabilities::NoteOodleStatusOnce();
    state.assetName = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
    if ( !context.GetManifest().GetIntermediatePath().IsNULLOrEmpty() )
        state.textureFolder = ASSETCONVERTER::CVfsPaths::Join( context.GetManifest().GetIntermediatePath(), "embedded/" + state.assetName );

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ).Lowercase();
    if ( "mhpkg" == extension )
    {
        // the archive is mounted like any other, its packages are then read one by one
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CString mountName = "unreal_pack_";
        for ( UInt32 c=0; c<vfsPath.Length(); ++c )
            mountName += ( isalnum( (unsigned char) vfsPath[ c ] ) ? vfsPath[ c ] : '_' );
        CORE::CString archiveType;
        if ( !vfs.TryGetArchiveTypeForFile( vfsPath, archiveType ) || archiveType.IsNULLOrEmpty() || !vfs.MountArchive( mountName, vfsPath, archiveType, mountName, false, false ) )
        {
            report.AddError( "unreal", vfsPath, "The archive cannot be mounted: no archive plugin handles .mhpkg files" );
            return false;
        }
        resolver.AddPackagesOf( mountName );
        state.assemble = true;
        state.intermediateFolder = context.GetManifest().GetIntermediatePath();
        state.assetName = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, mountName, true, true, CORE::CString::EmptyStringSet, 1000000 );
        std::sort( files.begin(), files.end() );
        for ( size_t i=0; i<files.size(); ++i )
        {
            const CORE::CString fileExtension = ASSETCONVERTER::CVfsPaths::ExtensionOf( files[ i ] ).Lowercase();
            if ( "uasset" == fileExtension || "umap" == fileExtension )
                ImportPackageFile( files[ i ], state );
        }
        if ( state.pending.empty() && GUCEF_NULL == state.faceDna )
            report.AddSkipped( "unreal", vfsPath, "The archive holds no skeletal mesh of the character: it carries the character definition only" +
                               CORE::CString( state.haveCharacter ? " (" + CORE::UInt64ToString( state.character->textures.size() ) + " textures of its own)" : "" ) +
                               ", whose body and head the MetaHuman tools generate; there is no geometry to convert" );
        AssembleCharacter( state.assetName, state );
        // the textures the materials name are packages of the archive: it stays mounted until they are read
        if ( !out.m_materials.empty() )
            CUnrealTextureConverter::AttachToMaterials( resolver, state.provider, state.textureFolder, out, report );
        if ( !out.m_particleSystems.empty() )
            CUnrealParticleMaterialBaker::Bake( resolver, state.provider, state.textureFolder, out, report );
        state.deferred.Report( out, state.assetName, report );
        vfs.UnmountArchiveByName( mountName );
    }
    else
    {
        ImportPackageFile( vfsPath, state );
        // the textures the materials name, now that all their materials exist
        if ( !out.m_materials.empty() )
            CUnrealTextureConverter::AttachToMaterials( resolver, state.provider, state.textureFolder, out, report );
        if ( !out.m_particleSystems.empty() )
            CUnrealParticleMaterialBaker::Bake( resolver, state.provider, state.textureFolder, out, report );
    }
    oodle.Stop();
    CUnrealDataExporter::ResolveEnumDisplays( out.m_dataObjects );
    CUnrealSoundConcurrencyConverter::ReportUsage( out, report );
    if ( state.meshCount > 0 || !out.m_dataObjects.empty() || state.textureCount > 0 || state.soundCount > 0 || !out.m_particleSystems.empty() || !out.m_soundEmitters.empty() || !out.m_animations.empty() || !out.m_animationGraphs.empty() || !out.m_rigDocuments.empty() ||
         !out.m_foliageTypes.empty() || !out.m_grassTypes.empty() || !out.m_terrains.empty() || !out.m_nodes.empty() ||
         !out.m_parameterCollections.empty() || !out.m_curves.empty() || !out.m_subsurfaceProfiles.empty() || !out.m_lightProfiles.empty() || GUCEF_NULL != out.m_extras.FindChild( "proceduralFoliageSpawner" ) ||
         GUCEF_NULL != out.m_extras.FindChild( "dataflowGraphs" ) )
        return true;

    // nothing converted: when every part of the package was left out for a reason that is in the report (kinds that are not
    // converted, sources the reader does not support) and nothing failed, the package is skipped, not failed
    ASSETCONVERTER::CConversionReportEntry* entry = report.GetCurrentEntry();
    if ( GUCEF_NULL != entry && !entry->HasErrors() && entry->GetItemCount( ASSETCONVERTER::REPORTITEM_SKIPPED ) > 0 )
        report.SetCurrentAssetSkipped();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealImporter::IndexPack( ASSETCONVERTER::CAssetPackContext& context )
{GUCEF_TRACE;

    const CORE::CString::StringVector& files = context.GetFiles();
    UInt32 indexed = 0;
    for ( size_t i=0; i<files.size(); ++i )
    {
        const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( files[ i ] ).Lowercase();
        if ( "uasset" != extension && "umap" != extension )
            continue;
        CUnrealPackage package;
        if ( !package.Open( context.ToVfsPath( files[ i ] ) ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUNREAL: The package " << files[ i ] << " is not indexed: " << package.GetError() );
            continue;
        }
        const CORE::CString packageName = CUnrealObjectPathResolver::PackageNameOfPackFile( package.GetSummary().packageName, context.GetSourceRoot(), files[ i ] );
        if ( !packageName.IsNULLOrEmpty() )
        {
            context.SetIndexEntry( PackageIndexName, packageName, files[ i ] );
            ++indexed;
        }
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUNREAL: Indexed " << indexed << " packages" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
