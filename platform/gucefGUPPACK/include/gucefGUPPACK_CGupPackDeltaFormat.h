/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#define GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The constants of the delta pack format (`.guppackdelta`) version 1.0. The numbers are those of section 14 of
 *  docs/GuppackFormatSpecification.md, which is the normative description. Little endian helpers are those of
 *  CGupPackFormat; the delta format uses the same table, TLV and parameter block encodings as the pack.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaFormat
{
    public:

    enum EVersion
    {
        FormatMajor = 1,
        FormatMinor = 0
    };

    enum ESizes
    {
        HeaderSize              = 128,
        RootFixedSize           = 104,
        EntryRecordSize         = 88,
        BlockRefRecordSize      = 48,
        NewBlockRecordSize      = 64,
        MaxSectionCount         = 32,
        MaxEntryCount           = 4194304,
        MaxBlockRefCount        = 16777216,
        MaxNewBlockCount        = 16777216,
        MaxResultIndexSize      = 1073741824
    };

    /** the type ids of the sections. They differ from those of the pack sections, so that sealed sections of a pack cannot stand in for those of a delta */
    enum ESectionType
    {
        SectionTypeRoot             = 0x101,
        SectionTypeSignatureTable   = 0x102,
        SectionTypeManifest         = 0x103,
        SectionTypeStringTable      = 0x104,
        SectionTypeCodecTable       = 0x105,
        SectionTypeCipherTable      = 0x106,
        SectionTypeKeyTable         = 0x107,
        SectionTypeEntryTable       = 0x108,
        SectionTypeBlockRefTable    = 0x109,
        SectionTypeNewBlockTable    = 0x10A,
        SectionTypeNameTable        = 0x10B,
        SectionTypeEntryExtensions  = 0x10C,
        SectionTypeResultIndex      = 0x10D
    };

    enum ECompatBit
    {
        CompatSigned            = 0,
        CompatResultIndex       = 1
    };

    enum EIncompatBit
    {
        IncompatProtectedSections   = 0,
        IncompatEncryptedBlocks     = 1,
        IncompatVariableBlocks      = 2
    };

    /** what an instruction does to the path it names */
    enum EOperation
    {
        OpAdd           = 1,    /**< the path does not exist in the base and exists in the result */
        OpDelete        = 2,    /**< the path exists in the base and not in the result: a whiteout */
        OpChange        = 3,    /**< a file whose content differs; its block level difference is given */
        OpAttributes    = 4     /**< a file whose content is the same and whose attributes differ */
    };

    /** the items of the manifest that the delta has besides those of the pack manifest (CGupPackFormat::EManifestItem) */
    enum EManifestItem
    {
        ManifestBaseVersion     = 20,   /**< u32 kind of the version identity, u8[32] digest: the version the delta applies to */
        ManifestResultVersion   = 21    /**< the same for the version the delta makes */
    };

    enum EEntryFlag
    {
        EntryFlagExplicitDirectory  = 0x0001,   /**< the result has a directory entry for this path: an empty directory */
        EntryFlagHasContentDigest   = 0x0002    /**< the content digest of the instruction is set */
    };

    enum EBlockRefFlag
    {
        BlockRefNew     = 0x00000001            /**< the block is carried by the delta; else it is a block of the base */
    };

    /** how a version of a pack is identified: see CGupPackVersionId */
    static const UInt32 NoBlock = 0xFFFFFFFFu;

    static const char* Magic( void );                       /**< "GUPDELTA", 8 bytes */
    static const char* RootLabel( void );                   /**< "GUPDELTA1/root" and two zero bytes, 16 bytes */
    static const char* SignatureContext( void );            /**< "GUPDELTA1-SIG" and a zero byte, 14 bytes */

    /** the bytes that are signed: the context and the digest of the root; returns their number (46) */
    static UInt32 MakeSignatureInput( const UInt8* rootDigest32, UInt8* input );

    /** the associated data of the sealed sections is that of CGupPackCrypto::MakeSectionAad with these section type ids; the generation is the result generation */

    private:

    CGupPackDeltaFormat( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H ? */
