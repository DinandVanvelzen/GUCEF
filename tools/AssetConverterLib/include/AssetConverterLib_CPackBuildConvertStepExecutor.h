/*
 *  AssetConverterLib: makes the intermediate of an original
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#define ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H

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

class CPackBuildSource;
class CPackBuildStepContext;
class CPackBuildStepResult;

/*-------------------------------------------------------------------------*/

/** Makes the intermediate of an original: through the owner of the source when it can, else with CAssetPipeline in the output folder. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildConvertStepExecutor : public CIPackBuildStepExecutor
{
    public:

    CPackBuildConvertStepExecutor( void );

    virtual ~CPackBuildConvertStepExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetOperation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The files of the intermediate of an asset, and of the assets it uses that are converted in the same folder, from the
     *  records of the converter. The details of the result get "sourceFolder", "assets" (per asset its "path" and "files")
     *  and "dependencies" (the VFS paths of the files outside of the intermediate that it was made from or names, with their
     *  digests). 'missing' gets the assets it uses that have no intermediate there. False with the reason when there is none
     */
    static bool Describe( const CORE::CString& intermediateVfsFolder, const CORE::CString& sourceVfsFolder, const CORE::CString& assetPath,
                          CPackBuildStepResult& result, CORE::CString::StringVector& missing, CORE::CString& reason );

    /** Whether an importer that is loaded reads the file */
    static bool HasImporter( const CORE::CString& path );

    /** The folder of the source pack: that of the original without the path of the asset; empty when there is no original */
    static CORE::CString GetSourceFolder( const CPackBuildSource& source );

    private:

    /** A warning per outside program that the importer needs and does not find; 'exception' ends its text */
    static void WarnOfMissingTools( const CPackBuildStepContext& context, const CORE::CString& exception, CPackBuildStepResult& result );

    CPackBuildConvertStepExecutor( const CPackBuildConvertStepExecutor& src );              /**< not implemented */
    CPackBuildConvertStepExecutor& operator=( const CPackBuildConvertStepExecutor& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H ? */
