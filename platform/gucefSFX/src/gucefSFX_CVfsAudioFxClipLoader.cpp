/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefSFX_CVfsAudioFxClipLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CVfsAudioFxClipLoader                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CVfsAudioFxClipLoader::LoadClip( const CORE::CString& path, AUDIO::TAudioClipPtr& clip )
{GUCEF_TRACE;

    CORE::CString codecType = CORE::ExtractFileExtention( path ).Lowercase();
    if ( codecType.Length() > 0 && '.' == codecType.C_String()[ 0 ] )
        codecType = codecType.CutChars( 1, true );
    if ( codecType.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsAudioFxClipLoader: The file " << path << " has no extension to pick a codec by" );
        return false;
    }

    CORE::CDynamicBuffer buffer;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, path, "rb" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsAudioFxClipLoader: The file " << path << " cannot be read" );
        return false;
    }

    CORE::CDynamicBufferAccess access( buffer );
    AUDIO::TAudioClipPtr decoded;
    if ( !AUDIO::CAudioClip::Decode( codecType, access, decoded, CORE::CValueList(), path ) || decoded.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsAudioFxClipLoader: The file " << path << " cannot be decoded as \"" << codecType << "\"" );
        return false;
    }
    clip = decoded;
    return true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
