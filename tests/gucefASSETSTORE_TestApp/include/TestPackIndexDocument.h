/*
 *  gucefASSETSTORE_TestApp: tests of the gucefASSETSTORE module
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

#ifndef TESTPACKINDEXDOCUMENT_H
#define TESTPACKINDEXDOCUMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

namespace ASSETSTORETEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One resource of a synthetic pack index document */
class CTestPackIndexResource
{
    public:

    GUCEF::CORE::CString path;
    GUCEF::CORE::CString kind;                  /**< "model", "texture", "image", "material", "audio", "animation", "scene", "document", ... */
    GUCEF::CORE::CString subGroup;
    GUCEF::UInt64 size;
    GUCEF::CORE::CString state;                 /**< "indexed" (default), "analysed", "converted" */
    GUCEF::CORE::CString::StringVector statNames;
    GUCEF::vector< GUCEF::UInt64 > statValues;
    GUCEF::CORE::CString::StringVector refPaths;    /**< usesTexture/usesMaterial targets, by path in the pack */
    GUCEF::CORE::CString::StringVector refKinds;
    GUCEF::vector< bool > refByPath;            /**< per reference: written with its "path" (and a "to" of the document id), as the converter writes them from the relations */
    bool hasThumbnail;
    GUCEF::CORE::CString title;                 /**< written when set */
    GUCEF::CORE::CString storeKind;             /**< written when set */
    GUCEF::CORE::CString::StringVector tags;
    GUCEF::CORE::CString::StringVector valueNames;  /**< statistics of other types than unsigned numbers */
    GUCEF::vector< GUCEF::CORE::CVariant > values;
    GUCEF::CORE::CString outputSha256;          /**< "outputs": the intermediate output of the record, written when set */

    CTestPackIndexResource( void );
    CTestPackIndexResource( const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& kind, const GUCEF::CORE::CString& subGroup, GUCEF::UInt64 size );
    CTestPackIndexResource& Stat( const GUCEF::CORE::CString& name, GUCEF::UInt64 value );
    CTestPackIndexResource& Ref( const GUCEF::CORE::CString& refKind, const GUCEF::CORE::CString& toPath );
    CTestPackIndexResource& Value( const GUCEF::CORE::CString& name, const GUCEF::CORE::CVariant& value );
    CTestPackIndexResource& Tag( const GUCEF::CORE::CString& tagPath );

    /**
     *  A record of an animation clip as the converter writes it: the path relative to the folder
     *  of the document, the kind "animation-clip" in the group of the animations, the statistics, the tag when given and the
     *  relation "dependsOn" to the asset at 'sourcePath'. With a profile the clip is in role space, else in skeleton space.
     *  The document id of the source asset is set when the record is added with AddClip() of the document
     */
    static CTestPackIndexResource Clip( const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& title, const GUCEF::CORE::CString& sourcePath,
                                        const GUCEF::CORE::CString& rigProfile, const GUCEF::CORE::CString& tag, GUCEF::Float64 lengthSeconds, bool loop );

    /** A reference with the path of its target; 'wrongId' writes a "to" that is no id of the document, so the path has to decide */
    CTestPackIndexResource& RefPath( const GUCEF::CORE::CString& refKind, const GUCEF::CORE::CString& toPath, bool wrongId = false );
};

/**
 *  A synthetic pack index document in the schema of the pack index document, written as the files the converter
 *  writes (the manifest "pack-index.json" and, above 'shardSize' records, shards in "pack-index.d"), so that the loader of the
 *  store is tested against a document that no code of the store made. The ids of the document are made with the pack name as
 *  the base, not the store pack id, so the loader has to map them. The hash of the document is a hash over what is in it, so a
 *  changed record changes it; the shards carry the sha256 of their bytes.
 */
class CTestPackIndexDocument
{
    public:

    GUCEF::CORE::CString packName;
    GUCEF::CORE::CString packKey;
    GUCEF::CORE::CString indexKey;
    GUCEF::CORE::CString state;                 /**< "complete" by default */
    GUCEF::UInt32 version;                      /**< 1 */
    GUCEF::CORE::CString format;                /**< "gucef.packIndex" */
    GUCEF::UInt64 fileCount;                    /**< of the fingerprint, 0: not written */
    GUCEF::UInt64 totalBytes;
    GUCEF::UInt32 noise;
    GUCEF::UInt32 shardSize;                    /**< 0: all inline */
    bool derived;
    bool omitDocumentHash;
    GUCEF::CORE::CString::StringVector restrictions;
    GUCEF::vector< CTestPackIndexResource > resources;

    CTestPackIndexDocument( void );

    /** The id the document gives the resource at the path */
    GUCEF::CORE::CString MakeDocumentId( const GUCEF::CORE::CString& path ) const;

    /** Writes the document into the folder (a VFS path of a mounted, writeable folder); the manifest path, empty on failure */
    GUCEF::CORE::CString WriteTo( const GUCEF::CORE::CString& indexFolder ) const;

    /** The function group the kind belongs to ("model" gives static-models, "texture" textures, ...) */
    static GUCEF::CORE::CString GroupOfKind( const GUCEF::CORE::CString& kind );
    static GUCEF::CORE::CString NameOfGroup( const GUCEF::CORE::CString& group );
};

}; /* namespace ASSETSTORETEST */

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKINDEXDOCUMENT_H ? */
