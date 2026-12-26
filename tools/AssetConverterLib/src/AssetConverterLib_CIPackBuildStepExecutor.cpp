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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CIPackBuildStepExecutor.h"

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

CIPackBuildStepExecutor::CIPackBuildStepExecutor( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPackBuildStepExecutor::~CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildStepExecutor::RunsAlone( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackBuildStepExecutor::GetInputPath( const CPackBuildStepContext& context )
{GUCEF_TRACE;

    if ( !context.GetInputPaths().empty() )
        return context.GetInputPaths().front();
    if ( GUCEF_NULL != context.GetStep() && !context.GetStep()->GetInputFiles().empty() )
        return context.GetStep()->GetInputFiles().front();
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CIPackBuildStepExecutor::GetSettings( const CPackBuildStepContext& context )
{GUCEF_TRACE;

    static const CORE::CDataNode noSettings;
    return GUCEF_NULL != context.GetStep() ? context.GetStep()->GetSettings() : noSettings;
}

/*-------------------------------------------------------------------------*/

Float64
CIPackBuildStepExecutor::ReadReal( const CORE::CDataNode& settings, const CORE::CString& name, Float64 fallback )
{GUCEF_TRACE;

    const CORE::CVariant& value = settings.GetAttributeValueOrChildValueByName( name );
    return value.IsInitialized() && !value.IsNULL() ? value.AsFloat64( fallback ) : fallback;
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildStepExecutor::IsCancelRequested( const CPackBuildStepContext& context )
{GUCEF_TRACE;

    return GUCEF_NULL != context.GetObserver() && context.GetObserver()->IsCancelRequested();
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildStepExecutor::Fail( const CPackBuildStepContext& context, const CORE::CString& code, const CORE::CString& text, CPackBuildStepResult& result )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text, GUCEF_NULL != context.GetStep() ? context.GetStep()->GetItemId() : CORE::CString::Empty );
    problem.SetPath( GetInputPath( context ) );
    result.GetProblems().push_back( problem );
    result.SetIsSuccess( false );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CIPackBuildStepExecutor::Warn( const CPackBuildStepContext& context, const CORE::CString& code, const CORE::CString& text, CPackBuildStepResult& result )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, code, text, GUCEF_NULL != context.GetStep() ? context.GetStep()->GetItemId() : CORE::CString::Empty );
    problem.SetPath( GetInputPath( context ) );
    result.GetProblems().push_back( problem );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackBuildStepExecutor::MakeResultName( const CPackBuildStepContext& context, const CORE::CString& extension )
{GUCEF_TRACE;

    const CORE::CString name = CVfsPaths::WithoutExtension( CVfsPaths::NameOf( GetInputPath( context ) ) );
    return ( name.IsNULLOrEmpty() ? CORE::CString( "result" ) : name ) + "." + extension;
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildStepExecutor::StoreResult( const CPackBuildStepContext& context, const CORE::CString& name, const CORE::CDynamicBuffer& file, CPackBuildStepResult& result )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( context.GetOutputVfsFolder() );
    const CORE::CString path = CVfsPaths::Join( context.GetOutputVfsFolder(), name );
    if ( !vfs.StoreAsFile( path, file, 0, true ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The result cannot be written to \"" + path + "\"", result );
    SetResult( name, result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildStepExecutor::CopyInput( const CPackBuildStepContext& context, const CORE::CString& name, CPackBuildStepResult& result )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString source = GetInputPath( context );
    if ( source.IsNULLOrEmpty() || !vfs.FileExists( source ) )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The input cannot be read", result );
    vfs.CreateDir( context.GetOutputVfsFolder() );
    const CORE::CString path = CVfsPaths::Join( context.GetOutputVfsFolder(), name );
    if ( !vfs.CopyFileContent( source, path, true ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The input cannot be copied to \"" + path + "\"", result );
    SetResult( name, result );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIPackBuildStepExecutor::SetResult( const CORE::CString& name, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result.SetMainFile( name );
    result.GetFiles().clear();
    result.GetFiles().push_back( name );
    result.SetIsSuccess( true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
