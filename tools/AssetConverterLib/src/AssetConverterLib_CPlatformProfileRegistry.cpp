/*
 *  AssetConverterLib: the platform profiles by id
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#include "AssetConverterLib_CPackProjectSchema.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H ? */

#include "AssetConverterLib_CPlatformProfileRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const ShippedModule = "AssetConverterLib";
const char* const ShippedFolder = "AssetConverterLib/platformprofiles";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whether 'a' comes before 'b' by its id */
bool
IsIdBefore( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    return a < b;
}

/*-------------------------------------------------------------------------*/

void
AddFileProblem( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& file )
{GUCEF_TRACE;

    problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text ) );
    problems.back().SetPath( file );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPlatformProfileRegistry::CPlatformProfileRegistry( void )
    : m_profiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPlatformProfileRegistry::~CPlatformProfileRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CPlatformProfileRegistry::LoadShipped( TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( !VFS::CVfsGlobal::Instance()->GetVfs().MountModuleData( ShippedModule ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeUnreadable, "The data files of the library cannot be mounted: the shipped platform profiles are missing", ShippedModule );
        return 0;
    }
    return LoadFolder( ShippedFolder, problems );
}

/*-------------------------------------------------------------------------*/

UInt32
CPlatformProfileRegistry::LoadFolder( const CORE::CString& vfsFolder, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector files;
    vfs.GetFileList( files, vfsFolder, false, true, "*." + CPlatformProfile::FileExtension );
    std::sort( files.begin(), files.end(), IsIdBefore );

    UInt32 count = 0;
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CDataNode document;
        if ( !CCanonicalJson::Load( files[ i ], document ) )
        {
            AddFileProblem( problems, CPackProjectProblem::CodeUnreadable, "The platform profile cannot be read", files[ i ] );
            continue;
        }
        const UInt64 version = CPackProject::ReadNumber( document, "formatVersion", 0 );
        if ( version > CPlatformProfile::FormatVersion )
        {
            AddFileProblem( problems, CPackProjectProblem::CodeVersion, "The platform profile has format version " + CORE::ToString( version ) + ", this program knows up to " + CORE::ToString( (UInt32) CPlatformProfile::FormatVersion ), files[ i ] );
            continue;
        }
        const size_t problemCount = problems.size();
        if ( !CPackProjectSchema::Validate( CPackProjectSchema::GetPlatformProfileSchema(), document, problems ) )
        {
            for ( size_t p=problemCount; p<problems.size(); ++p )
                problems[ p ].SetPath( files[ i ] );
            continue;
        }
        CPlatformProfile profile;
        if ( profile.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        {
            profile.SetFile( files[ i ] );
            if ( Register( profile ) )
                ++count;
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileRegistry::Register( const CPlatformProfile& profile )
{GUCEF_TRACE;

    if ( profile.GetId().IsNULLOrEmpty() )
        return false;
    for ( size_t i=0; i<m_profiles.size(); ++i )
    {
        if ( m_profiles[ i ].GetId() == profile.GetId() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PlatformProfileRegistry: The platform profile \"" << profile.GetId() << "\" of \"" << m_profiles[ i ].GetFile() << "\" is replaced by that of \"" << profile.GetFile() << "\"" );
            m_profiles[ i ] = profile;
            return true;
        }
    }
    m_profiles.push_back( profile );
    return true;
}

/*-------------------------------------------------------------------------*/

const CPlatformProfile*
CPlatformProfileRegistry::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_profiles.size(); ++i )
        if ( m_profiles[ i ].GetId() == id )
            return &m_profiles[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CPlatformProfileRegistry::GetIds( CORE::CString::StringVector& ids, bool includeBases ) const
{GUCEF_TRACE;

    ids.clear();
    for ( size_t i=0; i<m_profiles.size(); ++i )
        if ( includeBases || !m_profiles[ i ].IsBase() )
            ids.push_back( m_profiles[ i ].GetId() );
    std::sort( ids.begin(), ids.end(), IsIdBefore );
}

/*-------------------------------------------------------------------------*/

void
CPlatformProfileRegistry::Clear( void )
{GUCEF_TRACE;

    m_profiles.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
