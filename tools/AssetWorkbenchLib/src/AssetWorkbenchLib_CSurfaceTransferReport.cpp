/*
 *  AssetWorkbenchLib: what a conversion says about the textures it baked for a reduced model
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
#include <math.h>

#ifndef ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#include "AssetWorkbenchLib_CSurfaceTransferReport.h"
#define ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#endif /* ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const Float32 CSurfaceTransferReport::MissedLimit = 0.02f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Float32
ReadNumber( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsFloat32( 0.0f, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadText( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

/** The start of the names of the files of the mesh that a material was baked for: "surface2" of "crate_surface2_1"; empty for another material */
CORE::CString
GetFileName( const CORE::CString& material, const CORE::CString& assetName )
{GUCEF_TRACE;

    const CORE::CString start = assetName + "_surface";
    if ( 0 != material.HasSubstr( start, true ) )
        return CORE::CString::Empty;
    CORE::CString rest = material.CutChars( start.Length(), true );
    const Int32 kind = rest.HasChar( '_', true );
    if ( kind >= 0 )
        rest = rest.SubstrToIndex( (UInt32) kind, true );
    return "surface" + rest;
}

} // namespace

/*-------------------------------------------------------------------------*/

CSurfaceTransferReport::CView::CView( void )
    : m_distance( 0.0f )
    , m_elevation( 0.0f )
    , m_direction( 0 )
    , m_difference( 0.0f )
    , m_localDifference( 0.0f )
    , m_isAboveLimit( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferReport::CComparison::CComparison( void )
    : m_mesh()
    , m_sheet()
    , m_difference( 0.0f )
    , m_outlineDifference( 0.0f )
    , m_localDifference( 0.0f )
    , m_addedFlicker( 0.0f )
    , m_isAboveLimit( false )
    , m_views()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferReport::CTextureSet::CTextureSet( void )
    : m_mesh()
    , m_material()
    , m_method()
    , m_reason()
    , m_missedPicture()
    , m_textureSize( 0 )
    , m_islands( 0 )
    , m_cover( 0.0f )
    , m_missedPart( 0.0f )
    , m_deviation( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferReport::CSurfaceTransferReport( void )
    : m_sets()
    , m_comparisons()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferReport::Clear( void )
{GUCEF_TRACE;

    m_sets.clear();
    m_comparisons.clear();
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferReport::Load( const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath )
{GUCEF_TRACE;

    Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = ASSETCONVERTER::CConversionSidecar::GetPath( intermediateVfsFolder, assetPath );
    CORE::CDataNode sidecar;
    if ( !vfs.FileExists( path ) || !ASSETCONVERTER::CCanonicalJson::Load( path, sidecar ) )
        return false;
    ReadSidecar( sidecar );
    const CORE::CString stem = ASSETCONVERTER::CVfsPaths::WithoutExtension( assetPath );
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::Join( intermediateVfsFolder, "embedded/" + stem );
    CORE::CString::StringVector done;
    for ( size_t s=0; s<m_sets.size(); ++s )
    {
        CTextureSet& set = m_sets[ s ];
        // a conversion can record the folder it worked in before its files were put in place
        if ( !set.m_missedPicture.IsNULLOrEmpty() )
        {
            set.m_missedPicture = ASSETCONVERTER::CVfsPaths::Join( folder, ASSETCONVERTER::CVfsPaths::NameOf( set.m_missedPicture ) );
            if ( !vfs.FileExists( set.m_missedPicture ) )
                set.m_missedPicture.Clear();
        }
        const CORE::CString name = GetFileName( set.m_material, ASSETCONVERTER::CVfsPaths::NameOf( stem ) );
        if ( name.IsNULLOrEmpty() || std::find( done.begin(), done.end(), name ) != done.end() )
            continue;
        done.push_back( name );
        const CORE::CString document = ASSETCONVERTER::CVfsPaths::Join( folder, name + "_comparison.json" );
        const CORE::CString sheet = ASSETCONVERTER::CVfsPaths::Join( folder, name + "_comparison.png" );
        CORE::CDataNode comparison;
        if ( vfs.FileExists( document ) && ASSETCONVERTER::CCanonicalJson::Load( document, comparison ) )
            AddComparison( comparison, vfs.FileExists( sheet ) ? sheet : CORE::CString::Empty );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferReport::ReadSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    Clear();
    const CORE::CDataNode* extras = sidecar.FindChild( "extras" );
    const CORE::CDataNode* records = GUCEF_NULL != extras ? extras->FindChild( ASSETCONVERTER::CTransferSurfacePostProcessor::ExtrasName ) : GUCEF_NULL;
    if ( GUCEF_NULL == records )
        return;
    for ( CORE::CDataNode::const_iterator r = records->ConstBegin(); r != records->ConstEnd(); ++r )
    {
        CTextureSet set;
        set.m_mesh = ReadText( *(*r), "mesh" );
        set.m_material = ReadText( *(*r), "material" );
        set.m_method = ReadText( *(*r), "method" );
        set.m_reason = ReadText( *(*r), "reason" );
        set.m_missedPicture = ReadText( *(*r), "missedPicture" );
        set.m_textureSize = (*r)->GetAttributeValueOrChildValueByName( "textureSize" ).AsUInt32( 0, true );
        set.m_islands = (*r)->GetAttributeValueOrChildValueByName( "islands" ).AsUInt32( 0, true );
        set.m_cover = ReadNumber( *(*r), "cover" );
        set.m_missedPart = ReadNumber( *(*r), "missed" );
        set.m_deviation = ReadNumber( *(*r), "deviation" );
        m_sets.push_back( set );
    }
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferReport::AddComparison( const CORE::CDataNode& document, const CORE::CString& sheet )
{GUCEF_TRACE;

    CComparison comparison;
    comparison.m_mesh = ReadText( document, "mesh" );
    comparison.m_sheet = sheet;
    comparison.m_difference = ReadNumber( document, "difference" );
    comparison.m_outlineDifference = ReadNumber( document, "outlineDifference" );
    comparison.m_localDifference = ReadNumber( document, "localDifference" );
    comparison.m_addedFlicker = ReadNumber( document, "addedFlicker" );
    comparison.m_isAboveLimit = document.GetAttributeValueOrChildValueByName( "isAboveLimit" ).AsBool( false, true );
    const CORE::CDataNode* views = document.FindChild( "views" );
    for ( CORE::CDataNode::const_iterator v = GUCEF_NULL != views ? views->ConstBegin() : document.ConstEnd(); GUCEF_NULL != views && v != views->ConstEnd(); ++v )
    {
        CView view;
        view.m_distance = ReadNumber( *(*v), "distance" );
        view.m_elevation = ReadNumber( *(*v), "elevation" );
        view.m_direction = (*v)->GetAttributeValueOrChildValueByName( "direction" ).AsUInt32( 0, true );
        view.m_difference = ReadNumber( *(*v), "difference" );
        view.m_localDifference = ReadNumber( *(*v), "localDifference" );
        view.m_isAboveLimit = (*v)->GetAttributeValueOrChildValueByName( "isAboveLimit" ).AsBool( false, true );
        comparison.m_views.push_back( view );
    }
    m_comparisons.push_back( comparison );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferReport::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_sets.empty() && m_comparisons.empty();
}

/*-------------------------------------------------------------------------*/

const CSurfaceTransferReport::TTextureSetVector&
CSurfaceTransferReport::GetTextureSets( void ) const
{GUCEF_TRACE;

    return m_sets;
}

/*-------------------------------------------------------------------------*/

const CSurfaceTransferReport::TComparisonVector&
CSurfaceTransferReport::GetComparisons( void ) const
{GUCEF_TRACE;

    return m_comparisons;
}

/*-------------------------------------------------------------------------*/

const CSurfaceTransferReport::CTextureSet*
CSurfaceTransferReport::FindTextureSet( const CORE::CString& material ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sets.size(); ++s )
        if ( m_sets[ s ].m_material == material )
            return &m_sets[ s ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferReport::FindView( Float32 distance, Float32 elevation, UInt32 direction, CView& view ) const
{GUCEF_TRACE;

    bool isFound = false;
    for ( size_t c=0; c<m_comparisons.size(); ++c )
        for ( size_t v=0; v<m_comparisons[ c ].m_views.size(); ++v )
        {
            const CView& candidate = m_comparisons[ c ].m_views[ v ];
            if ( candidate.m_direction != direction || fabsf( candidate.m_elevation - elevation ) > 0.5f || fabsf( candidate.m_distance - distance ) > 0.01f * distance ||
                 ( isFound && candidate.m_difference <= view.m_difference ) )
                continue;
            view = candidate;
            isFound = true;
        }
    return isFound;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferReport::NeedsLook( void ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sets.size(); ++s )
        if ( m_sets[ s ].m_missedPart > MissedLimit )
            return true;
    for ( size_t c=0; c<m_comparisons.size(); ++c )
        if ( m_comparisons[ c ].m_isAboveLimit )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceTransferReport::Describe( const CTextureSet& set )
{GUCEF_TRACE;

    const CORE::CString side = CORE::UInt32ToString( set.m_textureSize );
    CORE::CString text = set.m_method + ", " + side + " x " + side;
    if ( set.m_islands > 0 )
        text += ", " + CORE::UInt32ToString( set.m_islands ) + " islands cover " + GetPercentText( set.m_cover );
    return text + ", " + GetPercentText( set.m_missedPart ) + " missed";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceTransferReport::Describe( const CComparison& comparison )
{GUCEF_TRACE;

    return "difference " + GetPercentText( comparison.m_difference ) + ", worst area " + GetPercentText( comparison.m_localDifference ) + ", outline " +
           GetPercentText( comparison.m_outlineDifference ) + ", " + GetPercentText( comparison.m_addedFlicker ) + " more flicker";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceTransferReport::GetPercentText( Float32 part )
{GUCEF_TRACE;

    // one decimal below ten percent
    const UInt32 thousandths = part > 0.0f ? (UInt32) ( part * 1000.0f + 0.5f ) : 0;
    if ( thousandths >= 100 || 0 == thousandths % 10 )
        return CORE::UInt32ToString( ( thousandths + 5 ) / 10 ) + " %";
    return CORE::UInt32ToString( thousandths / 10 ) + "." + CORE::UInt32ToString( thousandths % 10 ) + " %";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
