/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CROIOACCESS_H
#include "CROIOAccess.h"
#define GUCEF_CORE_CROIOACCESS_H
#endif /* GUCEF_CORE_CROIOACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKREADER_H
#include "vfspluginGUPPACK_CGupPackReader.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A read only, seekable stream over the plain bytes of one entry of a pack.
 *  The stream finds the blocks that cover the requested range, decodes the blocks that are compressed (through the
 *  cache of the reader) and reads blocks that are stored raw straight from the source.
 *  An entry that is compressed as one stream is decoded as a whole when it is first read.
 *  One stream is used by one thread at a time; any number of streams can share one reader.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackEntryIOAccess : public CORE::CROIOAccess
{
    public:

    CGupPackEntryIOAccess( const TGupPackReaderPtr& reader, UInt32 entryIndex );

    virtual ~CGupPackEntryIOAccess() GUCEF_VIRTUAL_OVERRIDE;

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 Read( void* dest      ,
                         UInt32 esize    ,
                         UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Seek( Int64 offset ,
                        Int32 origin ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 Setpos( UInt64 position ) GUCEF_VIRTUAL_OVERRIDE;
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackEntryIOAccess( const CGupPackEntryIOAccess& src );
    CGupPackEntryIOAccess& operator=( const CGupPackEntryIOAccess& src );

    /** reads bytes at a position of the entry, returns the number of bytes read */
    UInt32 ReadBytesAt( UInt64 position, void* dest, UInt32 size );
    UInt32 ReadFromBlocks( const SGupPackEntry& entry, UInt64 position, UInt8* dest, UInt32 size );
    bool EnsureStreamDecoded( const SGupPackEntry& entry );

    private:

    TGupPackReaderPtr m_reader;
    UInt32 m_entryIndex;
    UInt64 m_pos;
    UInt32 m_blockHint;
    UInt32 m_lastReadBlock;         /**< the block that the last read was in, to see whether reading is sequential */
    CORE::CDynamicBuffer m_streamData;
    bool m_streamDecoded;
    bool m_streamFailed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */
