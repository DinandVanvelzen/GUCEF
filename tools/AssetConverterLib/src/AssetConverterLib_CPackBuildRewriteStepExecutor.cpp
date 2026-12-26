/*
 *  AssetConverterLib: writes an index file with the paths of a variant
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

#include "AssetConverterLib_CPackBuildRewriteStepExecutor.h"

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#include "AssetConverterLib_CPackBuildReferenceRewriter.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#include "AssetConverterLib_CPackBuildReferenceCodecRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H ? */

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

namespace {

const char* const VectorItemType = "vector";

/*-------------------------------------------------------------------------*/

const CPackProjectIndex*
FindIndexOfItem( const CPackProject& project, const CORE::CString& itemId )
{GUCEF_TRACE;

    for ( size_t i=0; i<project.GetIndexes().size(); ++i )
        if ( project.GetIndexes()[ i ].GetItemId() == itemId )
            return &project.GetIndexes()[ i ];
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------*/

CPackBuildRewriteStepExecutor::CPackBuildRewriteStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildRewriteStepExecutor::~CPackBuildRewriteStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildRewriteStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationRewrite;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildRewriteStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRewriteStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( GUCEF_NULL == context.GetProject() || GUCEF_NULL == context.GetStep() )
        return false;
    const CPackProjectIndex* index = FindIndexOfItem( *context.GetProject(), context.GetStep()->GetItemId() );
    if ( GUCEF_NULL != index && CAssetConverterGlobal::Instance()->GetPackBuildReferenceCodecRegistry().Find( index->GetCodec() ).IsNULL() )
    {
        reason = "There is no codec \"" + index->GetCodec() + "\" for references; a plugin has to register it";
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildRewriteStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    // the codecs of the library change with GetVersion()
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRewriteStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result.SetIsSuccess( false );
    if ( GUCEF_NULL == context.GetProject() || GUCEF_NULL == context.GetStep() || GUCEF_NULL == context.GetPathMap() || context.GetInputPaths().empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRewriteStepExecutor:Execute: The project, the step, the path map or the input is missing" );
        return false;
    }

    const CPackProjectItem* item = GUCEF_NULL != context.GetItem() ? context.GetItem() : context.GetProject()->FindItem( context.GetStep()->GetItemId() );
    const CPackProjectIndex* index = GUCEF_NULL != item ? FindIndexOfItem( *context.GetProject(), item->GetId() ) : GUCEF_NULL;
    if ( GUCEF_NULL == item || ( GUCEF_NULL == index && item->GetType() != VectorItemType ) )
    {
        result.GetProblems().push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed,
                                                              "The item is no index file and no drawing", context.GetStep()->GetItemId() ) );
        return false;
    }

    const CORE::CString& inputPath = context.GetInputPaths().front();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer source;
    if ( !vfs.LoadFile( source, inputPath, "rb" ) )
    {
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed,
                                                                 "The file cannot be read", item->GetId() );
        problem.SetPath( inputPath );
        result.GetProblems().push_back( problem );
        return false;
    }

    CPackBuildReferenceRewriter rewriter;
    CORE::CDynamicBuffer rewritten;
    const bool ok = GUCEF_NULL != index ? rewriter.Rewrite( *context.GetProject(), *index, source, *context.GetPathMap(), rewritten, result.GetProblems() )
                                        : rewriter.RewriteDrawing( CPackBuildReferenceIndex::MakeItemSourcePath( *item ), source, *context.GetPathMap(), rewritten, result.GetProblems() );
    if ( !ok )
        return false;

    const char* path = inputPath.C_String();
    size_t start = inputPath.ByteSize() > 0 ? inputPath.ByteSize() - 1 : 0;
    while ( start > 0 && '/' != path[ start-1 ] && '\\' != path[ start-1 ] )
        --start;
    const CORE::CString fileName( path + start );

    if ( !vfs.StoreAsFile( context.GetOutputVfsFolder() + "/" + fileName, rewritten, 0, true ) )
    {
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed,
                                                                 "The corrected copy cannot be written", item->GetId() );
        problem.SetPath( context.GetOutputVfsFolder() + "/" + fileName );
        result.GetProblems().push_back( problem );
        return false;
    }

    result.GetFiles().clear();
    result.GetFiles().push_back( fileName );
    result.SetMainFile( fileName );
    result.SetContentClass( "data" );
    result.SetIsSuccess( true );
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
