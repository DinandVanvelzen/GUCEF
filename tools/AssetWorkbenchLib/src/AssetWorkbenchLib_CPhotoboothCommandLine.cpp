/*
 *  AssetWorkbenchLib: a photo without a window: --photobooth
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#include "AssetWorkbenchLib_CPhotoboothFiles.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#include "AssetWorkbenchLib_CPhotoboothSceneSetup.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#include "AssetWorkbenchLib_CPhotoboothJob.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#include "AssetWorkbenchLib_CPhotoboothCommandLine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPhotoboothCommandLine::ModelMountPoint = "photobooth-model";
const Int32 CPhotoboothCommandLine::ExitWritten;
const Int32 CPhotoboothCommandLine::ExitInvalid;
const Int32 CPhotoboothCommandLine::ExitFailed;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothCommandLine::CPhotoboothCommandLine( void )
    : settingsFile()
    , model()
    , outputFolder()
    , resultFile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCommandLine::IsAsked( void ) const
{GUCEF_TRACE;

    return !settingsFile.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

Int32
CPhotoboothCommandLine::TakePhoto( CAssetMounter& mounter, CAssetCapture& capture, const CWorkbenchPreferences& preferences, const CPhotoboothLimits& limits, CPhotoboothResult& result, CWorkbenchCapturePass* pass ) const
{GUCEF_TRACE;

    result.Clear();
    CPhotoboothSettings settings;
    limits.ApplyTo( settings );
    if ( !CPhotoboothFiles::LoadSettings( settingsFile, settings, result.problem ) )
        return ExitInvalid;
    if ( !outputFolder.IsNULLOrEmpty() )
        settings.outputFolder = outputFolder;
    if ( !settings.outputFolder.IsNULLOrEmpty() )
        settings.outputFolder = CPhotoboothFiles::GetFullDiskPath( settings.outputFolder );
    CStageLightRig rig;
    if ( !CPhotoboothJob::CheckRequest( settings, limits.stitchBudgetMiB, result.problem ) ||
         !CPhotoboothSceneSetup::ResolveLightRig( settings, &preferences, rig, result.problem ) )
        return ExitInvalid;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString path = CAssetMounter::NormalizePath( model );
    CORE::CString relative;
    if ( !vfs.FileExists( path ) || mounter.GetResourceGroup( path, relative ).IsNULLOrEmpty() )
    {
        const CORE::CString file = CPhotoboothFiles::GetFullDiskPath( model );
        if ( !CORE::FileExists( file ) || !mounter.Mount( ModelMountPoint, CORE::StripFilename( file ) ) )
        {
            result.problem = "There is no model " + model + " in the mounts or on the disk";
            return ExitFailed;
        }
        path = ModelMountPoint + "/" + CORE::ExtractFilename( file );
    }

    // the photo is taken for the cook target of the settings; a capture for a target is never made by the backend of another
    CWorkbenchCapturePass* ownPass = GUCEF_NULL;
    if ( GUCEF_NULL == pass )
    {
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        if ( GUCEF_NULL == global )
        {
            result.problem = "The stage backends are not available";
            return ExitFailed;
        }
        ownPass = GUCEF_NEW CWorkbenchCapturePass( global->GetStageBackendRegistry(), &capture, capture.GetTileSize() );
        pass = ownPass;
    }
    bool taken = false;
    if ( pass->Open( settings.cookTarget, result.problem ) )
    {
        taken = pass->GetCapture()->TakePhoto( mounter, path, settings, rig, limits, result );
        pass->Close();
    }
    GUCEF_DELETE ownPass;
    return taken ? ExitWritten : ExitFailed;
}

/*-------------------------------------------------------------------------*/

Int32
CPhotoboothCommandLine::Run( CAssetMounter& mounter, CAssetCapture& capture, const CWorkbenchPreferences& preferences, const CPhotoboothLimits& limits, CPhotoboothResult& result, CWorkbenchCapturePass* pass ) const
{GUCEF_TRACE;

    Int32 code = TakePhoto( mounter, capture, preferences, limits, result, pass );
    if ( ExitWritten == code )
    {
        for ( size_t i=0; i<result.files.size(); ++i )
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: Wrote " << CORE::CombinePath( result.outputFolder, result.files[ i ].name ) << " (" << result.files[ i ].size << " bytes)" );
    }
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: No picture: " << result.problem );
    if ( !resultFile.IsNULLOrEmpty() )
    {
        CORE::CDataNode tree;
        result.Save( tree );
        CORE::CString problem;
        if ( !CPhotoboothFiles::SaveJson( resultFile, tree, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth: The result file cannot be written: " << problem );
            if ( ExitWritten == code )
                code = ExitFailed;
        }
    }
    return code;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
