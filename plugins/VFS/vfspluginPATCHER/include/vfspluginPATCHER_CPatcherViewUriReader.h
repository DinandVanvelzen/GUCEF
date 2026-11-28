/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSCALLRESULT_H
#include "gucefVFS_CVfsCallResult.h"
#define GUCEF_VFS_CVFSCALLRESULT_H
#endif /* GUCEF_VFS_CVFSCALLRESULT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#include "vfspluginPATCHER_macros.h"
#define GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads documents and byte ranges of blobs through the URI layer of gucefCORE: the accessor of the scheme comes from the
 *  scheme registry (CORE::CCoreGlobal::GetUriResourceAccessorFactory()), so file and data are there with gucefCORE, vfs with
 *  gucefVFS, and http and https when the application has loaded the web module that registers them. This plugin links no
 *  transport of its own. The calls block on the calling thread.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewUriReader
{
    public:

    /**
     *  Reads the resource whole, at most maxBytes: a resource that has more fails with 'tooLarge' set, and no more than
     *  maxBytes + 1 bytes are asked for
     */
    static VFS::CVfsCallResult ReadWhole( const CORE::CString& uri, UInt32 maxBytes, CORE::CDynamicBuffer& content, bool& tooLarge );

    /** Reads 'length' bytes from 'offset'; 'bytesRead' is what came, which is less when the resource ends first */
    static VFS::CVfsCallResult ReadRange( const CORE::CString& uri, UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead );

    /** The URI of a relative path below a base URI: the base gets a '/' when it does not end with one */
    static CORE::CString Join( const CORE::CString& baseUri, const CORE::CString& relativePath );

    /** The base with a '/' at its end */
    static CORE::CString AsDirectory( const CORE::CString& baseUri );

    private:

    CPatcherViewUriReader( void );      /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H ? */
