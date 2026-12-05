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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#define GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#include "gucefGUPPACK_IGupPackBlockSource.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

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
 *  A read only, seekable stream over the content that a delta pack gives an entry of its result: the blocks that the
 *  delta carries and the blocks that the base pack has, put together and decoded. Without the base pack only an entry
 *  whose blocks are all carried can be read; IsResolvable() says whether this stream can give the content.
 *
 *  The base is the pack that the delta applies to, loaded by the caller: the stream does not check that, see
 *  CGupPackDeltaReader::CheckBase().
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaContentAccess : public CORE::CIOAccess
{
    public:

    /** @param base the pack that the delta applies to, may be a NULL pointer */
    CGupPackDeltaContentAccess( const TGupPackDeltaReaderPtr& delta, UInt32 entryIndex, const TGupPackReaderPtr& base );

    /**
     *  The content of an entry of a delta whose blocks that it does not carry are found, by block id, in a block source:
     *  the pack and the deltas below it in a chain of layers, or the blocks that the content of a directory makes.
     *  The source is checked for the blocks of the entry, not for the identity of the version it holds.
     */
    CGupPackDeltaContentAccess( const TGupPackDeltaReaderPtr& delta, UInt32 entryIndex, const TGupPackBlockSourcePtr& source );
    virtual ~CGupPackDeltaContentAccess() GUCEF_VIRTUAL_OVERRIDE;

    /** whether every block of the entry can be had: carried, or in the base */
    bool IsResolvable( void ) const;

    /** why the stream cannot give the content, empty when it can */
    const CORE::CString& GetRefusalReason( void ) const;

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 Read( void* dest, UInt32 esize, UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 Seek( Int64 offset, Int32 origin ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 Setpos( UInt64 position ) GUCEF_VIRTUAL_OVERRIDE;
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackDeltaContentAccess( const CGupPackDeltaContentAccess& src );
    CGupPackDeltaContentAccess& operator=( const CGupPackDeltaContentAccess& src );

    void Initialize( UInt32 entryIndex );
    bool LoadBlock( UInt32 refIndex );
    bool LoadWhole( void );

    private:

    TGupPackDeltaReaderPtr m_delta;
    TGupPackReaderPtr m_base;
    TGupPackBlockSourcePtr m_source;
    UInt32 m_entryIndex;
    CORE::CString m_refusal;
    GUCEF::vector< UInt64 > m_starts;       /**< the position in the content of the start of each block, and the size at the end */
    UInt64 m_size;
    UInt64 m_pos;
    bool m_whole;                           /**< the content is held whole: a stream compressed entry is decoded as a whole */
    CORE::CDynamicBuffer m_content;
    bool m_holdsContent;                    /**< m_content is the content of the entry */
    UInt32 m_loadedRef;                     /**< the block that m_block holds */
    bool m_haveBlock;
    CORE::CDynamicBuffer m_block;
    UInt32 m_firstOffset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H ? */
