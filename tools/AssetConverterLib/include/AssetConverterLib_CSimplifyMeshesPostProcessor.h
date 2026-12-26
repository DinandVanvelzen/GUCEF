/*
 *  AssetConverterLib: the post-processor that reduces the meshes of an asset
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

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  "SimplifyMeshes": reduces the meshes of an asset to fewer triangles (CMeshSimplifier). It is in every stack, behind the rig edits, and active
 *  for an asset whose settings ask for a reduction (CMeshSimplifySettings::HasTarget()): in the rules, a preset or an override of the pack, or with
 *  --simplify on the command line. The source is only read: what is smaller is the intermediate, and what is cooked from it.
 *
 *  The render mesh of a cloth stays as it is, since the cloth has its vertices by number.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSimplifyMeshesPostProcessor : public CIAssetPostProcessor
{
    public:

    static const CORE::CString TypeName;    /**< "SimplifyMeshes" */
    static const CORE::CString ExtrasName;  /**< "reducedMeshes": the member of the extras of the sidecar with a line per mesh that was reduced */

    CSimplifyMeshesPostProcessor( void );

    virtual ~CSimplifyMeshesPostProcessor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reduces the meshes of the scene; the number of meshes that have fewer triangles */
    static UInt32 SimplifyScene( CAssetScene& scene, const CMeshSimplifySettings& settings, CConversionReport& report );

    /**
     *  Puts an option of a command line into the settings: "simplify" with a number of triangles (2 or more), a part (0.25) or a percentage (25%),
     *  "simplify-error" with a deviation, "simplify-set" with <name>=<value>. False, with the problem, for a value that is not allowed
     */
    static bool ReadOption( const CORE::CString& option, const CORE::CString& value, CORE::CDataNode& settings, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */
