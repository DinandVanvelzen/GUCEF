/*
 *  AssetConverterLib: writes the staged content of an output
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#include "AssetConverterLib_CPackBuildOutputRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#include "AssetConverterLib_CPackBuildOutputResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#include "AssetConverterLib_CPackBuildMountDescription.h"
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#include "AssetConverterLib_CPackBuildStagedContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H ? */

#include "AssetConverterLib_CIPackBuildOutput.h"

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

/** numbers the mounts of the process, so that two that are checked at once do not meet */
static MT::CTAtomic< UInt32 > g_mountNumber( 0 );

/*-------------------------------------------------------------------------*/

static CORE::CString
ToPlainPath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    UInt32 leading = 0;
    while ( leading < result.Length() && '/' == result[ leading ] )
        ++leading;
    result = result.CutChars( leading, true );
    while ( result.Length() > 0 && '/' == result[ result.Length()-1 ] )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

/** the path of a file as it is in the folder */
static CORE::CString
CutFolder( const CORE::CString& path, const CORE::CString& folder )
{GUCEF_TRACE;

    return ToPlainPath( ToPlainPath( path ).CutChars( ToPlainPath( folder ).Length() + 1, true ) );
}

/*-------------------------------------------------------------------------*/

static bool
Exists( VFS::CVFS& vfs, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    return vfs.FileExists( vfsPath ) || vfs.DirExists( vfsPath );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIPackBuildOutput::CIPackBuildOutput( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPackBuildOutput::~CIPackBuildOutput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackBuildOutput::GetMountDescriptionPath( const CORE::CString& outputVfsPath )
{GUCEF_TRACE;

    return outputVfsPath + "." + CPackBuildMountDescription::FileExtension;
}

/*-------------------------------------------------------------------------*/

void
CIPackBuildOutput::AddError( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& path )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text );
    problem.SetPath( path );
    problems.push_back( problem );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildOutput: " << text );
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildOutput::CheckRequest( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( GUCEF_NULL == request.GetContent() || GUCEF_NULL == request.GetConfiguration() || request.GetOutputVfsPath().IsNULLOrEmpty() )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "An output needs staged content, a configuration and a path" );
        return false;
    }
    if ( request.GetContent()->GetFiles().empty() )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "The output \"" + request.GetOutputVfsPath() + "\" has no content" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildOutput::Mount( const CPackBuildMountDescription& description, const CORE::CString& vfsPath, CORE::CString& mountPath, CORE::CString& reason )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    mountPath = "gucef-pack-output-" + CORE::UInt32ToString( ++g_mountNumber );
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( mountPath );
    settings.SetArchivePath( vfsPath );
    settings.SetMountPath( mountPath );
    settings.SetWriteableRequested( false );
    settings.SetAutoMountSubArchives( false );
    description.ApplyTo( settings );
    if ( vfs.DirExists( vfsPath ) )
    {
        // a folder has no file name for the VFS to look up: its place follows from that of a file in it
        CORE::CString::StringVector files;
        CORE::CString actualPath;
        vfs.GetFileList( files, vfsPath, true, true, CORE::CString::EmptyStringSet, 1 );
        if ( files.empty() || !vfs.GetActualFilePath( files[ 0 ], actualPath ) )
        {
            reason = "The folder \"" + vfsPath + "\" is not one of the disk or has no files";
            return false;
        }
        const CORE::CString inFolder = CutFolder( files[ 0 ], vfsPath );
        settings.SetActualArchivePath( actualPath.CutChars( inFolder.Length() + 1, false ) );
    }
    if ( vfs.MountArchive( settings ) )
        return true;
    reason = vfs.GetLastMountFailureDetail();
    if ( reason.IsNULLOrEmpty() )
        reason = vfs.GetLastMountFailureReason();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CIPackBuildOutput::Unmount( const CORE::CString& mountPath )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( mountPath );
}

/*-------------------------------------------------------------------------*/

void
CIPackBuildOutput::GetMountedFiles( const CORE::CString& mountPath, CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( paths, mountPath, true, true, CORE::CString::EmptyStringSet );
    for ( size_t i=0; i<paths.size(); ++i )
        paths[ i ] = CutFolder( paths[ i ], mountPath );
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildOutput::CompareMounted( const CPackBuildMountDescription& description, const CORE::CString& vfsPath, const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    CORE::CString mountPath;
    CORE::CString reason;
    if ( !Mount( description, vfsPath, mountPath, reason ) )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "The output cannot be mounted with its mount description: " + reason, vfsPath );
        return false;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const TPackBuildStagedFileVector& files = request.GetContent()->GetFiles();
    bool success = true;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( GUCEF_NULL != request.GetObserver() )
        {
            if ( request.GetObserver()->IsCancelRequested() )
            {
                AddError( problems, CPackProjectProblem::CodeOutput, "The check of the output was cancelled", vfsPath );
                success = false;
                break;
            }
            request.GetObserver()->OnProgress( (UInt32) i, (UInt32) files.size(), "verify " + files[ i ].GetPackPath() );
        }
        const CORE::CString mounted = mountPath + "/" + files[ i ].GetPackPath();
        if ( !vfs.FileExists( mounted ) || vfs.GetFileSize( mounted ) != files[ i ].GetSize() || CContentHash::HashFile( mounted ) != files[ i ].GetSha256() )
        {
            AddError( problems, CPackProjectProblem::CodeOutput, "The entry \"" + files[ i ].GetPackPath() + "\" does not read back as it was staged", files[ i ].GetPackPath() );
            success = false;
        }
        else
        if ( GUCEF_NULL != request.GetReadBack() && request.GetReadBack()->end() != request.GetReadBack()->find( files[ i ].GetPackPath() ) )
            vfs.LoadFile( (*request.GetReadBack())[ files[ i ].GetPackPath() ], mounted, "rb" );
    }
    if ( success )
    {
        CORE::CString::StringVector mountedFiles;
        GetMountedFiles( mountPath, mountedFiles );
        for ( size_t i=0; i<mountedFiles.size(); ++i )
        {
            if ( GUCEF_NULL != request.GetContent()->Find( mountedFiles[ i ] ) )
                continue;
            AddError( problems, CPackProjectProblem::CodeOutput, "The output has the entry \"" + mountedFiles[ i ] + "\", which was not staged", mountedFiles[ i ] );
            success = false;
        }
    }
    Unmount( mountPath );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildOutput::Remove( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( vfsPath ) )
        return vfs.DeleteFile( vfsPath, true );
    return !vfs.DirExists( vfsPath ) || vfs.DeleteDir( vfsPath, true );
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildOutput::Replace( const CORE::CString::StringVector& from, const CORE::CString::StringVector& to, const CORE::CString::StringVector& surplus, CORE::CString& reason )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    static const char* const previousEnding = ".previous";
    CORE::CString::StringVector setAside;
    size_t moved = 0;
    bool success = true;
    for ( size_t i=0; i<to.size() && success; ++i )
    {
        if ( !Exists( vfs, to[ i ] ) )
            continue;
        success = Remove( to[ i ] + previousEnding ) && vfs.MoveFile( to[ i ], to[ i ] + previousEnding, true );
        if ( success )
            setAside.push_back( to[ i ] );
        else
            reason = "\"" + to[ i ] + "\" cannot be set aside";
    }
    while ( success && moved < from.size() )
    {
        success = vfs.MoveFile( from[ moved ], to[ moved ], true );
        if ( success )
            ++moved;
        else
            reason = "\"" + from[ moved ] + "\" cannot be moved to \"" + to[ moved ] + "\"";
    }
    if ( !success )
    {
        while ( moved > 0 )
        {
            --moved;
            vfs.MoveFile( to[ moved ], from[ moved ], true );
        }
        for ( size_t i=0; i<setAside.size(); ++i )
            if ( !vfs.MoveFile( setAside[ i ] + previousEnding, setAside[ i ], true ) )
                reason += "; the previous output is at \"" + setAside[ i ] + previousEnding + "\"";
        return false;
    }
    for ( size_t i=0; i<setAside.size(); ++i )
        if ( !Remove( setAside[ i ] + previousEnding ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildOutput: The previous output stays at \"" << setAside[ i ] << previousEnding << "\"" );
    for ( size_t i=0; i<surplus.size(); ++i )
        Remove( surplus[ i ] );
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
