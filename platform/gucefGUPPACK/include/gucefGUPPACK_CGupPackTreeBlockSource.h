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

#ifndef GUCEF_GUPPACK_CGUPPACKTREEBLOCKSOURCE_H
#define GUCEF_GUPPACK_CGUPPACKTREEBLOCKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#include "gucefGUPPACK_IGupPackBlockSource.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#include "gucefGUPPACK_IGupPackBlockObserver.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H ? */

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
 *  The blocks that a delta pack can refer to when the version it applies to is not a pack: a directory (or any other
 *  root that is no pack). The delta generator made the blocks of such a base as a builder makes them, with the chunking,
 *  the block size, the compression and the key of the delta; this class makes them again, for the files that the delta
 *  changes, so that a reference of the delta to such a block is turned into the bytes of the file at the place where the
 *  block lies. The blocks that the delta carries are found as well.
 *  A reference to a block of a stream compressed entry cannot be resolved this way (the block holds a piece of the
 *  compressed stream of the file) and is refused.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackTreeBlockSource : public IGupPackBlockSource, private IGupPackBlockObserver
{
    public:

    /** the root and the delta have to outlive the source; the policy is only read in Prepare() for the content key of a delta with sealed blocks */
    CGupPackTreeBlockSource( IGupPackRootSource& base, const TGupPackDeltaReaderPtr& delta, const CGupPackTrustPolicy* policy );

    virtual ~CGupPackTreeBlockSource() GUCEF_VIRTUAL_OVERRIDE;

    /** makes the blocks of the base files that the delta changes; false with the reason in GetErrorMessage() */
    bool Prepare( bool useWorkers );

    /** the bytes of base files that were read to make the blocks */
    UInt64 GetBytesRead( void ) const;

    virtual bool HasBlock( const UInt8* blockId32 ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadStored( const UInt8* blockId32, CORE::CDynamicBuffer& stored ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadPlain( const UInt8* blockId32, CORE::CDynamicBuffer& plain ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetErrorMessage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackTreeBlockSource( const CGupPackTreeBlockSource& src );
    CGupPackTreeBlockSource& operator=( const CGupPackTreeBlockSource& src );

    struct SMade
    {
        UInt8 id[ 32 ];
        UInt32 plainSize;
    };

    struct SPlace
    {
        UInt8 id[ 32 ];
        UInt32 file;                /**< the base file in m_files */
        UInt64 offset;
        UInt32 plainSize;
    };

    struct SCarried
    {
        UInt8 id[ 32 ];
        UInt32 index;
    };

    static bool PlaceLess( const SPlace& a, const SPlace& b );
    static bool CarriedLess( const SCarried& a, const SCarried& b );

    const SPlace* FindPlace( const UInt8* blockId32 ) const;
    const SCarried* FindCarried( const UInt8* blockId32 ) const;

    virtual bool OnBlock( UInt32 blockIndex       ,
                          const UInt8* blockId32  ,
                          const void* storedBytes ,
                          UInt32 storedSize       ,
                          UInt32 plainSize        ,
                          UInt16 codecIdx         ,
                          UInt16 cipherIdx        ,
                          UInt16 keyIdx           ,
                          UInt32 flags            ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    IGupPackRootSource& m_base;
    TGupPackDeltaReaderPtr m_delta;
    CGupPackTrustPolicy m_policy;
    GUCEF::vector< CORE::CString > m_files;
    GUCEF::vector< UInt8 > m_fileUnsupported;
    GUCEF::vector< SMade > m_made;
    GUCEF::vector< SPlace > m_places;
    GUCEF::vector< SCarried > m_carried;
    UInt64 m_bytesRead;
    bool m_prepared;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKTREEBLOCKSOURCE_H ? */
