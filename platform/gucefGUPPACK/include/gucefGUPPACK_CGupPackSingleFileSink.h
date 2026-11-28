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

#ifndef GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#define GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#include "gucefGUPPACK_IGupPackVolumeSink.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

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
 *  A volume sink for output that is one file with a name that the caller chooses, such as a delta pack: volume 0 is
 *  the file at the path, any other volume is refused. The file is made through a file access.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackSingleFileSink : public IGupPackVolumeSink
{
    public:

    /** with the native file access when 'fileAccess' is a NULL pointer */
    explicit CGupPackSingleFileSink( const CORE::CString& path                             ,
                                     const TGupPackFileAccessPtr& fileAccess = TGupPackFileAccessPtr() );
    virtual ~CGupPackSingleFileSink() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr CreateVolume( UInt32 volumeIndex ) GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetPath( void ) const;

    private:

    CGupPackSingleFileSink( const CGupPackSingleFileSink& src );
    CGupPackSingleFileSink& operator=( const CGupPackSingleFileSink& src );

    private:

    CORE::CString m_path;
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

#endif /* GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H ? */
