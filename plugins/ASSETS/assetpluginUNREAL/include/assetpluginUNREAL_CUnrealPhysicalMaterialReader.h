/*
 *  assetpluginUNREAL: physical materials of Unreal as physical materials of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H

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
 *  Reads the PhysicalMaterial of a package into a ASSETCONVERTER::CAssetPhysicalMaterial, and finds or adds the materials that
 *  the collision of assets names.
 *
 *  The engine stores only the properties that differ from the defaults of the class, so a property that is absent has the
 *  value of the class: Friction 0.7, Restitution 0.3, Density 1.0 (g/cm3, kg/m3 in the result), both combine modes Average.
 *  StaticFriction 0 means that the static friction is the Friction. A combine mode counts only when its override flag
 *  (bOverrideFrictionCombineMode, bOverrideRestitutionCombineMode) is set: without the flag the engine uses the combine mode
 *  of the project, which is the default Average. The SurfaceType is the name of the engine enumerator without its prefix
 *  (SurfaceType1, ...), empty for SurfaceType_Default. Properties that the intermediate has no member for (RaiseMassToPower,
 *  DestructibleDamageThresholdScale) are reported as notes when they differ from the default.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealPhysicalMaterialReader
{
    public:

    /** The name of the physical material that the engine uses for a surface without one; it is engine content, not in a pack */
    static const char* const EngineDefaultName;

    CUnrealPhysicalMaterialReader( void );

    /** Reads the export of the class PhysicalMaterial */
    bool Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetPhysicalMaterial& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    /** The material with the values that the engine class defaults give, named like the engine default physical material */
    static ASSETCONVERTER::CAssetPhysicalMaterial MakeEngineDefault( void );

    /**
     *  The index in CAssetScene::physicalMaterials of the physical material the object path names: opened through the resolver and
     *  read, or found when the scene has the same material already. The engine default physical material is not in a pack: it
     *  becomes MakeEngineDefault(), declared in the scene and reported once. A material that is not in the pack or cannot be
     *  read is reported and gives -1 (the physics engine's default material applies). An empty path or "None" gives -1 silently.
     */
    static Int32 AddReferenced( const CORE::CString& objectPath                 ,
                                const CUnrealObjectPathResolver& resolver       ,
                                ASSETCONVERTER::CAssetScene& scene              ,
                                ASSETCONVERTER::CConversionReport& report       );

    private:

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H ? */
