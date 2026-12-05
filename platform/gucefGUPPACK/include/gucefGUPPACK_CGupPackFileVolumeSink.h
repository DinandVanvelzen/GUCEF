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

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#include "gucefGUPPACK_IGupPackVolumeSink.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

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
 *  Creates the volumes of a pack that is built in the split layout as files next to the index file, with the names
 *  that CGupPackFileVolumeOpener opens: "<base>.<NNN>.gupvol".
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackFileVolumeSink : public IGupPackVolumeSink
{
    public:

    /** with the native file access when 'fileAccess' is a NULL pointer */
    explicit CGupPackFileVolumeSink( const CORE::CString& indexFilePath                       ,
                                     const TGupPackFileAccessPtr& fileAccess = TGupPackFileAccessPtr() );

    virtual ~CGupPackFileVolumeSink() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr CreateVolume( UInt32 volumeIndex ) GUCEF_VIRTUAL_OVERRIDE;

    /** the path of a volume file */
    CORE::CString GetVolumePath( UInt32 volumeIndex ) const;

    private:

    CGupPackFileVolumeSink( const CGupPackFileVolumeSink& src );
    CGupPackFileVolumeSink& operator=( const CGupPackFileVolumeSink& src );

    CGupPackFileVolumeOpener m_namer;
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

#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H ? */
