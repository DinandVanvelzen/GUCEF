/*
 *  AssetConverterLib: writes the sockets of a scene that hang on no joint as a file of the intermediate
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

#ifndef ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#define ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  The origin socket step of a conversion, run by the pipeline after the animation exporter and the rig document
 *  exporter. The sockets of a scene that hang below a joint of a skeleton go into the socket set of that skeleton
 *  (CAssetAnimationExporter); the sockets with no joint above them (those of a static mesh, or of a node of a skinned
 *  asset that is no part of a skeleton) are written here as an ANIMATION::CSocketSet whose sockets name no bone: they hang
 *  below the origin of the model, with the world transform of their node (the transforms of the nodes above the node
 *  and the transform of the socket) as offset. The file is "<asset stem>.sockets.json" next to the asset; when the
 *  conversion of this asset wrote that file already (a skeleton without a key), the origin sockets are added to its set.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSocketExporter
{
    public:

    static const UInt32 Version = 1;

    /** Whether the scene has a socket with no joint above it */
    static bool AppliesTo( const CAssetScene& scene );

    /** The number of sockets of the scene with no joint above them */
    static UInt32 CountOriginSockets( const CAssetScene& scene );

    /** The file that Export() writes for the asset */
    static CORE::CString GetSocketsPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath );

    /**
     *  Writes the origin sockets of the scene; a socket whose node is not in the scene is reported and left out.
     *  @return the number of sockets written; 0 when there are none or the file cannot be written (an error of the asset then)
     */
    static UInt32 Export( const CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report );

    private:

    CAssetSocketExporter( void );
    ~CAssetSocketExporter();
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H ? */
