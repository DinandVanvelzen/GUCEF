/*
 *  assetpluginBLEND: A Blender file in memory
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDBLOCK_H
#include "assetpluginBLEND_CBlendBlock.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDBLOCK_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDBLOCK_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H
#include "assetpluginBLEND_CBlendSdna.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Blender file read into memory: the header (pointer size, byte order, version, the block header layout), the blocks
 *  and the SDNA. Files wrapped in gzip (Blender 2.x and later) or zstd (Blender 3.0 and later) are unwrapped through
 *  the codecs of the codec registry (the plugins codecspluginZLIB and codecspluginZSTD); a missing codec is an error
 *  that names the plugin. The file knows nothing of meshes or objects: CBlendStructView reads typed data out of it.
 *
 *  Layouts of the block header: "BHead4" (code, length, 32-bit old address, struct index, count) and "BHead8" (the
 *  same with a 64-bit old address) for the headers "BLENDER_v..." and "BLENDER-v..."; "LargeBHead8" (code, struct
 *  index, 64-bit old address, 64-bit length, 64-bit count) for the header with a header size ("BLENDER17-01v0500").
 *  The old address of a block is the address its data had when it was written; pointers in the data hold such
 *  addresses and ResolveAddress() finds the block that holds the address.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendFile
{
    public:

    CBlendFile( void );

    /** Reads the file through the VFS; false and an error text when it is not a readable Blender file */
    bool Load( const CORE::CString& vfsPath, CORE::CString& error );

    /** Reads the bytes of a file; the bytes are copied */
    bool LoadFromMemory( const void* bytes, UInt64 size, CORE::CString& error );

    const CORE::CString& GetPath( void ) const;

    /** The version of the file as the header gives it: 402 for Blender 4.2, 500 for 5.0 */
    UInt32 GetVersion( void ) const;

    /** The version of the file format that a header with a header size gives, 0 for the headers without one */
    UInt32 GetFormatVersion( void ) const;

    UInt32 GetPointerSize( void ) const;
    bool IsLittleEndian( void ) const;
    bool IsLargeBlockHeader( void ) const;

    /** "gzip", "zstd" or an empty text for a file that was not wrapped */
    const CORE::CString& GetWrapping( void ) const;

    const CBlendSdna& GetSdna( void ) const;

    UInt64 GetSize( void ) const;
    UInt32 GetBlockCount( void ) const;
    const CBlendBlock& GetBlock( UInt32 index ) const;

    /** The indices of the blocks with the code ("OB", "ME", "MA", "IM", "SC", "GR", "LI" ...) */
    void FindBlocksByCode( const char* code, GUCEF::vector< UInt32 >& blocks ) const;

    /**
     *  Finds the block that holds the address (an old address of a block, or an address inside one). Gives the file
     *  offset of the address, the bytes from there to the end of the block and the index of the block.
     */
    bool ResolveAddress( UInt64 address, UInt64& dataOffset, UInt64& availableBytes, UInt32& blockIndex ) const;

    /** The number of bytes from the file offset to the end of the block whose data holds it, 0 when no block does */
    UInt64 GetBytesToBlockEnd( UInt64 offset ) const;

    /** The old address that the data at the file offset had when it was written, 0 when no block holds the offset */
    UInt64 GetAddressOfOffset( UInt64 offset ) const;

    /** The bytes at the offset, NULL when the range is not inside the file */
    const UInt8* GetBytes( UInt64 offset, UInt64 length ) const;

    UInt64 ReadUnsigned( UInt64 offset, UInt32 byteCount ) const;
    Int64 ReadSigned( UInt64 offset, UInt32 byteCount ) const;
    Float32 ReadFloat32( UInt64 offset ) const;
    Float64 ReadFloat64( UInt64 offset ) const;
    UInt64 ReadPointer( UInt64 offset ) const;

    private:

    bool Unwrap( const UInt8* bytes, UInt64 size, CORE::CString& error );
    bool ParseHeader( CORE::CString& error );
    bool ParseBlocks( CORE::CString& error );

    static bool Decompress( const char* codecName, const char* pluginName, const UInt8* bytes, UInt64 size, CORE::CDynamicBuffer& out, CORE::CString& error );

    private:

    typedef GUCEF::vector< CBlendBlock > TBlockVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CORE::CString m_path;
    CORE::CDynamicBuffer m_buffer;
    const UInt8* m_bytes;
    UInt64 m_size;
    UInt32 m_version;
    UInt32 m_formatVersion;
    UInt32 m_pointerSize;
    bool m_isLittleEndian;
    bool m_isLargeBlockHeader;
    UInt64 m_blocksOffset;
    CORE::CString m_wrapping;
    TBlockVector m_blocks;
    TUInt32Vector m_addressOrder;          /**< the blocks that have an old address, sorted by it */
    CBlendSdna m_sdna;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */
