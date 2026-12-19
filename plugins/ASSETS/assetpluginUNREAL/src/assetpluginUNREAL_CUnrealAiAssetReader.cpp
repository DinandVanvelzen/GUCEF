/*
 *  assetpluginUNREAL: base of the readers of the AI assets of Unreal: behavior trees, blackboards and environment queries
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#include "assetpluginUNREAL_CUnrealAiAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealAiAssetReader::CUnrealAiAssetReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : m_package( &package )
    , m_resolver( &resolver )
    , m_error()
    , m_notes()
    , m_references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealAiAssetReader::~CUnrealAiAssetReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealAiAssetReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealAiAssetReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetReference::TReferenceVector&
CUnrealAiAssetReader::GetReferences( void ) const
{GUCEF_TRACE;

    return m_references;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealAiAssetReader::StripEnum( const CORE::CString& text )
{GUCEF_TRACE;

    if ( "None" == text )
        return CORE::CString::Empty;
    const Int32 at = text.HasSubstr( "::", false );
    if ( at < 0 )
        return text;
    return text.SubstrFromRange( (UInt32) at + 2, text.Length() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealAiAssetReader::GetNameOfPath( const CORE::CString& path )
{GUCEF_TRACE;

    return CUnrealDataExporter::GetObjectName( path );
}

/*-------------------------------------------------------------------------*/

CUnrealPackage&
CUnrealAiAssetReader::GetPackage( void ) const
{GUCEF_TRACE;

    return *m_package;
}

/*-------------------------------------------------------------------------*/

const CUnrealObjectPathResolver&
CUnrealAiAssetReader::GetResolver( void ) const
{GUCEF_TRACE;

    return *m_resolver;
}

/*-------------------------------------------------------------------------*/

void
CUnrealAiAssetReader::SetError( const CORE::CString& error )
{GUCEF_TRACE;

    m_error = error;
}

/*-------------------------------------------------------------------------*/

void
CUnrealAiAssetReader::AddNote( const CORE::CString& note )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_notes.size(); ++i )
        if ( m_notes[ i ] == note )
            return;
    m_notes.push_back( note );
}

/*-------------------------------------------------------------------------*/

void
CUnrealAiAssetReader::AddReference( const CORE::CString& vfsPath, const CORE::CString& original )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ].target == vfsPath )
            return;
    m_references.push_back( ASSETCONVERTER::CAssetReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, original, true ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealAiAssetReader::ReadProperties( UInt32 exportIndex, const CORE::CString& className, CORE::CDataNode& root )
{GUCEF_TRACE;

    if ( exportIndex >= m_package->GetExports().size() )
    {
        m_error = "The export is not in the package";
        return false;
    }
    CUnrealArchiveReader reader;
    CUnrealPropertyReader properties( *m_package );
    if ( !m_package->OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, className ) )
    {
        m_error = "The properties of " + m_package->GetExports()[ exportIndex ].objectName + " cannot be read: " + reader.GetError();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealAiAssetReader::GetExportOfReference( const CORE::CDataNode* reference, UInt32& exportIndex ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return false;
    const Int32 index = reference->GetValue().AsInt32( 0 );
    if ( index <= 0 || (UInt32) ( index - 1 ) >= m_package->GetExports().size() )
        return false;
    exportIndex = (UInt32) ( index - 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealAiAssetReader::ReadReferencedExport( const CORE::CDataNode* reference, UInt32& exportIndex, CORE::CString& className, CORE::CDataNode& root )
{GUCEF_TRACE;

    if ( !GetExportOfReference( reference, exportIndex ) )
        return false;
    className = m_package->GetClassName( m_package->GetExports()[ exportIndex ] );
    return ReadProperties( exportIndex, className, root );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealAiAssetReader::GetPathOfReference( const CORE::CDataNode* reference ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference || 0 == reference->GetValue().AsInt32( 0 ) )
        return CORE::CString::Empty;
    return reference->GetAttributeValue( "path" ).AsString();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealAiAssetReader::GetNameOfReference( const CORE::CDataNode* reference ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return CORE::CString::Empty;
    const Int32 index = reference->GetValue().AsInt32( 0 );
    if ( 0 == index )
        return CORE::CString::Empty;
    const CORE::CString path = reference->GetAttributeValue( "path" ).AsString();
    return path.IsNULLOrEmpty() ? m_package->GetObjectName( CUnrealPackageIndex( index ) ) : GetNameOfPath( path );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealAiAssetReader::ResolvePackageOfReference( const CORE::CDataNode* reference, CORE::CString& vfsPath )
{GUCEF_TRACE;

    vfsPath = CORE::CString::Empty;
    const CORE::CString path = GetPathOfReference( reference );
    if ( path.IsNULLOrEmpty() || !m_resolver->ResolveReference( path, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
        return false;
    AddReference( vfsPath, path );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
