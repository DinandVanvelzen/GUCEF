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

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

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
 *  A root that is one pack, already loaded by the caller (a file or a resource, with the policy and the keys it
 *  needs). Its entries, sizes and modification times come from the index; its block table is reported as it is,
 *  so unchanged blocks are compared by id and not read. A chain of patch packs is not one pack: mount it through a
 *  VFS root source instead.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackPackRootSource : public IGupPackRootSource
{
    public:

    CGupPackPackRootSource( const TGupPackReaderPtr& reader, const CORE::CString& description );
    virtual ~CGupPackPackRootSource() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Enumerate( TEntryVector& entries ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::IOAccessPtr OpenFile( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetContentDigest( const CORE::CString& path, UInt8* digest32 ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool AllowsParallelReads( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TGupPackReaderPtr GetPackReader( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, UInt32& offsetInFirstBlock ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetErrorMessage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackPackRootSource( const CGupPackPackRootSource& src );
    CGupPackPackRootSource& operator=( const CGupPackPackRootSource& src );

    bool FindFile( const CORE::CString& path, UInt32& entryIndex );

    private:

    TGupPackReaderPtr m_reader;
    CORE::CString m_description;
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

#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */
