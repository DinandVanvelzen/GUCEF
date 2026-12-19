/*
 *  assetcookerOGRECOMMON: shared by the asset cookers of the Ogre lines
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

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H
#include "assetcookerOGRECOMMON_CIDataObjectCookStep.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIDATAOBJECTCOOKSTEP_H ? */

#include "assetcookerOGRECOMMON_CDataObjectCookContext.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDataObjectCookContext::CDataObjectCookContext( OGRECOMMON::COutputNames& names                         ,
                                                const CDataObjectCookStepRegistry& steps    ,
                                                const CORE::CString& resourcePath           ,
                                                const CORE::CString& assetPath              ,
                                                const CORE::CString& codecName              ,
                                                ASSETCONVERTER::CConversionReport& report   ,
                                                TFileCallback addFile                       ,
                                                void* callbackContext                       ,
                                                const CORE::CString& sourceName             )
    : m_names( names )
    , m_resourcePath( resourcePath )
    , m_assetPath( assetPath )
    , m_codecName( codecName )
    , m_report( report )
    , m_addFile( addFile )
    , m_callbackContext( callbackContext )
    , m_steps( steps )
    , m_kinds()
    , m_objectFiles()
    , m_files()
    , m_sourceName( sourceName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDataObjectCookContext::~CDataObjectCookContext()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDataObjectCookContext::GetSourceName( void ) const
{GUCEF_TRACE;

    return m_sourceName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDataObjectCookContext::GetResourcePath( void ) const
{GUCEF_TRACE;

    return m_resourcePath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDataObjectCookContext::GetAssetPath( void ) const
{GUCEF_TRACE;

    return m_assetPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDataObjectCookContext::GetCodecName( void ) const
{GUCEF_TRACE;

    return m_codecName;
}

/*-------------------------------------------------------------------------*/

OGRECOMMON::COutputNames&
CDataObjectCookContext::GetNames( void )
{GUCEF_TRACE;

    return m_names;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CConversionReport&
CDataObjectCookContext::GetReport( void )
{GUCEF_TRACE;

    return m_report;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataObjectCookContext::MakeFileName( const CORE::CString& objectName, const CORE::CString& kindExtension )
{GUCEF_TRACE;

    return m_names.MakeFileName( objectName, kindExtension + "." + m_codecName, "data" );
}

/*-------------------------------------------------------------------------*/

bool
CDataObjectCookContext::WriteDocument( const CORE::CString& fileName, const CORE::CDataNode& document, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !ASSETCONVERTER::CDataFileCodec::ToBuffer( document, fileName, bytes ) )
    {
        m_report.AddError( m_sourceName, fileName, "the data node document cannot be written with the codec \"" + ASSETCONVERTER::CDataFileCodec::GetCodecName( fileName ) + "\"" );
        return false;
    }
    return WriteBytes( fileName, bytes, references );
}

/*-------------------------------------------------------------------------*/

bool
CDataObjectCookContext::WriteBytes( const CORE::CString& fileName, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_addFile || !m_addFile( m_callbackContext, fileName, bytes, references ) )
        return false;
    m_files.push_back( fileName );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDataObjectCookContext::SetObjectFile( const CORE::CString& objectName, const CORE::CString& fileName )
{GUCEF_TRACE;

    m_objectFiles[ objectName ] = fileName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataObjectCookContext::GetExtensionOfDataKind( const CORE::CString& dataKind, ASSETCONVERTER::EAssetKind kind ) const
{GUCEF_TRACE;

    if ( ASSETCONVERTER::ASSETKIND_DATA_OBJECT == kind )
    {
        const CIDataObjectCookStep* step = dataKind.IsNULLOrEmpty() ? GUCEF_NULL : m_steps.Find( dataKind );
        if ( GUCEF_NULL != step )
            return step->GetFileExtension();
        return ASSETCONVERTER::CAssetDataObject::FileExtension;
    }
    CORE::CString::StringVector extensions;
    m_kinds.GetExtensions( kind, extensions );
    return extensions.empty() ? CORE::CString::Empty : extensions[ 0 ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataObjectCookContext::GetCookedName( const CORE::CString& kindId, const CORE::CString& path, const CORE::CString& objectName, const CORE::CString& dataKind ) const
{GUCEF_TRACE;

    ASSETCONVERTER::EAssetKind kind = ASSETCONVERTER::ASSETKIND_OTHER;
    if ( path.IsNULLOrEmpty() || !ASSETCONVERTER::CAssetKindRegistry::TryParseKindId( kindId, kind ) )
        return CORE::CString::Empty;

    switch ( kind )
    {
        case ASSETCONVERTER::ASSETKIND_MODEL:
        case ASSETCONVERTER::ASSETKIND_SCENE:
        case ASSETCONVERTER::ASSETKIND_PREFAB:
        {
            return OGRECOMMON::CCookedAssetNames::SceneOf( m_resourcePath, path, m_names.GetSceneExtension() );
        }
        case ASSETCONVERTER::ASSETKIND_DATA_OBJECT:
        case ASSETCONVERTER::ASSETKIND_INPUT_BINDINGS:
        case ASSETCONVERTER::ASSETKIND_BEHAVIOR_TREE:
        case ASSETCONVERTER::ASSETKIND_UI_LAYOUT:
        {
            // an object of this asset is named by the file it is cooked into
            if ( !objectName.IsNULLOrEmpty() && ASSETCONVERTER::CVfsPaths::Normalize( path ) == ASSETCONVERTER::CVfsPaths::Normalize( m_assetPath ) )
            {
                TNameMap::const_iterator i = m_objectFiles.find( objectName );
                if ( i != m_objectFiles.end() )
                    return i->second;
            }
            const CORE::CString extension = GetExtensionOfDataKind( dataKind, kind );
            if ( extension.IsNULLOrEmpty() )
                return CORE::CString::Empty;
            const CORE::CString folder = OGRECOMMON::CCookedAssetNames::MeshFolderOf( m_resourcePath, path );
            if ( folder.IsNULLOrEmpty() )
                return CORE::CString::Empty;
            const CORE::CString name = objectName.IsNULLOrEmpty() ? ASSETCONVERTER::CVfsPaths::StemOf( path ) : objectName;
            return ASSETCONVERTER::CVfsPaths::Join( folder, ASSETCONVERTER::CDataFileCodec::MakeFileName( OGRECOMMON::COutputNames::Sanitize( name, "data" ), extension, m_codecName ) );
        }
        default:
        {
            return CORE::CString::Empty;
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
AddOnce( CORE::CString::StringVector& list, const CORE::CString& text )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == text )
            return;
    list.push_back( text );
}

/*-------------------------------------------------------------------------*/

void
CDataObjectCookContext::ResolveNode( CORE::CDataNode& node, CORE::CString::StringVector& cookedNames, CORE::CString::StringVector& unresolved ) const
{GUCEF_TRACE;

    if ( node.IsAttribute( "kind" ) && node.IsAttribute( "path" ) )
    {
        const CORE::CString kindId = node.GetAttributeValue( "kind" ).AsString();
        ASSETCONVERTER::EAssetKind kind = ASSETCONVERTER::ASSETKIND_OTHER;
        if ( ASSETCONVERTER::CAssetKindRegistry::TryParseKindId( kindId, kind ) )
        {
            const CORE::CString path = node.GetAttributeValue( "path" ).AsString();
            const CORE::CString cooked = GetCookedName( kindId, path, node.GetAttributeValue( "object" ).AsString(), node.GetAttributeValue( "dataKind" ).AsString() );
            if ( cooked.IsNULLOrEmpty() )
            {
                AddOnce( unresolved, kindId + " " + path );
            }
            else
            {
                node.SetAttribute( "cooked", cooked );
                AddOnce( cookedNames, cooked );
            }
        }
    }
    for ( CORE::CDataNode* child = node.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        ResolveNode( *child, cookedNames, unresolved );
}

/*-------------------------------------------------------------------------*/

void
CDataObjectCookContext::ResolveReferences( CORE::CDataNode& payload, CORE::CString::StringVector& cookedNames, CORE::CString::StringVector& unresolved ) const
{GUCEF_TRACE;

    ResolveNode( payload, cookedNames, unresolved );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CDataObjectCookContext::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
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
