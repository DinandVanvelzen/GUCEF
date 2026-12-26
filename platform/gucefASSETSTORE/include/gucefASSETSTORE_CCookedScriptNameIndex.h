/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CCOOKEDSCRIPTNAMEINDEX_H
#define GUCEF_ASSETSTORE_CCOOKEDSCRIPTNAMEINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names of the script objects (materials, particle system templates) of the cooked files of the packs of a store, to
 *  find a name that two packs define. The cooker makes the names unique within a pack from the paths below the pack; two
 *  packs can still give one name (both hold "Species/Gribble.zip/Worm/skin"), and Ogre keeps only the first definition of
 *  a name it parses in one resource group.
 *
 *  The names of a pack are in the document "material-names.json" beside its cooked files (FileName):
 *  { "names": [ { "name", "source" } ] }. Register() replaces the names of a pack and answers the names that other packs
 *  hold already. Not thread safe: the store calls it under the lock of its pack indexes.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CCookedScriptNameIndex
{
    public:

    static const CORE::CString FileName;    /**< "material-names.json" */

    /** A name that two packs define */
    class GUCEF_ASSETSTORE_PUBLIC_CPP SConflict
    {
        public:

        CORE::CString name;
        CORE::CString otherPackId;          /**< the pack that holds the name already */

        SConflict( void );
    };
    typedef GUCEF::vector< SConflict > TConflictVector;

    CCookedScriptNameIndex( void );

    /** Reads the names of a document of a pack; false when it cannot be read. A file that is not there gives no names and true */
    static bool ReadNames( const CORE::CString& vfsPath, CORE::CString::StringVector& names );

    /** The names of a pack, instead of those it had; the names that other packs hold already go into 'conflicts' */
    void Register( const CORE::CString& packId, const CORE::CString::StringVector& names, TConflictVector& conflicts );

    /** Takes the names of a pack out */
    void Unregister( const CORE::CString& packId );

    /** The pack that holds a name; empty when none */
    CORE::CString FindPack( const CORE::CString& name ) const;

    /** Whether the names of every pack were read in (the store reads them once, on the first use) */
    bool IsComplete( void ) const;
    void SetComplete( bool complete );

    UInt32 GetNameCount( void ) const;

    void Clear( void );

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;
    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TPackNamesMap;

    TStringMap m_packOfName;        /**< name: the first pack that holds it */
    TPackNamesMap m_namesOfPack;
    bool m_complete;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CCOOKEDSCRIPTNAMEINDEX_H ? */
