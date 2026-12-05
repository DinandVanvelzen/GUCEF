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

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H
#include "gucefGUPPACK_IGupPackVolumeOpener.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H ? */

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
 *  Opens the volumes of a pack as files next to the index file: "<base>.<NNN>.gupvol", where <base> is the path of
 *  the index file without its last extension and NNN the volume index in decimal with at least three digits.
 *  The files are reached through an IGupPackFileAccess, the native one unless another one is given: a volume that
 *  the file access refuses (a symbolic link or a reparse point for the native one) is not opened.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackFileVolumeOpener : public IGupPackVolumeOpener
{
    public:

    /** with the native file access when 'fileAccess' is a NULL pointer */
    explicit CGupPackFileVolumeOpener( const CORE::CString& indexFilePath                       ,
                                       const TGupPackFileAccessPtr& fileAccess = TGupPackFileAccessPtr() );

    virtual ~CGupPackFileVolumeOpener() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr OpenVolume( UInt32 volumeIndex ) GUCEF_VIRTUAL_OVERRIDE;

    /** the path of a volume file, for tools and tests */
    CORE::CString GetVolumePath( UInt32 volumeIndex ) const;

    private:

    CGupPackFileVolumeOpener( const CGupPackFileVolumeOpener& src );
    CGupPackFileVolumeOpener& operator=( const CGupPackFileVolumeOpener& src );

    CORE::CString m_basePath;
    TGupPackFileAccessPtr m_fileAccess;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */
