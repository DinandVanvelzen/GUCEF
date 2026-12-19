/*
 *  assetpluginMAX: the asset records of the FileAssetMetaData3 stream of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H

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
 *  The FileAssetMetaData3 stream of a 3ds Max file: the files the scene refers to (bitmaps) by a 16 byte identifier. A record
 *  is the identifier, the type of the asset ("Bitmap") and two paths of the file, each a uint32 character count and the
 *  characters in UTF-16 with a terminating NUL: the path the artist used and a second path that is the full path of the file
 *  on the computer where the scene was saved. Objects of the scene (a Bitmap) hold the identifier in a chunk 0x1260.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxAssetMetaData
{
    public:

    static const UInt32 IdentifierSize = 16;

    CMaxAssetMetaData( void );

    /**
     *  Reads the records; false when the stream ends inside a record (the records before it are kept). A record of
     *  FileAssetMetaData3 has two paths ('pathsPerRecord' 2), one of FileAssetMetaData2 has the path the artist used only
     *  ('pathsPerRecord' 1: the saved path of the record stays empty).
     */
    bool Load( const CORE::CDynamicBuffer& stream, UInt32 pathsPerRecord = 2 );

    UInt32 GetRecordCount( void ) const;

    /** The paths of the record with the identifier ('identifier' is 16 bytes); false when there is none */
    bool FindPaths( const UInt8* identifier, CORE::CString& type, CORE::CString& path, CORE::CString& savedPath ) const;

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TRecordMap;

    private:

    TRecordMap m_records;           // the identifier as hexadecimal text to the index of its record
    CORE::CString::StringVector m_types;
    CORE::CString::StringVector m_paths;
    CORE::CString::StringVector m_savedPaths;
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

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H ? */
