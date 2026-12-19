/*
 *  assetpluginMAX: a 3ds Max file: the compound file with the streams of the scene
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXFILE_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_MACROS_H
#include "assetpluginMAX_macros.h"
#define GUCEF_ASSETPLUGIN_MAX_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A 3ds Max file: a compound file (MS-CFB) whose streams hold the scene. It is mounted in the VFS as an archive of the type
 *  "cfb" (the archive plugin vfspluginCFB) for as long as the object is open; the streams are files of that archive.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxFile
{
    public:

    static const char* const StreamScene;               /**< "Scene" */
    static const char* const StreamClassDirectory;      /**< "ClassDirectory3" */
    static const char* const StreamAssetMetaData;       /**< "FileAssetMetaData3" */
    static const char* const StreamAssetMetaData2;      /**< "FileAssetMetaData2": records with one path */

    CMaxFile( void );

    ~CMaxFile();

    /** Mounts the file; false with the reason in 'error' when there is no "cfb" archive type or the file is no compound file */
    bool Open( const CORE::CString& vfsPath, CORE::CString& error );

    void Close( void );

    bool IsOpen( void ) const;

    bool HasStream( const CORE::CString& name ) const;

    /**
     *  Reads a whole stream; false with the reason in 'error' when there is no such stream, it cannot be read or it is
     *  gzip wrapped and cannot be decoded. A stream that starts with the gzip signature (1F 8B 08) is decoded through the
     *  "gzip" compression codec of the codec registry (plugin codecspluginZLIB); the stream holds the decoded bytes.
     */
    bool LoadStream( const CORE::CString& name, CORE::CDynamicBuffer& stream, CORE::CString& error ) const;

    /** Whether the bytes start with the gzip signature */
    static bool IsGzip( const CORE::CDynamicBuffer& stream );

    /** Decodes a whole gzip stream in 'wrapped' into 'stream'; false with the reason in 'error' when no gzip codec is loaded or the data is damaged */
    static bool Gunzip( const CORE::CDynamicBuffer& wrapped, CORE::CDynamicBuffer& stream, CORE::CString& error );

    private:

    CMaxFile( const CMaxFile& src );              /**< not implemented */
    CMaxFile& operator=( const CMaxFile& src );   /**< not implemented */

    private:

    CORE::CString m_mountName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXFILE_H ? */
