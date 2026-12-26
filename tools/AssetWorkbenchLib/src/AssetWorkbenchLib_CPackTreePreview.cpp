/*
 *  AssetWorkbenchLib: the content of a pack as it is going to be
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#include "AssetConverterLib_CPackBuildPlanView.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUN_H
#include "AssetConverterLib_CPackBuildRun.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CPackTreePreview.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

CPackTreePreview::CPackTreePreview( void )
    : m_entries()
    , m_record()
    , m_isComparing( false )
    , m_packId()
    , m_variant()
    , m_fileName()
    , m_size( 0 )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackTreePreview::~CPackTreePreview()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

bool
CPackTreePreview::Build( const CPackProject& project, const CPackBuildPlan& plan, const CORE::CString& packId, const CORE::CString& variant )
{GUCEF_TRACE;

    m_entries.clear();
    m_packId.Clear();
    m_variant.Clear();
    m_fileName.Clear();
    m_size = 0;
    const CPackBuildPlanOutput* output = GUCEF_NULL;
    for ( size_t o=0; GUCEF_NULL == output && o<plan.GetOutputs().size(); ++o )
        if ( ( packId.IsNULLOrEmpty() || plan.GetOutputs()[ o ].GetPackId() == packId ) && ( variant.IsNULLOrEmpty() || plan.GetOutputs()[ o ].GetVariant() == variant ) )
            output = &plan.GetOutputs()[ o ];
    if ( GUCEF_NULL == output )
        return false;
    m_packId = output->GetPackId();
    m_variant = output->GetVariant();
    m_fileName = output->GetFileName();

    CORE::CDataNode entries;
    CORE::CDataNode marks;
    CPackBuildPlanView::DescribeTree( project, plan, *output, m_isComparing ? &m_record : GUCEF_NULL, entries, marks );
    CORE::CString::StringVector folders;        // the parts of the folder that is open
    GUCEF::vector< size_t > folderEntries;
    for ( CORE::CDataNode::const_iterator n = entries.ConstBegin(); n != entries.ConstEnd(); ++n )
    {
        const CORE::CDataNode& node = *(*n);
        const CORE::CString path = CPackProject::ReadText( node, "path" );
        CORE::CString::StringVector parts = path.ParseElements( '/', false );
        if ( parts.empty() )
            continue;
        const CORE::CString name = parts.back();
        parts.pop_back();
        size_t same = 0;
        while ( same < parts.size() && same < folders.size() && parts[ same ] == folders[ same ] )
            ++same;
        folders.resize( same );
        folderEntries.resize( same );
        for ( size_t p=same; p<parts.size(); ++p )
        {
            CPackTreeEntry folder;
            folder.SetPath( p > 0 ? m_entries[ folderEntries[ p - 1 ] ].GetPath() + "/" + parts[ p ] : parts[ p ] );
            folder.SetName( parts[ p ] );
            folder.SetLevel( (UInt32) p );
            folder.SetIsFolder( true );
            folder.SetIsSizeKnown( true );
            folderEntries.push_back( m_entries.size() );
            folders.push_back( parts[ p ] );
            m_entries.push_back( folder );
        }
        CPackTreeEntry entry;
        entry.SetPath( path );
        entry.SetName( name );
        entry.SetLevel( (UInt32) parts.size() );
        entry.SetIsFolder( false );
        entry.SetFileCount( 1 );
        entry.SetItemId( CPackProject::ReadText( node, "item" ) );
        entry.SetOwnerItemId( CPackProject::ReadText( node, "owner" ) );
        if ( entry.GetOwnerItemId().IsNULLOrEmpty() && !CPackProject::ReadText( node, "file" ).IsNULLOrEmpty() )
            entry.SetOwnerItemId( entry.GetItemId() );
        entry.SetFormat( CPackProject::ReadText( node, "format" ) );
        entry.SetSize( CPackProject::ReadNumber( node, "size", 0 ) );
        entry.SetIsSizeKnown( entry.GetSize() > 0 );
        TPackItemStatus status = entry.GetStatus();
        PackItemStatusFromString( CPackProject::ReadText( node, "status" ), status );
        entry.SetStatus( status );
        entry.SetIsGap( CPackProject::ReadFlag( node, "gap", false ) );
        entry.SetConflictItemId( CPackProject::ReadText( node, "conflict" ) );
        entry.SetDifference( CPackProject::ReadText( node, "mark" ) );
        if ( "same" == entry.GetDifference() )
            entry.GetDifference().Clear();
        for ( size_t f=0; f<folderEntries.size(); ++f )
        {
            CPackTreeEntry& folder = m_entries[ folderEntries[ f ] ];
            folder.SetFileCount( folder.GetFileCount() + 1 );
            folder.SetSize( folder.GetSize() + entry.GetSize() );
            folder.SetIsSizeKnown( folder.IsSizeKnown() && entry.IsSizeKnown() );
            if ( !entry.GetDifference().IsNULLOrEmpty() && folder.GetDifference().IsNULLOrEmpty() )
                folder.SetDifference( "changed" );
        }
        m_size += entry.GetSize();
        m_entries.push_back( entry );
    }
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreePreview::CompareWithPack( const CORE::CString& packVfsPath, CORE::CString& reason )
{GUCEF_TRACE;

    CPackBuildRecord record;
    const CORE::CString path = CPackBuildRun::MakeRecordPath( packVfsPath );
    if ( !record.Load( path ) )
    {
        reason = "There is no record of a build at \"" + path + "\"";
        return false;
    }
    m_record = record;
    m_isComparing = true;
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackTreePreview::EndComparison( void )
{GUCEF_TRACE;

    m_isComparing = false;
    m_record = CPackBuildRecord();
}
/*-------------------------------------------------------------------------*/

bool
CPackTreePreview::IsComparing( void ) const
{GUCEF_TRACE;

    return m_isComparing;
}
/*-------------------------------------------------------------------------*/

const TPackTreeEntryVector&
CPackTreePreview::GetEntries( void ) const
{GUCEF_TRACE;

    return m_entries;
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackTreePreview::GetPackId( void ) const
{GUCEF_TRACE;

    return m_packId;
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackTreePreview::GetVariant( void ) const
{GUCEF_TRACE;

    return m_variant;
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackTreePreview::GetFileName( void ) const
{GUCEF_TRACE;

    return m_fileName;
}
/*-------------------------------------------------------------------------*/

UInt64
CPackTreePreview::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}
/*-------------------------------------------------------------------------*/

UInt32
CPackTreePreview::CountDifferences( const CORE::CString& difference ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t e=0; e<m_entries.size(); ++e )
        if ( !m_entries[ e ].IsFolder() && m_entries[ e ].GetDifference() == difference )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
