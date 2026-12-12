/*
 *  assetpluginUNREAL: Reads foliage types, grass types and procedural foliage spawners of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#include "AssetConverterLib_CAssetFoliageType.h"
#define ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#endif /* ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGRASSTYPE_H
#include "AssetConverterLib_CAssetGrassType.h"
#define ASSETCONVERTERLIB_CASSETGRASSTYPE_H
#endif /* ASSETCONVERTERLIB_CASSETGRASSTYPE_H ? */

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
 *  Reads the placement settings of Unreal into the intermediate placement rules. Values come out in Unreal units: lengths
 *  in centimetres, angles in degrees and densities per square centimetre (the engine states a density per 1000 x 1000
 *  units). What a package leaves out gets the default of the engine class.
 *
 *  The notes the readers give are texts for the conversion report. A note starting with "warning: " is a warning, one
 *  starting with "approximation: " is an approximation, every other note is information.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealFoliageTypeReader
{
    public:

    static const char* const WarningPrefix;
    static const char* const ApproximationPrefix;

    /**
     *  A foliage type export (an asset, or a sub object of a level) of the classes FoliageType_InstancedStaticMesh and
     *  FoliageType_Actor. The mesh and the override materials are resolved through the resolver when it is not NULL: the
     *  VFS path when they are in the pack, else the object path. extras "meshObjectPath" keeps the mesh as the package
     *  names it.
     */
    static bool ReadFoliageType( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver* resolver,
                                 ASSETCONVERTER::CAssetFoliageType& out, CORE::CString::StringVector& notes, CORE::CString& error );

    /** The same from properties that were read already (the level path reads them through a CUnrealExportPropertyCache) */
    static bool FromProperties( const CUnrealObjectProperties& properties, const CORE::CString& className, const CORE::CString& name,
                                const CUnrealObjectPathResolver* resolver, ASSETCONVERTER::CAssetFoliageType& out, CORE::CString::StringVector& notes );

    /** A LandscapeGrassType: one placement rule per grass variety, or one for the single mesh of a legacy asset */
    static bool ReadGrassType( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver* resolver,
                               ASSETCONVERTER::CAssetGrassType& out, CORE::CString::StringVector& notes, CORE::CString& error );

    /**
     *  A ProceduralFoliageSpawner as a data node: the attributes tileSize, numUniqueTiles, minimumQuadTreeSize and randomSeed,
     *  and the child array "types" of objects with the attributes path (the object path of the foliage type) and isAsset.
     */
    static bool ReadProceduralSpawner( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver* resolver,
                                       CORE::CDataNode& out, CORE::CString::StringVector& notes, CORE::CString& error );

    private:
    CUnrealFoliageTypeReader( void );       /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H ? */
