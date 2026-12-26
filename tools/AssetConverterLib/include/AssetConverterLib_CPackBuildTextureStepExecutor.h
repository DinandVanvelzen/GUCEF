/*
 *  AssetConverterLib: compresses a picture for the GPU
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDTEXTURESTEPEXECUTOR_H
#define ASSETCONVERTERLIB_CPACKBUILDTEXTURESTEPEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#include "AssetConverterLib_CIPackBuildStepExecutor.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */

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

class CPackBuildStepContext;
class CPackBuildStepResult;

/*-------------------------------------------------------------------------*/

/**
 *  Makes a texture of a block format with its mipmaps. Settings: "format" ("<container>:<encoding>", or "auto", "dds" or "ktx"
 *  with "bitsPerPixel" and "textureFamilies"), "maxSize", "mipmaps", "quality", "usage", "colourSpace", "wrap",
 *  "alphaIsOpacity" and "normalInAlpha". With "folder" the input is a folder, whose textures are made again with the settings of CPackBuildFolderTextures and
 *  whose other files are taken over; "main" is the path of the input in it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildTextureStepExecutor : public CIPackBuildStepExecutor
{
    public:

    CPackBuildTextureStepExecutor( void );

    virtual ~CPackBuildTextureStepExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetOperation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    static bool IsOfFolder( const CPackBuildStepContext& context );

    bool ExecuteFolder( const CPackBuildStepContext& context, CPackBuildStepResult& result );

    CPackBuildTextureStepExecutor( const CPackBuildTextureStepExecutor& src );              /**< not implemented */
    CPackBuildTextureStepExecutor& operator=( const CPackBuildTextureStepExecutor& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDTEXTURESTEPEXECUTOR_H ? */
