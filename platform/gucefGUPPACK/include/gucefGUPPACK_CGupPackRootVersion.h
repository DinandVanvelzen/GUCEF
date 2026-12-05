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

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#include "gucefGUPPACK_CGupPackVersionId.h"
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#include "gucefGUPPACK_CGupPackContentDigester.h"
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */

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
 *  Finds the logical identity of the version of a root (see CGupPackVersionId): for a signed pack the digest of its
 *  signed root, for every other root the content catalog digest.
 *
 *  The content catalog digest is SHA-256 over "GUPPACK1/catalog" and a zero byte, the u32 number of items and then every
 *  item in ascending bytewise order of its path: u8 kind (0 a file, 1 an empty directory), u32 path length in bytes,
 *  the path, u64 size, and the 32 bytes of the SHA-256 of the content of a file (zeros for a directory). The items are
 *  the files and the directories that hold nothing; directories that hold entries follow from their paths. The digest
 *  does not depend on how the root is stored, so a directory and a pack with the same content have the same one.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackRootVersion
{
    public:

    /**
     *  @param entries what root.Enumerate() reported
     *  @param digester makes and keeps the content digests of the files of the root; used only for the catalog digest
     *  @param fallback the pack id, the title id and the generation of a root that is not a pack; its kind and digest are ignored
     */
    static bool Resolve( IGupPackRootSource& root                              ,
                         const IGupPackRootSource::TEntryVector& entries       ,
                         CGupPackContentDigester& digester                     ,
                         const CGupPackVersionId& fallback                     ,
                         CGupPackVersionId& id                                 ,
                         CORE::CString& error                                  );

    /** the content catalog digest of the entries, whose content digests the digester holds */
    static bool ComputeCatalogDigest( const IGupPackRootSource::TEntryVector& entries ,
                                      const CGupPackContentDigester& digester         ,
                                      UInt8* digest32                                 ,
                                      CORE::CString& error                            );

    /** compares two paths bytewise, as the format sorts them: negative, zero or positive */
    static int ComparePaths( const CORE::CString& a, const CORE::CString& b );

    private:

    CGupPackRootVersion( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */
