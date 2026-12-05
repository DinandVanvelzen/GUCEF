/*
 *  AssetWorkbenchLib: the settings and result files of the photobooth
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#include "AssetWorkbenchLib_CPhotoboothFiles.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

MT::CTAtomic< UInt32 > g_mountCounter;

bool
IsAbsoluteDiskPath( const CORE::CString& path )
{
    const char* text = path.C_String();
    return '/' == text[ 0 ] || ( '\0' != text[ 0 ] && ':' == text[ 1 ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothFiles::GetFullDiskPath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString full = CORE::ResolveVars( path );
    if ( !IsAbsoluteDiskPath( full ) )
        full = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), full );
    return CAssetMounter::NormalizeDiskPath( full );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothFiles::LoadSettings( const CORE::CString& path, CPhotoboothSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString vfsPath, mountName;
    if ( !CWorkbenchImageReader::ResolveVfsPath( path, vfsPath ) )
    {
        const CORE::CString file = GetFullDiskPath( path );
        if ( !CORE::FileExists( file ) )
        {
            problem = "There is no settings file " + path;
            return false;
        }
        if ( !CWorkbenchImageReader::ResolveVfsPath( file, vfsPath ) )
        {
            const CORE::CString number = CORE::UInt32ToString( g_mountCounter.FetchAdd( 1 ) + 1 );
            mountName = "AssetWorkbench/PhotoSettings/" + number;
            const CORE::CString mountPoint = "assetworkbench-photo-settings/" + number;
            if ( !vfs.AddRoot( CORE::StripFilename( file ), mountName, false, false, mountPoint ) )
            {
                problem = "The folder of the settings file cannot be mounted: " + vfs.GetLastMountFailureReason();
                return false;
            }
            vfsPath = mountPoint + "/" + CORE::ExtractFilename( file );
        }
    }
    CORE::CDataNode tree;
    const bool read = vfs.LoadFile( tree, vfsPath, "json" );
    if ( !mountName.IsNULLOrEmpty() )
        vfs.UnmountArchiveByName( mountName );
    if ( !read )
    {
        problem = "The file " + path + " is not readable JSON";
        return false;
    }
    if ( !settings.Load( tree, problem ) )
    {
        problem = "The settings of " + path + " are refused: " + problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothFiles::SaveSettings( const CORE::CString& path, const CPhotoboothSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    tree.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !settings.SaveConfig( tree ) )
    {
        problem = "The settings cannot be written";
        return false;
    }
    return SaveJson( path, tree, problem );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothFiles::SaveJson( const CORE::CString& path, const CORE::CDataNode& tree, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CORE::CDynamicBuffer json;
    if ( !CPhotoOutputWriter::EncodeJson( tree, json ) )
    {
        problem = "There is no codec that writes JSON";
        return false;
    }
    const CORE::CString file = GetFullDiskPath( path );
    CPhotoOutputWriter folder;
    if ( !folder.Open( CORE::StripFilename( file ), problem ) )
        return false;
    const CORE::CString target = folder.GetVfsFolder() + "/" + CORE::ExtractFilename( file );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( target, json, true ) )
    {
        problem = "The file " + file + " cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
