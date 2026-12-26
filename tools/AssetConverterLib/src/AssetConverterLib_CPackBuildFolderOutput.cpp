/*
 *  AssetConverterLib: writes the staged content of an output as a folder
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#include "AssetConverterLib_CPackBuildOutputRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#include "AssetConverterLib_CPackBuildOutputResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#include "AssetConverterLib_CPackBuildConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#include "AssetConverterLib_CPackBuildMountDescription.h"
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#include "AssetConverterLib_CPackBuildStagedContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CPackBuildFolderOutput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
Describe( const CPackBuildOutputRequest& request, CPackBuildMountDescription& description )
{GUCEF_TRACE;

    description.SetArchiveType( VFS::CVFS::FileSystemArchiveTypeName );
    description.SetFileName( CORE::ExtractFilename( request.GetOutputVfsPath() ) );
}

/*-------------------------------------------------------------------------*/

static void
FillResult( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result )
{GUCEF_TRACE;

    result.GetFiles().push_back( request.GetOutputVfsPath() );
    result.SetPackId( request.GetConfiguration()->GetPackId() );
    result.SetEntryCount( (UInt32) request.GetContent()->GetFiles().size() );
    result.SetContentSize( request.GetContent()->GetTotalSize() );
    result.SetPackedSize( result.GetContentSize() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildFolderOutput::CPackBuildFolderOutput( void )
    : CIPackBuildOutput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildFolderOutput::~CPackBuildFolderOutput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildFolderOutput::GetName( void ) const
{GUCEF_TRACE;

    return "folder";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderOutput::CheckKeys( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    return true;    // a folder is neither signed nor encrypted
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderOutput::Write( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result )
{GUCEF_TRACE;

    result = CPackBuildOutputResult();
    result.SetKind( GetName() );
    if ( !CheckRequest( request, result.GetProblems() ) )
        return false;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString descriptionPath = GetMountDescriptionPath( request.GetOutputVfsPath() );
    const CORE::CString temporary = request.GetOutputVfsPath() + ".building";
    const CORE::CString failed = request.GetOutputVfsPath() + ".failed";
    if ( vfs.DirExists( request.GetOutputVfsPath() ) && !vfs.FileExists( descriptionPath ) )
    {
        CORE::CString::StringVector present;
        vfs.GetFileList( present, request.GetOutputVfsPath(), true, true, CORE::CString::EmptyStringSet, 1 );
        if ( !present.empty() )
        {
            AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The folder \"" + request.GetOutputVfsPath() + "\" holds files and no mount description beside it says that a build made it: it is not replaced", request.GetOutputVfsPath() );
            return false;
        }
    }
    if ( !Remove( temporary ) )
    {
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The folder \"" + temporary + "\" of an earlier build cannot be removed", temporary );
        return false;
    }

    const TPackBuildStagedFileVector& files = request.GetContent()->GetFiles();
    bool success = true;
    for ( size_t i=0; i<files.size() && success; ++i )
    {
        if ( GUCEF_NULL != request.GetObserver() )
        {
            if ( request.GetObserver()->IsCancelRequested() )
            {
                AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The output was cancelled", request.GetOutputVfsPath() );
                Remove( temporary );
                return false;
            }
            request.GetObserver()->OnProgress( (UInt32) i, (UInt32) files.size(), "write " + files[ i ].GetPackPath() );
        }
        success = vfs.CopyFile( files[ i ].GetVfsPath(), temporary + "/" + files[ i ].GetPackPath(), false );
        if ( !success )
            AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The entry \"" + files[ i ].GetPackPath() + "\" cannot be written", files[ i ].GetPackPath() );
    }

    CPackBuildMountDescription description;
    Describe( request, description );
    success = success && CompareMounted( description, temporary, request, result.GetProblems() );
    if ( success && !description.Store( descriptionPath + ".building" ) )
    {
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The mount description cannot be written", descriptionPath );
        success = false;
    }
    if ( success )
    {
        CORE::CString::StringVector from, to;
        CORE::CString reason;
        from.push_back( temporary );
        from.push_back( descriptionPath + ".building" );
        to.push_back( request.GetOutputVfsPath() );
        to.push_back( descriptionPath );
        success = Replace( from, to, CORE::CString::StringVector(), reason );
        if ( !success )
            AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The output cannot be put in its place: " + reason, request.GetOutputVfsPath() );
    }
    if ( !success )
    {
        Remove( descriptionPath + ".building" );
        if ( GUCEF_NULL != request.GetObserver() && request.GetObserver()->IsCancelRequested() )
            Remove( temporary );
        else
        if ( Remove( failed ) && vfs.DirExists( temporary ) )
            vfs.MoveFile( temporary, failed, true );
        return false;
    }
    FillResult( request, result );
    result.SetMountDescriptionVfsPath( descriptionPath );
    result.SetIsSuccess( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFolderOutput::Verify( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result )
{GUCEF_TRACE;

    result = CPackBuildOutputResult();
    result.SetKind( GetName() );
    if ( !CheckRequest( request, result.GetProblems() ) )
        return false;
    const CORE::CString descriptionPath = GetMountDescriptionPath( request.GetOutputVfsPath() );
    CPackBuildMountDescription description;
    if ( !description.Load( descriptionPath ) )
    {
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The mount description \"" + descriptionPath + "\" cannot be read", descriptionPath );
        return false;
    }
    if ( !CompareMounted( description, request.GetOutputVfsPath(), request, result.GetProblems() ) )
        return false;
    FillResult( request, result );
    result.SetMountDescriptionVfsPath( descriptionPath );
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
