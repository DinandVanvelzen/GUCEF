/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names of the script objects (materials and particle system templates) of the cooked output of a pack, with the
 *  source each stands for. Script names are made from the path of the place they are defined in (COutputNames), which can
 *  give two places one name ("a/b_c" and "a_b/c", the folder "Gribble" and the archive "Gribble.zip"): a name that another
 *  source holds already gets a short suffix made from the hash of its own source ("_" and the first six hexadecimal digits
 *  of the SHA-256 of the source), and a counter after that when that is taken as well. The same sources in the same order
 *  give the same names in every run.
 *
 *  The registry of a pack is kept beside the cooked files of the profile (FileName) and read before a cook, so that an
 *  asset cooked on its own later does not take a name an asset cooked earlier holds. The file lists every name with its
 *  source: { "names": [ { "name", "source" } ] }, sorted by name.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CMaterialNameRegistry
{
    public:

    static const CORE::CString FileName;    /**< "material-names.json" */

    CMaterialNameRegistry( void );

    /** Reads the names a file holds; true when the file was read or is not there */
    bool Load( const CORE::CString& vfsPath );

    /** Writes the names (only when they changed since Load() or the last Save()) */
    bool Save( const CORE::CString& vfsPath );

    /** The name for 'source': 'name' when no other source holds it, else 'name' with the suffix of the source; the same name for the same source */
    CORE::CString Claim( const CORE::CString& name, const CORE::CString& source );

    /** The source that holds a name; empty when none */
    CORE::CString GetSource( const CORE::CString& name ) const;

    /** The suffix of a source: "_" and the first six hexadecimal digits of the SHA-256 of the source */
    static CORE::CString MakeSuffix( const CORE::CString& source );

    UInt32 GetCount( void ) const;

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;

    TStringMap m_sourceOfName;
    TStringMap m_nameOfSource;
    bool m_changed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H ? */
