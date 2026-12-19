/*
 *  AssetConverterLib: the output folder and resource path of one cook target of a pack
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

#ifndef ASSETCONVERTERLIB_CASSETPACKTARGETOUTPUT_H
#define ASSETCONVERTERLIB_CASSETPACKTARGETOUTPUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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
 *  The output of one cook target of a pack manifest ("targetOutputs" of CAssetPackManifest): the folder the cooked files
 *  of the target are written to and the path of that folder below the root of the resource group that loads them. The
 *  cooked files of the target are written into the folder itself, without a folder of the target below it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetPackTargetOutput
{
    public:

    CORE::CString target;                   /**< the name of the cook target ("ogre", "ogrenext") */
    CORE::CString output;                   /**< the output folder of the target, a path of the manifest (relative to the manifest folder unless it starts with '/') */
    CORE::CString outputResourcePath;       /**< the path of the output folder below the root of the resource group that loads the cooked files of the target; empty: the output folder is the root */

    CAssetPackTargetOutput( void );

    CAssetPackTargetOutput( const CORE::CString& targetName, const CORE::CString& outputFolder, const CORE::CString& resourcePath );

    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
};

typedef GUCEF::vector< CAssetPackTargetOutput > TAssetPackTargetOutputVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETPACKTARGETOUTPUT_H ? */
