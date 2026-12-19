/*
 *  AssetWorkbenchLib: the files of a photo of the photobooth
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

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CPhotoboothAnimation;
class CPhotoboothControl;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes the files of a shot into the output folder: the picture as PNG, the mask, the mip levels (a PNG per level with their
 *  JSON index, gupimg, DDS and KTX2) and the sidecar JSON that records the shot. The names are those of CPhotoFileNamer; every
 *  file is stored atomically through the VFS and never replaces one that is there. The first file of a shot takes its number:
 *  when the name was taken meanwhile the next number is tried. The sidecar is written last. When a file cannot be made or
 *  stored the files of the shot that were written are removed again, so a shot is there completely or not at all.
 *
 *  Open() comes before anything is rendered, so that a folder that cannot be written is known at once. The folder is a path of
 *  the disk, as the user picks it: it is used through the mount of the VFS that holds it, or through a mount of its own that
 *  lasts as long as the writer does. One writer is used by one thread at a time.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoOutputWriter
{
    public:

    static const CORE::CString DefaultFolderName;       /**< "AssetWorkbench Photobooth", in the folder of pictures of the user */
    static const UInt32 MaxNameAttempts = 100;

    CPhotoOutputWriter( void );

    ~CPhotoOutputWriter();

    /** The folder used when the settings name none; false when the system has no folder of pictures */
    static bool GetDefaultFolder( CORE::CString& nativeFolder );

    /**
     *  Makes the output folder (an empty path: the default folder) ready: found in or mounted in the VFS, made when it is missing
     *  and tried for writing. False with the reason
     */
    bool Open( const CORE::CString& nativeFolder, CORE::CString& problem );

    /** The mount that Open() made goes */
    void Close( void );

    bool IsOpen( void ) const;

    const CORE::CString& GetVfsFolder( void ) const;

    const CORE::CString& GetNativeFolder( void ) const;

    /**
     *  Writes the files that the settings ask for of the photo in 'result' (a successful capture of these settings) of the model
     *  with this path. The sidecar records the settings as they are given, with the light rig of the result. 'result' receives
     *  the folder, the base name and the files; on failure success is false and 'problem' says why
     *
     *  With a control the first file is only written when the photo was not cancelled (TryBeginWriting()), and every file that
     *  is written is counted
     */
    bool Write( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result, CPhotoboothControl* control = GUCEF_NULL );

    /**
     *  The same for an animated photo: the files of 'animation' (CPhotoAnimationWriter), which has all its pictures. The picture
     *  of the result is its first frame
     */
    bool Write( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothAnimation& animation, CPhotoboothResult& result, CPhotoboothControl* control = GUCEF_NULL );

    /**
     *  Stores a file of the shot that is being written: the first one under "<prefix><number><suffix>", which gives the result its
     *  base name, every other one under that name with the suffix. For what writes the files within Write()
     */
    bool StoreShotFile( const CORE::CString& prefix, const CORE::CString& suffix, const CORE::CDynamicBuffer& data, CPhotoboothResult& result );

    /** What every sidecar starts with: what was photographed, with which settings and in which light */
    static void MakeSidecarHead( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothResult& result, CORE::CDataNode& sidecar );

    /** A tree as JSON text, as the sidecar is written; false without a codec for it */
    static bool EncodeJson( const CORE::CDataNode& tree, CORE::CDynamicBuffer& json );

    private:

    CPhotoOutputWriter( const CPhotoOutputWriter& src );
    CPhotoOutputWriter& operator=( const CPhotoOutputWriter& src );

    CORE::CString GetFilePath( const CORE::CString& fileName ) const;

    bool TryWriteable( CORE::CString& problem ) const;

    /** Stores the first file of a shot under "<prefix><number><suffix>", with the next number while the name is taken */
    bool StoreFirst( const CORE::CString& prefix, const CORE::CString& suffix, const CORE::CDynamicBuffer& data, CPhotoboothResult& result );

    bool Store( const CORE::CString& fileName, const CORE::CDynamicBuffer& data, CPhotoboothResult& result );

    bool WriteShot( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result );

    /** Write() of a still (without an animation) or of an animated photo */
    bool WriteFiles( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothAnimation* animation, CPhotoboothResult& result, CPhotoboothControl* control );

    static bool MakeLevels( const CPhotoboothSettings& settings, const CPhotoboothResult& result, IMAGE::CImage::TMipMapList& levels, CORE::CString& problem );

    static void MakeSidecar( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothResult& result, CORE::CDataNode& sidecar );

    private:

    CORE::CString m_vfsFolder;
    CORE::CString m_nativeFolder;
    CORE::CString m_mountName;      /**< the archive name of the mount Open() made, empty when the folder was mounted already */
    CPhotoboothControl* m_control;  /**< of the Write() that runs, NULL for none */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */
