/*
 *  AssetConverterLib: the picture or the sound in the converted source of a pack build step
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#define ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H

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

class CAssetTexture;
class CPackBuildStepContext;

/*-------------------------------------------------------------------------*/

/**
 *  The input of a step that makes a picture, a texture or a sound. A source that no codec reads, such as the package of an engine, is converted first:
 *  the input is then the intermediate, and the picture or the sound is the one that its sidecar names.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildMediaInput
{
    public:

    /** Whether the first input of the step is an intermediate */
    static bool IsConverted( const CPackBuildStepContext& context );

    /** The picture of the intermediate with what the converter knows of it. False with the reason when it does not have exactly one */
    static bool FindPicture( const CPackBuildStepContext& context, CAssetTexture& texture, CORE::CString& path, CORE::CString& problem );

    /** Whether the numbers of a picture are no colours: as the settings of the step say, else as the converter found */
    static bool IsLinear( const CORE::CDataNode& settings, const CAssetTexture& texture );

    /**
     *  The file of the intermediate for a place in a pack: the one with its name, else the only one with its ending (of a ".json" file the
     *  part before it belongs to the ending). A ".rigmap.json" is that of the converter's own mapping when the converter accepted it. False with the reason when
     *  there is none or the name does not say which
     */
    static bool FindFile( const CPackBuildStepContext& context, const CORE::CString& placeName, CORE::CString& path, CORE::CString& problem );

    /** The sound file of the intermediate. False with the reason when it does not have exactly one */
    static bool FindSound( const CPackBuildStepContext& context, CORE::CString& path, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H ? */
