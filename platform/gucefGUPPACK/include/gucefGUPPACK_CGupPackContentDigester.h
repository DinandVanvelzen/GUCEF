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

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKWORKGROUP_H
#include "gucefGUPPACK_CGupPackWorkGroup.h"
#define GUCEF_GUPPACK_CGUPPACKWORKGROUP_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKGROUP_H ? */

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
 *  The SHA-256 digests of the content of the files of a root, kept per path. The digests are made on the workers of
 *  the library when the root allows reads from several threads.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackContentDigester
{
    public:

    /** the root is not owned and has to outlive the digester */
    CGupPackContentDigester( IGupPackRootSource& root, bool useWorkers );
    ~CGupPackContentDigester();

    /** makes the digests of the files, the ones that are known are skipped. False if a file cannot be read: see GetErrorMessage() */
    bool Compute( const GUCEF::vector< CORE::CString >& paths );

    /** the digest of a file that Compute() has made */
    bool Get( const CORE::CString& path, UInt8* digest32 ) const;

    /** records the digest of a file that is known from elsewhere (a file that was made, not read from the root) */
    void Set( const CORE::CString& path, const UInt8* digest32 );

    /** forgets the digest of a path, for a file that is gone */
    void Remove( const CORE::CString& path );

    const CORE::CString& GetErrorMessage( void ) const;

    private:

    CGupPackContentDigester( const CGupPackContentDigester& src );
    CGupPackContentDigester& operator=( const CGupPackContentDigester& src );

    struct SDigest
    {
        UInt8 value[ 32 ];
    };

    typedef GUCEF::map< CORE::CString, SDigest >    TDigestMap;

    private:

    IGupPackRootSource& m_root;
    bool m_useWorkers;
    TDigestMap m_digests;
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

#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */
