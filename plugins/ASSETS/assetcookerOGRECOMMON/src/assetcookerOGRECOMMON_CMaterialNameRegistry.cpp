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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "assetcookerOGRECOMMON_CMaterialNameRegistry.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CMaterialNameRegistry::FileName = "material-names.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialNameRegistry::CMaterialNameRegistry( void )
    : m_sourceOfName()
    , m_nameOfSource()
    , m_changed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialNameRegistry::Load( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    m_sourceOfName.clear();
    m_nameOfSource.clear();
    m_changed = false;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) )
        return true;
    CORE::CDataNode document;
    if ( !ASSETCONVERTER::CCanonicalJson::Load( vfsPath, document ) )
        return false;
    const CORE::CDataNode* names = document.FindChild( "names" );
    if ( GUCEF_NULL == names )
        return true;
    CORE::CDataNode::const_iterator i = names->ConstBegin();
    while ( i != names->ConstEnd() )
    {
        const CORE::CString name = (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        const CORE::CString source = (*i)->GetAttributeValueOrChildValueByName( "source" ).AsString( CORE::CString::Empty, true );
        ++i;
        if ( name.IsNULLOrEmpty() || source.IsNULLOrEmpty() || m_sourceOfName.end() != m_sourceOfName.find( name ) )
            continue;
        m_sourceOfName[ name ] = source;
        m_nameOfSource[ source ] = name;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialNameRegistry::Save( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_changed )
        return true;
    CORE::CDataNode document( "materialNames", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* names = document.AddChild( "names", GUCEF_DATATYPE_ARRAY );
    for ( TStringMap::const_iterator i=m_sourceOfName.begin(); i!=m_sourceOfName.end(); ++i )
    {
        CORE::CDataNode* entry = names->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", (*i).first );
        entry->SetAttribute( "source", (*i).second );
    }
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( vfsPath ) );
    if ( !ASSETCONVERTER::CCanonicalJson::Store( vfsPath, document ) )
        return false;
    m_changed = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialNameRegistry::MakeSuffix( const CORE::CString& source )
{GUCEF_TRACE;

    return "_" + ASSETCONVERTER::CContentHash::HashText( source ).SubstrToIndex( 6, true ).Lowercase();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialNameRegistry::Claim( const CORE::CString& name, const CORE::CString& source )
{GUCEF_TRACE;

    TStringMap::const_iterator known = m_nameOfSource.find( source );
    if ( m_nameOfSource.end() != known )
        return (*known).second;

    CORE::CString candidate = name;
    if ( m_sourceOfName.end() != m_sourceOfName.find( candidate ) )
    {
        const CORE::CString suffixed = name + MakeSuffix( source );
        candidate = suffixed;
        UInt32 n = 2;
        while ( m_sourceOfName.end() != m_sourceOfName.find( candidate ) )
            candidate = suffixed + "_" + CORE::UInt32ToString( n++ );
    }
    m_sourceOfName[ candidate ] = source;
    m_nameOfSource[ source ] = candidate;
    m_changed = true;
    return candidate;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialNameRegistry::GetSource( const CORE::CString& name ) const
{GUCEF_TRACE;

    TStringMap::const_iterator i = m_sourceOfName.find( name );
    return m_sourceOfName.end() != i ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialNameRegistry::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sourceOfName.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
