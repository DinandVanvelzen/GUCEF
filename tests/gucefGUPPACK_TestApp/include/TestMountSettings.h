/*
 *  gucefGUPPACK_TestApp: GUCEF tests of the guppack library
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

#ifndef GUCEF_GUPPACK_TESTAPP_TESTMOUNTSETTINGS_H
#define GUCEF_GUPPACK_TESTAPP_TESTMOUNTSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the settings of a mount of a test pack: what the mount settings of a VFS archive hold that a pack needs */
class CTestMountSettings
{
    public:

    CTestMountSettings( void );

    void SetArchiveName( const GUCEF::CORE::CString& name );
    const GUCEF::CORE::CString& GetArchiveName( void ) const;

    /** the path of the pack file; a leading alias of the roots that the mounts know is replaced by the directory of the root */
    void SetArchivePath( const GUCEF::CORE::CString& path );
    const GUCEF::CORE::CString& GetArchivePath( void ) const;

    void SetArchiveType( const GUCEF::CORE::CString& type );
    const GUCEF::CORE::CString& GetArchiveType( void ) const;

    void SetMountPath( const GUCEF::CORE::CString& path );
    const GUCEF::CORE::CString& GetMountPath( void ) const;

    void SetWriteableRequested( bool writeable );
    bool GetWriteableRequested( void ) const;

    /** the settings that are specific to the archive type: blockCacheBytes, verifyBlocks and guppack.patches */
    GUCEF::CORE::CValueList& GetArchiveSpecificSettings( void );
    const GUCEF::CORE::CValueList& GetArchiveSpecificSettings( void ) const;

    private:

    GUCEF::CORE::CString m_name;
    GUCEF::CORE::CString m_path;
    GUCEF::CORE::CString m_type;
    GUCEF::CORE::CString m_mountPath;
    bool m_writeable;
    GUCEF::CORE::CValueList m_specific;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_TESTAPP_TESTMOUNTSETTINGS_H ? */
