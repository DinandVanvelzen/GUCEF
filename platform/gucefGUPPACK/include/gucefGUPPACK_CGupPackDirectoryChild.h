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

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYCHILD_H
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYCHILD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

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
 *  One child of a directory of a pack set: the name of a directory or of a file, and for a file the global entry id
 *  (as CGupPackSet hands it around) of the entry that serves it.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDirectoryChild
{
    public:

    CGupPackDirectoryChild( void );

    CGupPackDirectoryChild( const CORE::CString& name, bool isDirectory, UInt32 entryId );

    const CORE::CString& GetName( void ) const;

    bool IsDirectory( void ) const;

    /** the global entry id of a file, 0 for a directory */
    UInt32 GetEntryId( void ) const;

    private:

    CORE::CString m_name;
    bool m_isDirectory;
    UInt32 m_entryId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYCHILD_H ? */
