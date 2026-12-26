/*
 *  AssetConverterLib: a file of a pack project that is published to an asset store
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

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#define ASSETCONVERTERLIB_CPACKPUBLISHFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A file that a publication puts below the folder of the project, and how it compares with what is there */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackPublishFile
{
    public:

    static const CORE::CString KindProject;     /**< "project": the project file */
    static const CORE::CString KindPack;        /**< "pack": a pack or one of its volumes */
    static const CORE::CString KindMount;       /**< "mount": the mount description of a pack */
    static const CORE::CString KindRecord;      /**< "record": the build record of a pack */
    static const CORE::CString KindSource;      /**< "source": a file of a folder mount */
    static const CORE::CString KindProfile;     /**< "profile": a platform profile of the project */

    static const CORE::CString StateNew;        /**< "new": there is no such file */
    static const CORE::CString StateSame;       /**< "same": the file is there already */
    static const CORE::CString StateDiffers;    /**< "differs": another file is there */
    static const CORE::CString StateSurplus;    /**< "surplus": an earlier publication put it there and the project has it no more */

    CPackPublishFile( void );

    ~CPackPublishFile();

    /** Below the folder of the project in the store */
    const CORE::CString& GetPath( void ) const { return m_path; }
    void SetPath( const CORE::CString& value ) { m_path = value; }

    const CORE::CString& GetKind( void ) const { return m_kind; }
    void SetKind( const CORE::CString& value ) { m_kind = value; }

    /** The file it is a copy of; empty for one that is written from its text */
    const CORE::CString& GetSourceVfsPath( void ) const { return m_sourceVfsPath; }
    void SetSourceVfsPath( const CORE::CString& value ) { m_sourceVfsPath = value; }

    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    /** The pack it belongs to; empty for a file of the whole project */
    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    /** "<target>/<variant>" of the pack */
    const CORE::CString& GetVariant( void ) const { return m_variant; }
    void SetVariant( const CORE::CString& value ) { m_variant = value; }

    /** Hexadecimal */
    const CORE::CString& GetSha256( void ) const { return m_sha256; }
    void SetSha256( const CORE::CString& value ) { m_sha256 = value; }

    /** Of a build record without how long the build took: two builds of the same differ in nothing else. Empty for other files */
    const CORE::CString& GetRecordDigest( void ) const { return m_recordDigest; }
    void SetRecordDigest( const CORE::CString& value ) { m_recordDigest = value; }

    UInt64 GetSize( void ) const { return m_size; }
    void SetSize( UInt64 value ) { m_size = value; }

    const CORE::CString& GetState( void ) const { return m_state; }
    void SetState( const CORE::CString& value ) { m_state = value; }

    /** Whether the file is a part of its source file, which holds the content of several */
    bool IsPart( void ) const { return m_isPart; }
    UInt64 GetPartOffset( void ) const { return m_partOffset; }
    void SetPart( UInt64 offset ) { m_isPart = true; m_partOffset = offset; }

    /** Without the place it comes from, its text and the digest of a record */
    void Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_path;
    CORE::CString m_kind;
    CORE::CString m_sourceVfsPath;
    CORE::CString m_text;
    CORE::CString m_packId;
    CORE::CString m_variant;
    CORE::CString m_sha256;
    CORE::CString m_recordDigest;
    UInt64 m_size;
    UInt64 m_partOffset;
    bool m_isPart;
    CORE::CString m_state;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackPublishFile > TPackPublishFileVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPUBLISHFILE_H ? */
