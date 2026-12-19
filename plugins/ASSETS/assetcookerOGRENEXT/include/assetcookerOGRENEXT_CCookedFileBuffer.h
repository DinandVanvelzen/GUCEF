/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
 *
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreDataStream.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A cooked file in memory: a serializer of OgreNext writes it through the stream, then it is stored in the VFS as a whole
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CCookedFileBuffer
{
    public:

    CCookedFileBuffer( void );

    ~CCookedFileBuffer();

    /** A stream that writes at the end of the buffer; the buffer must outlive it */
    Ogre::DataStreamPtr OpenStream( const CORE::CString& name );

    /** Writes the file, with its folder when that is not there */
    bool StoreInVfs( const CORE::CString& vfsPath ) const;

    const CORE::CDynamicBuffer& GetBuffer( void ) const;

    private:

    CCookedFileBuffer( const CCookedFileBuffer& src );              /**< not implemented */
    CCookedFileBuffer& operator=( const CCookedFileBuffer& src );   /**< not implemented */

    private:

    CORE::CDynamicBuffer m_buffer;
    CORE::CDynamicBufferAccess m_access;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H ? */
