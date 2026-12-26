/*
 *  AssetConverterLib: the post-processor that makes one model of parts of an asset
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

#ifndef ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H
#define ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H
#include "AssetConverterLib_CArrangeModelSettings.h"
#define ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H
#endif /* ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H ? */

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
 *  "ArrangeModel": makes one mesh of the parts of an asset that the settings name, at the origin, the direction and the size that they ask for
 *  (CArrangeModelSettings): a thing out of a file that holds many, or a scene of parts as one model. It is in every stack, behind the rig edits and before
 *  the reduction of the meshes, and active for an asset whose settings ask for it.
 *
 *  The result is a scene of one node with the name of the asset, with one submesh per material. It does not move: skins, animations, morph targets, colliders,
 *  lights and effects are left out, a skinned mesh is taken in the pose that it was made in. Of levels of detail the first is taken.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CArrangeModelPostProcessor : public CIAssetPostProcessor
{
    public:

    static const CORE::CString TypeName;    /**< "ArrangeModel" */
    static const CORE::CString ExtrasName;  /**< "arrangedModel": the member of the extras of the sidecar with "low" and "high", the corners of the model in metres, and its "scale" */

    CArrangeModelPostProcessor( void );

    virtual ~CArrangeModelPostProcessor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the model; false, with an error in the report and the scene as it was, when a name fits nothing or when nothing is left */
    static bool ArrangeScene( CAssetScene& scene, const CArrangeModelSettings& settings, CConversionReport& report );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H ? */
