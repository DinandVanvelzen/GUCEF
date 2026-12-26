/*
 *  AssetConverterLib: copies a file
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#include "AssetConverterLib_CPackBuildMediaInput.h"
#define ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildCopyStepExecutor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildCopyStepExecutor::CPackBuildCopyStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildCopyStepExecutor::~CPackBuildCopyStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCopyStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationCopy;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildCopyStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCopyStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildCopyStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    // the bytes stay as they are, so no plugin takes part
    versions.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCopyStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );
    const CORE::CString contentClass = CPackProject::ReadText( GetSettings( context ), "contentClass" );
    result.SetContentClass( contentClass.IsNULLOrEmpty() ? CORE::CString( "data" ) : contentClass );
    if ( !CPackBuildMediaInput::IsConverted( context ) )
        return CopyInput( context, CVfsPaths::NameOf( GetInputPath( context ) ), result );

    // one file of the intermediate, with the name of its place
    const CORE::CString name = CPackProject::ReadText( GetSettings( context ), "file" );
    CORE::CString path, problem;
    if ( name.IsNULLOrEmpty() )
        return CopyInput( context, CVfsPaths::NameOf( GetInputPath( context ) ), result );
    if ( !CPackBuildMediaInput::FindFile( context, name, path, problem ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, problem, result );
    const CORE::CString target = CVfsPaths::Join( context.GetOutputVfsFolder(), name );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( context.GetOutputVfsFolder() );
    if ( !vfs.CopyFileContent( path, target, true ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "\"" + path + "\" cannot be copied to \"" + target + "\"", result );
    SetResult( name, result );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
