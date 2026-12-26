/*
 *  AssetConverterLib: performs the steps of one operation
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H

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

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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
 *  Performs the steps of one operation. An executor reads files at VFS paths and writes files at VFS paths; it knows
 *  nothing of packs. Execute() may be called from several threads at a time.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackBuildStepExecutor
{
    public:

    CIPackBuildStepExecutor( void );

    virtual ~CIPackBuildStepExecutor();

    virtual CORE::CString GetOperation( void ) const = 0;

    /** Raised whenever the output for the same input changes; part of the key of a step */
    virtual UInt32 GetVersion( void ) const = 0;

    /** Whether a codec or a cooker that the step needs is missing; the reason names the plugin */
    virtual bool IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const = 0;

    /** An attribute per plugin that does the work: its name and version; part of the key */
    virtual void GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const = 0;

    /** Whether the steps run one at a time in the process; false by default */
    virtual bool RunsAlone( void ) const;

    virtual bool Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result ) = 0;

    protected:

    /** The VFS path of the only input: of 'inputPaths', or while a plan is made of the files of the step; empty when it is not known */
    static CORE::CString GetInputPath( const CPackBuildStepContext& context );

    /** The settings of the step; an empty object for a context without a step */
    static const CORE::CDataNode& GetSettings( const CPackBuildStepContext& context );

    static Float64 ReadReal( const CORE::CDataNode& settings, const CORE::CString& name, Float64 fallback );

    static bool IsCancelRequested( const CPackBuildStepContext& context );

    /** Adds the error for the item of the step; always false, so that Execute() can return it */
    static bool Fail( const CPackBuildStepContext& context, const CORE::CString& code, const CORE::CString& text, CPackBuildStepResult& result );

    static void Warn( const CPackBuildStepContext& context, const CORE::CString& code, const CORE::CString& text, CPackBuildStepResult& result );

    /** The name of the input with another extension */
    static CORE::CString MakeResultName( const CPackBuildStepContext& context, const CORE::CString& extension );

    /** Writes the main file of the result to the output folder; fails the result when that does not work */
    static bool StoreResult( const CPackBuildStepContext& context, const CORE::CString& name, const CORE::CDynamicBuffer& file, CPackBuildStepResult& result );

    /** Makes the bytes of the input the main file of the result */
    static bool CopyInput( const CPackBuildStepContext& context, const CORE::CString& name, CPackBuildStepResult& result );

    /** Makes a file that is in the output folder already the main file of the result */
    static void SetResult( const CORE::CString& name, CPackBuildStepResult& result );

    private:

    CIPackBuildStepExecutor( const CIPackBuildStepExecutor& src );              /**< not implemented */
    CIPackBuildStepExecutor& operator=( const CIPackBuildStepExecutor& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIPackBuildStepExecutor, MT::CMutex > TIPackBuildStepExecutorPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */
