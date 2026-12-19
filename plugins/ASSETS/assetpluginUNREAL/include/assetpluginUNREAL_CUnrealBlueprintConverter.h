/*
 *  assetpluginUNREAL: Puts a Blueprint into the scene as a prefab with its component tree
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H ? */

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
 *  Converts the component tree of a Blueprint: a root node named after the Blueprint, a node per component with its relative transform,
 *  the meshes of static mesh components, lights, shape components as colliders, child actors as prefab instances, other components as
 *  extras, and a prefab that names the root. The logic of the graphs is reported, not converted. The scene uses the coordinate system
 *  of static content (CUnrealStaticMeshConverter::GetCoordinateSystem()).
 *
 *  The component tree is that of the whole chain of parent Blueprints: the parent that the ParentClass path names is read through the
 *  resolver (up to MaxParentDepth levels), its components come first, the records of the InheritableComponentHandler of each Blueprint
 *  replace the properties of the components of its parents that they name, and the components of a Blueprint attach to the parent
 *  component that their ParentComponentOrVariableName names (else to the root component of the parent). The defaults of the class
 *  default objects are merged parent first into the extras "defaults" of the root node. Components of a native parent class
 *  (Character: CapsuleComponent, Mesh) exist in the package only as sub objects of the class default object: they are not nodes, and the
 *  report names them.
 *
 *  Where the meshes come from is the business of an IMeshPlacer. The overload without one reads the geometry of every mesh into the
 *  scene (a mesh that is used by several components is read once and its nodes are copied). A conversion of a level that keeps meshes
 *  as references to files of their own passes a placer that puts such a reference node instead.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlueprintConverter
{
    public:

    /** The depth of the chain of parent Blueprints that is followed */
    static const UInt32 MaxParentDepth = 16;

    /** Puts the static mesh of a component into the scene below the node of the component */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP IMeshPlacer
    {
        public:

        virtual ~IMeshPlacer() {}

        /**
         *  @param meshObjectPath the object path of the StaticMesh, for example /Game/Props/SM_Base.SM_Base
         *  @param overrideMaterialPaths the OverrideMaterials of the component by slot: the object path of the material, empty for the slot default
         *  @param parentNode the node of the component; the mesh goes below it
         *  @return true when something was placed; the placer reports what it could not do
         */
        virtual bool PlaceStaticMesh( const CORE::CString& meshObjectPath                       ,
                                      const CORE::CString::StringVector& overrideMaterialPaths  ,
                                      UInt32 parentNode                                         ,
                                      ASSETCONVERTER::CAssetScene& scene                        ,
                                      ASSETCONVERTER::CConversionReport& report                 ) = 0;

        /**
         *  Called for an (hierarchical) instanced static mesh component. A placer that keeps the instances apart from the nodes (the
         *  conversion of a level makes one batch per placed actor) takes the component here and returns true: the converter then places no
         *  mesh at the node and does not report the instances as not carried. The default takes nothing.
         *  @param meshObjectPath the object path of the StaticMesh of the component, empty when it names none
         */
        virtual bool PlaceInstancedStaticMesh( const CORE::CString& componentName                       ,
                                               const CORE::CString& meshObjectPath                      ,
                                               const CORE::CString::StringVector& overrideMaterialPaths ,
                                               UInt32 node                                              ,
                                               ASSETCONVERTER::CAssetScene& scene                       ,
                                               ASSETCONVERTER::CConversionReport& report                )
        {
            return false;
        }

        /**
         *  Called for a spline mesh component. A placer that bakes the mesh along the spline of the component (a conversion of a level, which
         *  has the geometry of the mesh) puts the deformed mesh below the node and returns true; the default takes nothing and the converter keeps
         *  the properties of the component in the extras of the node and reports that the mesh is not deformed.
         *  @param componentProperties the tagged properties of the component with the overrides of the child Blueprints applied
         */
        virtual bool PlaceSplineMesh( const CORE::CString& meshObjectPath                       ,
                                      const CORE::CDataNode& componentProperties                ,
                                      const CORE::CString::StringVector& overrideMaterialPaths  ,
                                      UInt32 node                                               ,
                                      ASSETCONVERTER::CAssetScene& scene                        ,
                                      ASSETCONVERTER::CConversionReport& report                 )
        {
            return false;
        }

        /**
         *  Called once per component after its node is made and filled, in the order of the merged component list (parents first).
         *  @param ownerClass the generated class of the Blueprint that defines the component
         *  @param index the position in the merged list
         *  @param parentIndex the position of the parent component in the merged list, -1 for a component below the root of the Blueprint
         *  @param templateExport the export of the component template in the package of the Blueprint that defines it, -1 when there is none
         *  @param properties the tagged properties of the component with the overrides of the child Blueprints applied
         */
        virtual void ComponentConverted( const CORE::CString& componentName   ,
                                         const CORE::CString& className       ,
                                         const CORE::CString& ownerClass      ,
                                         UInt32 index                         ,
                                         Int32 parentIndex                    ,
                                         Int32 templateExport                 ,
                                         const CORE::CDataNode& properties    ,
                                         UInt32 node                          )
        {
        }
    };

    /** Converts with the meshes read into the scene (a mesh that several components use is read once) */
    static bool AddToScene( const CUnrealBlueprint& blueprint, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode );

    /** Converts with the meshes put by the placer, which is not owned */
    static bool AddToScene( const CUnrealBlueprint& blueprint, const CUnrealObjectPathResolver& resolver, IMeshPlacer& meshPlacer, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode );

    private:
    CUnrealBlueprintConverter( void );  /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H ? */
