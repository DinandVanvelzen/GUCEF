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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKVOLUMEOPENER_H
#include "vfspluginGUPPACK_IGupPackVolumeOpener.h"
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKVOLUMEOPENER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKVOLUMEOPENER_H ? */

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
 *  Opens the volumes of a pack as files next to the index file: "<base>.<NNN>.gupvol", where <base> is the path of
 *  the index file without its last extension and NNN the volume index in decimal with at least three digits.
 *  A volume that is a symbolic link or a reparse point is not opened.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackFileVolumeOpener : public IGupPackVolumeOpener
{
    public:

    explicit CGupPackFileVolumeOpener( const CORE::CString& indexFilePath );

    virtual ~CGupPackFileVolumeOpener() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr OpenVolume( UInt32 volumeIndex ) GUCEF_VIRTUAL_OVERRIDE;

    /** the path of a volume file, for tools and tests */
    CORE::CString GetVolumePath( UInt32 volumeIndex ) const;

    private:

    CGupPackFileVolumeOpener( const CGupPackFileVolumeOpener& src );
    CGupPackFileVolumeOpener& operator=( const CGupPackFileVolumeOpener& src );

    CORE::CString m_basePath;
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

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */
