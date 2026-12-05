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

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  The constants of the guppack format version 1.0 and the little endian helpers to read and write it.
 *  The numbers are those of docs/GuppackFormatSpecification.md, which is the normative description.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackFormat
{
    public:

    enum EVersion
    {
        FormatMajor = 1,
        FormatMinor = 0
    };

    enum ESizes
    {
        HeaderFixedSize         = 160,          /**< header size without extended feature words */
        ExtWordTripleSize       = 24,           /**< bytes per extended feature word triple */
        MaxHeaderSize           = 65536,
        MaxExtWordCount         = 3,
        EndianCheck             = 0x01020304,
        SectionEntryMinSize     = 48,
        SectionEntryMaxSize     = 256,
        MaxSectionCount         = 256,
        VolumeHeaderSize        = 64,
        BlockRecordSize         = 56,
        EntryRecordSize         = 64,
        CodecRecordSize         = 24,
        CipherRecordSize        = 24,
        KeyRecordSize           = 48,
        VolumeRecordSize        = 32,
        SignatureRecordSize     = 112,
        LocationRecordSize      = 16,
        FreeExtentRecordSize    = 24,
        JournalRecordSize       = 64,
        TlvHeaderSize           = 8,
        SignedRootFixedSize     = 136,
        SignedRootRowSize       = 72,
        MaxBlockPlainSize       = 4 * 1024 * 1024,
        MaxBlockStoredSize      = 8 * 1024 * 1024,
        MaxTlvValueSize         = 1024 * 1024,
        MaxTlvDepth             = 4,
        MaxNameLength           = 1024,
        DefaultBlockSizeLog2    = 16,
        DefaultAlignmentLog2    = 12,
        DefaultViewGranularityLog2 = 16,
        DigestSize              = 32
    };

    /** the type ids of the sections, the local state type is SectionTypeLocalState */
    enum ESectionType
    {
        SectionTypeSignedRoot       = 1,
        SectionTypeSignatureTable   = 2,
        SectionTypeManifest         = 3,
        SectionTypeStringTable      = 4,
        SectionTypeCodecTable       = 5,
        SectionTypeCipherTable      = 6,
        SectionTypeKeyTable         = 7,
        SectionTypeVolumeTable      = 8,
        SectionTypeBlockTable       = 9,
        SectionTypeEntryTable       = 10,
        SectionTypeNameTable        = 11,
        SectionTypeMetadataTable    = 12,
        SectionTypeEntryExtensions  = 13,
        SectionTypeLoadGroups       = 14,
        SectionTypeDictionaries     = 15
    };

    static const UInt32 SectionTypeLocalState;      /**< 0x80000001 */

    enum ESectionFlags
    {
        SectionFlagCritical     = 0x0001,
        SectionFlagSigned       = 0x0002,
        SectionFlagProtected    = 0x0004,
        SectionFlagCompressed   = 0x0008,
        SectionFlagRandomNonce  = 0x0010
    };

    enum EIncompatBit
    {
        IncompatSplitVolumes        = 0,
        IncompatEncryptedBlocks     = 1,
        IncompatProtectedSections   = 2,
        IncompatHiddenNames         = 3,
        IncompatSolidBlocks         = 4,
        IncompatVariableBlocks      = 5,
        IncompatDictionaries        = 6,
        IncompatOverlay             = 7,
        IncompatNestedBindings      = 8,
        IncompatPaddedBlocks        = 9,
        IncompatRandomNonces        = 10,
        IncompatStreamCompression   = 11,
        IncompatDirectoryEntries    = 12
    };

    enum ERoCompatBit
    {
        RoCompatFreeExtents     = 0,
        RoCompatUpdateJournal   = 1
    };

    enum ECompatBit
    {
        CompatSigned                = 0,
        CompatLoadGroups            = 1,
        CompatSubRanges             = 2,
        CompatMetadata              = 3,
        CompatContentDigests        = 4,
        CompatKeyedContentDigests   = 5
    };

    enum EBlockFlags
    {
        BlockFlagPadded         = 0x00000001,
        BlockFlagRandomNonce    = 0x00000002,
        BlockFlagPassthrough    = 0x00000004,
        BlockFlagSolid          = 0x00000008
    };

    enum EEntryFlags
    {
        EntryFlagTombstone          = 0x00000001,
        EntryFlagIsArchive          = 0x00000002,
        EntryFlagPassthrough        = 0x00000004,
        EntryFlagCompressed         = 0x00000008,
        EntryFlagStreamCompressed   = 0x00000010,
        EntryFlagDirectory          = 0x00000020
    };

    enum EManifestItem
    {
        ManifestPackName            = 1,
        ManifestBuildVersion        = 2,
        ManifestCreatorTool         = 3,
        ManifestChunkingMode        = 4,
        ManifestNominalBlockSizeLog2= 5,
        ManifestCdcSizes            = 6,
        ManifestContentDomainName   = 7,
        ManifestPathTagKeyIdx       = 8,
        ManifestDigestKeyIdx        = 9,
        ManifestHashAlgorithm       = 10,
        ManifestArchiveType         = 11
    };

    enum EExtensionItem
    {
        ExtSubRanges            = 64,
        ExtMimeType             = 65,
        ExtTags                 = 66,
        ExtContentDigest        = 67,
        ExtNestedRootDigest     = 68,
        ExtModificationTime     = 69
    };

    static const UInt16 NoIndex16 = 0xFFFF;
    static const UInt32 NoOffset32 = 0xFFFFFFFFu;

    /** the bit of a feature word as a 64 bit mask */
    static UInt64 Bit( UInt32 bit );

    /** a feature set is addressed by bit number: word = bit / 64 */
    static bool IsBitSet( const UInt64* words, UInt32 wordCount, UInt32 bit );

    static UInt16 ReadU16( const UInt8* p );
    static UInt32 ReadU32( const UInt8* p );
    static UInt64 ReadU64( const UInt8* p );

    static void WriteU16( UInt8* p, UInt16 v );
    static void WriteU32( UInt8* p, UInt32 v );
    static void WriteU64( UInt8* p, UInt64 v );

    static void PutU8( CORE::CDynamicBuffer& buffer, UInt8 v );
    static void PutU16( CORE::CDynamicBuffer& buffer, UInt16 v );
    static void PutU32( CORE::CDynamicBuffer& buffer, UInt32 v );
    static void PutU64( CORE::CDynamicBuffer& buffer, UInt64 v );
    static void PutBytes( CORE::CDynamicBuffer& buffer, const void* data, UInt32 size );
    static void PutZeros( CORE::CDynamicBuffer& buffer, UInt32 size );

    /** CRC-32 with the IEEE 802.3 polynomial, as used by zlib. Damage detection only */
    static UInt32 Crc32( const void* data, UInt32 size );

    /** FNV-1a 64 bit with a given offset basis, for the path tags of open packs */
    static UInt64 Fnv1a64( const void* data, UInt32 size, UInt64 basis );

    /** the path tag of an open pack: the FNV-1a hash in the first eight bytes, zero in the rest */
    static void MakeOpenPathTag( const CORE::CString& canonicalPath, const UInt8* packId16, UInt8* tag16 );

    /** reads the next item of a TLV blob (spec section 4.5): 1 = an item, 0 = the end, -1 = damaged. 'pos' moves on */
    static int NextTlv( const UInt8* data, UInt32 size, UInt32& pos, UInt16& type, UInt16& flags, const UInt8*& value, UInt32& length );

    /** true if the path follows the canonical path grammar (spec section 5.1) */
    static bool IsCanonicalPath( const CORE::CString& path );

    /** the collision key of a path: the ASCII letters folded to lower case */
    static CORE::CString MakeCollisionKey( const CORE::CString& canonicalPath );

    /** converts a VFS path (leading slash, either separator) into a canonical path, false if it cannot be one */
    static bool ToCanonicalPath( const CORE::CString& vfsPath, CORE::CString& canonicalPath );

    /** the number of bytes of the text of a string, without the terminator that ByteSize() counts */
    static UInt32 ByteLength( const CORE::CString& text );

    /** the number of bytes up to the next multiple of a power of two */
    static UInt64 AlignUp( UInt64 value, UInt64 alignment );

    private:

    CGupPackFormat( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */
